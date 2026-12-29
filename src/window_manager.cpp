#include "window_manager.h"
#include "binding.h"
#include "river-window-management-v1-client-protocol.h"
#include "river-xkb-bindings-v1-client-protocol.h"
#include "xkbcommon/xkbcommon-keysyms.h"
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <unistd.h>
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>

WindowManager::WindowManager() {
    display = wl_display_connect(nullptr);
    if (display == nullptr) {
        throw std::runtime_error("Couldn't connect to display");
    }

    wl_registry* registry = wl_display_get_registry(display);
    wl_registry_add_listener(registry, &registry_listener, this);

    wl_display_roundtrip(display);
    if (river == nullptr) {
        wl_display_disconnect(display);
        throw std::runtime_error("River not found");
    }
    if (xkb == nullptr) {
        wl_display_disconnect(display);
        throw std::runtime_error("xkb-bindings not found");
    }
    river_window_manager_v1_add_listener(river, &wm_listener, this);
}

WindowManager::~WindowManager() {
    seats.clear();
    windows.clear();
    wl_display_disconnect(display);
}

void WindowManager::request_focus(Window& w) {
    for (Seat& s : seats) {
        if (s.has_pending_focus()) {
            continue;
        }
        s.request_focus(w);
    }
}

void WindowManager::run() {
    while (state == State::Running && wl_display_dispatch(display) != -1) {
    }
    if (state == State::Unavailable) {
        throw std::runtime_error("Another Window Manager already running");
    }
    // -1 gadījumā state joprojām būtu Running
    if (state == State::Running) {
        throw std::runtime_error("Connection lost");
    }
}

void WindowManager::handle_global(void* data, wl_registry* registry, uint32_t name,
                                  const char* interface, uint32_t version) {
    WindowManager* self = static_cast<WindowManager*>(data);
    if (strcmp(interface, river_window_manager_v1_interface.name) == 0 && version >= 4) {
        self->river = static_cast<river_window_manager_v1*>(
            wl_registry_bind(registry, name, &river_window_manager_v1_interface, 4));
    } else if (strcmp(interface, river_xkb_bindings_v1_interface.name) == 0 && version >= 3) {
        self->xkb = static_cast<river_xkb_bindings_v1*>(
            wl_registry_bind(registry, name, &river_xkb_bindings_v1_interface, 3));
    }
}
void WindowManager::handle_global_remove(void*, struct wl_registry*, uint32_t) {
    fprintf(stdout, "Global remove\n");
}

void WindowManager::handle_wm_unavailable(void* data, struct river_window_manager_v1*) {
    WindowManager* self = static_cast<WindowManager*>(data);
    river_window_manager_v1_destroy(self->river);
    self->state = State::Unavailable;
    self->river = nullptr;
}

void WindowManager::handle_wm_finished(void* data, struct river_window_manager_v1*) {
    WindowManager* self = static_cast<WindowManager*>(data);
    river_window_manager_v1_destroy(self->river);
    self->state = State::Finished;
    self->river = nullptr;
}

// Pagaidu funkcija, focus testam
int offset_i = 0;
int offset() {
    if (offset_i >= 10) {
        offset_i = 0;
    }
    offset_i++;
    return (offset_i - 1) * 50;
}

void WindowManager::handle_wm_manage_start(void* data, struct river_window_manager_v1*) {
    WindowManager* self = static_cast<WindowManager*>(data);
    bool window_was_closed = false;
    for (auto w = self->windows.begin(); w != self->windows.end();) {
        if (w->is_closed()) {
            for (Seat& s : self->seats) {
                s.forget(&*w);
            }
            w = self->windows.erase(w);
            window_was_closed = true;
        } else {
            w++;
        }
    }
    for (Window& w : self->windows) {
        if (w.is_new()) {
            w.propose_size(800, 600);
            w.set_position(offset(), 0);
            w.mark_proposed();

            self->request_focus(w);
        }
    }

    if (window_was_closed && !self->windows.empty()) {
        self->request_focus(self->windows.back());
    }

    for (Seat& s : self->seats) {
        for (Binding& b : s.get_bindings()) {
            if (b.wants_enable()) {
                b.enable();
            } else if (b.is_pressed()) {
                switch (b.get_action()) {
                case Action::Quit:
                    river_window_manager_v1_stop(self->river);
                    break;
                case Action::Close:
                    if (s.get_focused()) {
                        river_window_v1_close(s.get_focused()->river_window());
                    }
                    break;
                case Action::Spawn:
                    if (!b.get_argument().empty() && fork() == 0) {
                        execlp("sh", "sh", "-c", b.get_argument().c_str(), nullptr);
                        _exit(1);
                    }
                    break;
                }
                b.clear_pressed();
            }
        }

        Window* window = s.apply_focus();
        if (window == nullptr) {
            continue;
        }

        for (auto it = self->windows.begin(); it != self->windows.end(); it++) {
            if (&*it == window) {
                self->windows.splice(self->windows.end(), self->windows, it);
                break;
            }
        }
    }
    river_window_manager_v1_manage_finish(self->river);
}

void WindowManager::handle_wm_render_start(void* data, struct river_window_manager_v1*) {
    WindowManager* self = static_cast<WindowManager*>(data);

    for (Window& w : self->windows) {
        w.apply_position();
        w.place_top();
    }

    river_window_manager_v1_render_finish(self->river);
}

void WindowManager::handle_wm_window(void* data, struct river_window_manager_v1*,
                                     struct river_window_v1* id) {
    fprintf(stdout, "Window appeared!\n");
    WindowManager* self = static_cast<WindowManager*>(data);
    self->windows.emplace_back(id);
}

void WindowManager::handle_wm_output(void*, struct river_window_manager_v1*,
                                     struct river_output_v1*) {
    fprintf(stdout, "Output\n");
}

void WindowManager::handle_wm_seat(void* data, struct river_window_manager_v1*,
                                   struct river_seat_v1* id) {
    WindowManager* self = static_cast<WindowManager*>(data);
    const int mod = RIVER_SEAT_V1_MODIFIERS_CTRL | RIVER_SEAT_V1_MODIFIERS_MOD1;
    self->seats.emplace_back(id);
    self->seats.back().add_binding(self->xkb, XKB_KEY_q, mod, Action::Quit);
    self->seats.back().add_binding(self->xkb, XKB_KEY_c, mod, Action::Close);
    self->seats.back().add_binding(self->xkb, XKB_KEY_Return, mod, Action::Spawn, "foot");
}

void WindowManager::handle_wm_session_locked(void*, struct river_window_manager_v1*) {
    fprintf(stdout, "Session locked\n");
}

void WindowManager::handle_wm_session_unlocked(void*, struct river_window_manager_v1*) {
    fprintf(stdout, "Session unlocked\n");
}

const river_window_manager_v1_listener WindowManager::wm_listener{
    .unavailable = WindowManager::handle_wm_unavailable,
    .finished = WindowManager::handle_wm_finished,
    .manage_start = WindowManager::handle_wm_manage_start,
    .render_start = WindowManager::handle_wm_render_start,
    .session_locked = WindowManager::handle_wm_session_locked,
    .session_unlocked = WindowManager::handle_wm_session_unlocked,
    .window = WindowManager::handle_wm_window,
    .output = WindowManager::handle_wm_output,
    .seat = WindowManager::handle_wm_seat,
};

const wl_registry_listener WindowManager::registry_listener{
    .global = WindowManager::handle_global,
    .global_remove = WindowManager::handle_global_remove,
};

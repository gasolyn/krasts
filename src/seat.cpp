#include "seat.h"
#include "binding.h"
#include "river-window-management-v1-client-protocol.h"
#include "river-xkb-bindings-v1-client-protocol.h"
#include "window.h"
#include <string>

Seat::Seat(river_seat_v1* sid) : id(sid) { river_seat_v1_add_listener(id, &seat_listener, this); }
Seat::~Seat() {
    bindings.clear();
    river_seat_v1_destroy(id);
}

void Seat::request_focus(Window& w) { pending_focus = &w; }

void Seat::forget(Window* w) {
    if (pending_focus == w) {
        pending_focus = nullptr;
    }
    if (focused == w) {
        focused = nullptr;
    }
}

Window* Seat::apply_focus() {
    if (pending_focus != nullptr) {
        Window* w = pending_focus;
        focus(*pending_focus);
        pending_focus = nullptr;
        return w;
    }
    return nullptr;
}

Window* Seat::get_focused() { return focused; }

void Seat::add_binding(river_xkb_bindings_v1* xkb, uint32_t keysym, uint32_t modifiers, Action act,
                       std::string arg) {
    bindings.emplace_back(xkb, this->id, keysym, modifiers, act, arg);
}

std::list<Binding>& Seat::get_bindings() { return bindings; }

bool Seat::has_pending_focus() const { return pending_focus != nullptr; }

void Seat::focus(Window& w) {
    river_seat_v1_focus_window(id, w.river_window());
    focused = &w;
}

void Seat::handle_seat_removed(void* data, struct river_seat_v1*) {
    Seat* self = static_cast<Seat*>(data);
    self->removed = true;
}

void Seat::handle_seat_wl_seat(void*, struct river_seat_v1*, uint32_t) {}

void Seat::handle_seat_pointer_enter(void*, struct river_seat_v1*, struct river_window_v1*) {}
void Seat::handle_seat_pointer_leave(void*, struct river_seat_v1*) {}
void Seat::handle_seat_window_interaction(void* data, struct river_seat_v1*,
                                          struct river_window_v1* w) {
    Seat* self = static_cast<Seat*>(data);
    Window* window = static_cast<Window*>(river_window_v1_get_user_data(w));
    self->request_focus(*window);
}
void Seat::handle_seat_shell_surface_interaction(void*, struct river_seat_v1*,
                                                 struct river_shell_surface_v1*) {}
void Seat::handle_seat_op_delta(void*, struct river_seat_v1*, int32_t, int32_t) {}
void Seat::handle_seat_op_release(void*, struct river_seat_v1*) {}
void Seat::handle_seat_pointer_position(void*, struct river_seat_v1*, int32_t, int32_t) {}

const river_seat_v1_listener Seat::seat_listener{
    .removed = Seat::handle_seat_removed,
    .wl_seat = Seat::handle_seat_wl_seat,
    .pointer_enter = Seat::handle_seat_pointer_enter,
    .pointer_leave = Seat::handle_seat_pointer_leave,
    .window_interaction = Seat::handle_seat_window_interaction,
    .shell_surface_interaction = Seat::handle_seat_shell_surface_interaction,
    .op_delta = Seat::handle_seat_op_delta,
    .op_release = Seat::handle_seat_op_release,
    .pointer_position = Seat::handle_seat_pointer_position,
    .op_delta_touch = nullptr,
    .op_release_touch = nullptr,
    .op_cancel_touch = nullptr,
};

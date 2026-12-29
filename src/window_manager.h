#pragma once
#include "river-window-management-v1-client-protocol.h"
#include "river-xkb-bindings-v1-client-protocol.h"
#include "seat.h"
#include "window.h"
#include <cstdint>
#include <list>
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>

enum class State { Running, Unavailable, Finished };

class WindowManager {
public:
    WindowManager();
    ~WindowManager();
    WindowManager(const WindowManager&) = delete;

    void run();

private:
    void request_focus(Window& w);

    static void handle_global(void*, wl_registry* registry, uint32_t name, const char* interface,
                              uint32_t version);
    static void handle_global_remove(void*, struct wl_registry*, uint32_t);

    static void handle_wm_unavailable(void* data, struct river_window_manager_v1*);
    static void handle_wm_finished(void* data, struct river_window_manager_v1*);
    static void handle_wm_manage_start(void* data, struct river_window_manager_v1*);
    static void handle_wm_render_start(void* data, struct river_window_manager_v1*);
    static void handle_wm_session_locked(void* data, struct river_window_manager_v1*);
    static void handle_wm_session_unlocked(void* data, struct river_window_manager_v1*);
    static void handle_wm_window(void* data, struct river_window_manager_v1*,
                                 struct river_window_v1* id);
    static void handle_wm_output(void* data, struct river_window_manager_v1*,
                                 struct river_output_v1* id);
    static void handle_wm_seat(void* data, struct river_window_manager_v1*,
                               struct river_seat_v1* id);

    static const wl_registry_listener registry_listener;
    static const river_window_manager_v1_listener wm_listener;

    State state = State::Running;
    wl_display* display = nullptr;
    river_window_manager_v1* river = nullptr;
    river_xkb_bindings_v1* xkb = nullptr;

    std::list<Window> windows;
    std::list<Seat> seats;
};

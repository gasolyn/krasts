#pragma once
#include "binding.h"
#include "river-window-management-v1-client-protocol.h"
#include "window.h"
#include <list>
class Seat {
public:
    Seat(river_seat_v1* id);
    ~Seat();
    Seat(const Seat&) = delete;

    void request_focus(Window& w);
    void forget(Window* w);
    Window* apply_focus();
    bool has_pending_focus() const;

    Window* get_focused();

    void add_binding(river_xkb_bindings_v1* xkb, uint32_t keysym, uint32_t modifiers, Action act,
                     std::string arg = "");

    std::list<Binding>& get_bindings();

private:
    river_seat_v1* id;
    bool removed = false;

    Window* pending_focus = nullptr;
    Window* focused = nullptr;

    void focus(Window& w);

    static void handle_seat_removed(void*, struct river_seat_v1*);
    static void handle_seat_wl_seat(void*, struct river_seat_v1*, uint32_t);
    static void handle_seat_pointer_enter(void*, struct river_seat_v1*, struct river_window_v1*);
    static void handle_seat_pointer_leave(void*, struct river_seat_v1*);
    static void handle_seat_window_interaction(void*, struct river_seat_v1*,
                                               struct river_window_v1*);
    static void handle_seat_shell_surface_interaction(void*, struct river_seat_v1*,
                                                      struct river_shell_surface_v1*);
    static void handle_seat_op_delta(void*, struct river_seat_v1*, int32_t, int32_t);
    static void handle_seat_op_release(void*, struct river_seat_v1*);
    static void handle_seat_pointer_position(void*, struct river_seat_v1*, int32_t, int32_t);

    static const river_seat_v1_listener seat_listener;

    std::list<Binding> bindings;
};

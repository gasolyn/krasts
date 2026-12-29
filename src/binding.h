#pragma once
#include "river-xkb-bindings-v1-client-protocol.h"
#include <cstdint>

class Binding {
public:
    Binding(river_xkb_bindings_v1* xkb, river_seat_v1* seat, uint32_t keysym, uint32_t modifiers);
    ~Binding();
    Binding(const Binding&) = delete;

    bool wants_enable() const;
    bool is_pressed() const;

    void enable();
    void clear_pressed();

private:
    river_xkb_binding_v1* id;

    bool enabled = false;
    bool pressed = false;

    static void handle_xkb_pressed(void* data, struct river_xkb_binding_v1* river_xkb_binding_v1);
    static void handle_xkb_released(void* data, struct river_xkb_binding_v1* river_xkb_binding_v1);
    static void handle_xkb_stop_repeat(void* data,
                                       struct river_xkb_binding_v1* river_xkb_binding_v1);

    static const river_xkb_binding_v1_listener xkb_listener;
};

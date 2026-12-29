#pragma once
#include "river-xkb-bindings-v1-client-protocol.h"
#include <cstdint>
#include <string>

enum class Action { Spawn, Close, Quit };

class Binding {
public:
    Binding(river_xkb_bindings_v1* xkb, river_seat_v1* seat, uint32_t keysym, uint32_t modifiers,
            Action act, std::string arg = "");
    ~Binding();
    Binding(const Binding&) = delete;

    bool wants_enable() const;
    bool is_pressed() const;

    void enable();

    void clear_pressed();
    Action get_action() const;
    std::string get_argument() const;

private:
    river_xkb_binding_v1* id;

    bool enabled = false;
    bool pressed = false;

    Action action;
    std::string argument;

    static void handle_xkb_pressed(void* data, struct river_xkb_binding_v1* river_xkb_binding_v1);
    static void handle_xkb_released(void* data, struct river_xkb_binding_v1* river_xkb_binding_v1);
    static void handle_xkb_stop_repeat(void* data,
                                       struct river_xkb_binding_v1* river_xkb_binding_v1);

    static const river_xkb_binding_v1_listener xkb_listener;
};

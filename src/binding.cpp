#include "binding.h"
#include "river-xkb-bindings-v1-client-protocol.h"
#include <string>

Binding::Binding(river_xkb_bindings_v1* xkb, river_seat_v1* seat, uint32_t keysym,
                 uint32_t modifiers, Action act, std::string arg)
    : action(act), argument(arg) {
    id = river_xkb_bindings_v1_get_xkb_binding(xkb, seat, keysym, modifiers);
    river_xkb_binding_v1_add_listener(id, &xkb_listener, this);
}

Binding::~Binding() { river_xkb_binding_v1_destroy(id); }

void Binding::handle_xkb_pressed(void* data, struct river_xkb_binding_v1*) {
    Binding* self = static_cast<Binding*>(data);
    self->pressed = true;
}
void Binding::handle_xkb_released(void*, struct river_xkb_binding_v1*) {}
void Binding::handle_xkb_stop_repeat(void*, struct river_xkb_binding_v1*) {}

bool Binding::is_pressed() const { return pressed; }
bool Binding::wants_enable() const { return !enabled; }

Action Binding::get_action() const { return action; }
std::string Binding::get_argument() const { return argument; }

void Binding::enable() {
    river_xkb_binding_v1_enable(id);
    enabled = true;
}
void Binding::clear_pressed() { pressed = false; }

const river_xkb_binding_v1_listener Binding::xkb_listener = {
    .pressed = Binding::handle_xkb_pressed,
    .released = Binding::handle_xkb_released,
    .stop_repeat = Binding::handle_xkb_stop_repeat,
};

#include "seat.h"
#include "river-window-management-v1-client-protocol.h"

Seat::Seat(river_seat_v1* sid) : id(sid) {}
Seat::~Seat() { river_seat_v1_destroy(id); }

void Seat::focus(Window& w) { river_seat_v1_focus_window(id, w.river_window()); }

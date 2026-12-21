#pragma once
#include "river-window-management-v1-client-protocol.h"
#include "window.h"
class Seat {
public:
    Seat(river_seat_v1* id);
    ~Seat();
    Seat(const Seat&) = delete;

    void focus(Window& w);

private:
    river_seat_v1* id;
};

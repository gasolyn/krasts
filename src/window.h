#pragma once
#include "river-window-management-v1-client-protocol.h"

class Window {
public:
    Window(river_window_v1* id);
    ~Window();
    Window(const Window&) = delete;
    bool is_new() const;

    void propose_size(int width, int height);
    void mark_proposed();

private:
    river_window_v1* id;
    bool proposed = false;
};

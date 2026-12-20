#include "window.h"
#include "river-window-management-v1-client-protocol.h"

Window::Window(river_window_v1* wid) : id(wid) {}
Window::~Window() { river_window_v1_destroy(id); }

void Window::propose_size(int width, int height) {
    river_window_v1_propose_dimensions(id, width, height);
}

bool Window::is_new() const { return !proposed; }
void Window::mark_proposed() { proposed = true; }

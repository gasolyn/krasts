#include "window.h"
#include "river-window-management-v1-client-protocol.h"

Window::Window(river_window_v1* wid) : id(wid), node(river_window_v1_get_node(id)) {
    river_window_v1_add_listener(id, &window_listener, this);
}
Window::~Window() {
    river_node_v1_destroy(node);
    river_window_v1_destroy(id);
}

river_window_v1* Window::river_window() const { return id; }

void Window::propose_size(int width, int height) {
    river_window_v1_propose_dimensions(id, width, height);
}

void Window::set_position(int nx, int ny) {
    x = nx;
    y = ny;
}

void Window::apply_position() { river_node_v1_set_position(node, x, y); }

void Window::place_top() { river_node_v1_place_top(node); }

bool Window::is_closed() const { return closed; }
bool Window::is_new() const { return !proposed; }
void Window::mark_proposed() { proposed = true; }

void Window::handle_window_app_id(void*, struct river_window_v1*, const char*) {}
void Window::handle_window_title(void*, struct river_window_v1*, const char*) {}
void Window::handle_window_dimensions_hint(void*, struct river_window_v1*, int32_t, int32_t,
                                           int32_t, int32_t) {}
void Window::handle_window_parent(void*, struct river_window_v1*, struct river_window_v1*) {}
void Window::handle_window_decoration_hint(void*, struct river_window_v1*, uint32_t) {}
void Window::handle_window_pointer_move_requested(void*, struct river_window_v1*,
                                                  struct river_seat_v1*) {}
void Window::handle_window_pointer_resize_requested(void*, struct river_window_v1*,
                                                    struct river_seat_v1*, uint32_t) {}
void Window::handle_window_show_window_menu_requested(void*, struct river_window_v1*, int32_t,
                                                      int32_t) {}
void Window::handle_window_maximize_requested(void*, struct river_window_v1*) {}
void Window::handle_window_unmaximize_requested(void*, struct river_window_v1*) {}
void Window::handle_window_fullscreen_requested(void*, struct river_window_v1*,
                                                struct river_output_v1*) {}
void Window::handle_window_exit_fullscreen_requested(void*, struct river_window_v1*) {}
void Window::handle_window_minimize_requested(void*, struct river_window_v1*) {}
void Window::handle_window_unreliable_pid(void*, struct river_window_v1*, int32_t) {}
void Window::handle_window_presentation_hint(void*, struct river_window_v1*, uint32_t) {}
void Window::handle_window_identifier(void*, struct river_window_v1*, const char*) {}

void Window::handle_window_closed(void* data, struct river_window_v1*) {
    Window* self = static_cast<Window*>(data);
    self->closed = true;
}

void Window::handle_window_dimensions(void* data, struct river_window_v1*, int32_t width,
                                      int32_t height) {
    Window* self = static_cast<Window*>(data);
    self->width = width;
    self->height = height;
}

const river_window_v1_listener Window::window_listener{
    .closed = Window::handle_window_closed,
    .dimensions_hint = Window::handle_window_dimensions_hint,
    .dimensions = Window::handle_window_dimensions,
    .app_id = Window::handle_window_app_id,
    .title = Window::handle_window_title,
    .parent = Window::handle_window_parent,
    .decoration_hint = Window::handle_window_decoration_hint,
    .pointer_move_requested = Window::handle_window_pointer_move_requested,
    .pointer_resize_requested = Window::handle_window_pointer_resize_requested,
    .show_window_menu_requested = Window::handle_window_show_window_menu_requested,
    .maximize_requested = Window::handle_window_maximize_requested,
    .unmaximize_requested = Window::handle_window_unmaximize_requested,
    .fullscreen_requested = Window::handle_window_fullscreen_requested,
    .exit_fullscreen_requested = Window::handle_window_exit_fullscreen_requested,
    .minimize_requested = Window::handle_window_minimize_requested,
    .unreliable_pid = Window::handle_window_unreliable_pid,
    .presentation_hint = Window::handle_window_presentation_hint,
    .identifier = Window::handle_window_identifier,
    .capture_sessions = nullptr,
    .touch_move_requested = nullptr,
    .touch_resize_requested = nullptr,
};

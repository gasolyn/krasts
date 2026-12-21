#pragma once
#include "river-window-management-v1-client-protocol.h"

class Window {
public:
    Window(river_window_v1* id);
    ~Window();
    Window(const Window&) = delete;

    bool is_new() const;
    bool is_closed() const;

    void mark_proposed();

    void propose_size(int width, int height);
    void place_top();
    void set_position(int x, int y);
    void apply_position();

    river_window_v1* river_window() const;

private:
    river_window_v1* id;
    river_node_v1* node;
    bool proposed = false;
    bool closed = false;

    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;

    static void handle_window_closed(void* data, struct river_window_v1* river_window_v1);
    static void handle_window_dimensions(void* data, struct river_window_v1* river_window_v1,
                                         int32_t width, int32_t height);
    static void handle_window_dimensions_hint(void* data, struct river_window_v1* river_window_v1,
                                              int32_t min_width, int32_t min_height,
                                              int32_t max_width, int32_t max_height);
    static void handle_window_app_id(void* data, struct river_window_v1* river_window_v1,
                                     const char* app_id);
    static void handle_window_title(void* data, struct river_window_v1* river_window_v1,
                                    const char* title);
    static void handle_window_parent(void* data, struct river_window_v1* river_window_v1,
                                     struct river_window_v1* parent);
    static void handle_window_decoration_hint(void*, struct river_window_v1*, uint32_t);
    static void handle_window_pointer_move_requested(void*, struct river_window_v1*,
                                                     struct river_seat_v1*);
    static void handle_window_pointer_resize_requested(void*, struct river_window_v1*,
                                                       struct river_seat_v1*, uint32_t);
    static void handle_window_show_window_menu_requested(void*, struct river_window_v1*, int32_t,
                                                         int32_t);
    static void handle_window_maximize_requested(void*, struct river_window_v1*);
    static void handle_window_unmaximize_requested(void*, struct river_window_v1*);
    static void handle_window_fullscreen_requested(void*, struct river_window_v1*,
                                                   struct river_output_v1*);
    static void handle_window_exit_fullscreen_requested(void*, struct river_window_v1*);
    static void handle_window_minimize_requested(void*, struct river_window_v1*);
    static void handle_window_unreliable_pid(void*, struct river_window_v1*, int32_t);
    static void handle_window_presentation_hint(void*, struct river_window_v1*, uint32_t);
    static void handle_window_identifier(void*, struct river_window_v1*, const char*);

    static const river_window_v1_listener window_listener;
};

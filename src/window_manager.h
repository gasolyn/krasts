#pragma once
#include "river-window-management-v1-client-protocol.h"
#include <cstdint>
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>

class WindowManager {
public:
    WindowManager();
    ~WindowManager();
    WindowManager(const WindowManager&) = delete;

    void run();

private:
    static void handle_global(void*, wl_registry* registry, uint32_t name, const char* interface,
                              uint32_t version);
    static void handle_global_remove(void*, struct wl_registry*, uint32_t);
    static const wl_registry_listener registry_listener;

    wl_display* display = nullptr;
    river_window_manager_v1* river = nullptr;
};

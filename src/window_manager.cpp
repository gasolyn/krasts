#include "window_manager.h"
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>

WindowManager::WindowManager() {
    display = wl_display_connect(nullptr);
    if (display == nullptr) {
        throw std::runtime_error("Couldn't connect to display");
    }

    wl_registry* registry = wl_display_get_registry(display);
    wl_registry_add_listener(registry, &registry_listener, this);

    wl_display_roundtrip(display);
    if (river == nullptr) {
        wl_display_disconnect(display);
        throw std::runtime_error("River not found!");
    }
}

WindowManager::~WindowManager() { wl_display_disconnect(display); }

void WindowManager::run() {}

void WindowManager::handle_global(void* data, wl_registry* registry, uint32_t name,
                                  const char* interface, uint32_t version) {
    WindowManager* self = static_cast<WindowManager*>(data);
    if (strcmp(interface, river_window_manager_v1_interface.name) == 0 && version >= 4) {
        self->river = static_cast<river_window_manager_v1*>(
            wl_registry_bind(registry, name, &river_window_manager_v1_interface, 4));
    }
}
void WindowManager::handle_global_remove(void*, struct wl_registry*, uint32_t) {
    fprintf(stdout, "Global remove\n");
}

const wl_registry_listener WindowManager::registry_listener{
    .global = WindowManager::handle_global,
    .global_remove = WindowManager::handle_global_remove,
};

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <river-window-management-v1-client-protocol.h>
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>
#include <wayland-client.h>

static river_window_manager_v1* window_manager = nullptr;

static void handle_global(void*, wl_registry* registry, uint32_t name, const char* interface,
                          uint32_t version) {
    if (strcmp(interface, river_window_manager_v1_interface.name) == 0 && version >= 4) {
        window_manager = static_cast<river_window_manager_v1*>(
            wl_registry_bind(registry, name, &river_window_manager_v1_interface, 4));
    }
}

static void handle_global_remove(void*, struct wl_registry*, uint32_t) {
    fprintf(stdout, "global remove\n");
}

static const wl_registry_listener registry_listener = {
    .global = handle_global,
    .global_remove = handle_global_remove,
};

int main() {
    wl_display* display = wl_display_connect(nullptr);
    if (display == nullptr) {
        fprintf(stderr, "Couldn't connect to display\n");
        return 1;
    }
    wl_registry* registry = wl_display_get_registry(display);
    wl_registry_add_listener(registry, &registry_listener, nullptr);

    wl_display_roundtrip(display);
    if (window_manager == nullptr) {
        fprintf(stderr, "River not found!\n");
        wl_display_disconnect(display);
        return 1;
    }
    fprintf(stdout, "Connected to River\n");

    wl_display_disconnect(display);

    return 0;
}

#include <cstdio>
#include <wayland-client.h>

int main() {
    wl_display* display = wl_display_connect(nullptr);
    if (display == nullptr) {
        fprintf(stderr, "Couldn't connect to display\n");
        return 1;
    }
    fprintf(stdout, "Connected to Wayland display\n");
    wl_display_disconnect(display);
    return 0;
}

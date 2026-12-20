#include "window_manager.h"
#include <cstdio>
#include <exception>

int main() {
    try {
        WindowManager wm;
        wm.run();
        fprintf(stdout, "Connected to River!\n");
    } catch (const std::exception& e) {
        fprintf(stderr, "%s\n", e.what());
        return 1;
    }
    return 0;
}

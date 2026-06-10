#pragma once

#include <tuple>

namespace tafw {
    template<typename ui_t, typename... args_t>
    struct app {
        auto run() {};
    };
}

#define APP_ENTRY(app_t) \
int main(int argc, const char* argv[]) { \
    (void)argc; \
    (void)argv; \
    app_t app{}; \
    app.run(); \
    return 0; \
}

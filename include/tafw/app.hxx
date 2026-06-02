#pragma once

#include <tuple>

namespace tafw {
    template<typename... args_t>
    struct app {
        std::tuple<args_t...> m_data{};

        auto run() {};
    };
}

#define APP_ENTRY(app_t) \
int main(int argc, const char* argv[]) { \
    app_t app{}; \
    app.run(); \
    return 0; \
}
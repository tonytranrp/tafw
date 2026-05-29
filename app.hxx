#pragma once

#include <tuple>

namespace tafw {
    template<typename args_t...>
    struct app {
        std::tuple<args_t...> m_data{};
    };
}

#define APP_ENTRY(app_t) \
int main() { \
    app_t app{}; \
    app.run(); \
    return 0; \
}
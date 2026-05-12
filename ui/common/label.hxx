#pragma once

namespace tafw {
    template<std::string_view text_v>
    struct label_impl {};
    static constexpr label_impl label{};
}
#pragma once

#include <tafw/util/static_string.hxx>

namespace tafw {
    template<tafw::static_string text_v = "Label">
    struct label_impl {
        template<tafw::static_string new_text_v>
        inline consteval auto text() const {
            return label_impl<new_text_v>{};
        }
    };
    static constexpr label_impl<> label{};
}
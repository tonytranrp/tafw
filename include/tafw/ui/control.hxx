#pragma once

namespace tafw {
    template<auto implementation_v = nullptr>
    struct control {
        template<auto impl_v>
        inline consteval auto of() const {
            return control<impl_v>{};
        }
        template<auto child_v>
        inline consteval auto with() const {
            return control<implementation_v>{};
        }
    };
    static constexpr control<> ctl{};
}
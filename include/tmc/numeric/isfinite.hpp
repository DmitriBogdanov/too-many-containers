// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Constexpr-friendly niebloid version of `std::isfinite`
//

#pragma once

#include <cmath>    // std::isfinite()
#include <concepts> // std::floating_point<>

#include <tmc/numeric/isinf.hpp> // tmc::isinf
#include <tmc/numeric/isnan.hpp> // tmc::isnan


namespace tmc {
    
struct isfinite_fn {
    
    template <std::floating_point T>
    [[nodiscard]] static constexpr auto operator()( T value ) noexcept
        -> bool
    {
        if consteval {
            
            return not tmc::isnan( value ) and not tmc::isinf( value );
            
        } else {
            
            return std::isfinite( value );
            
        }
    }
    
};

inline constexpr auto isfinite = isfinite_fn{};

} // namespace tmc

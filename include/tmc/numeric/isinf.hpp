// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Constexpr-friendly niebloid version of `std::isinf`
//

#pragma once

#include <cmath>    // std::isinf()
#include <concepts> // std::floating_point<>
#include <limits>   // std::numeric_limits<>


namespace tmc {
    
struct isinf_fn {
    
    template <std::floating_point T>
    [[nodiscard]] static constexpr auto operator()( T value ) noexcept
        -> bool
    {
        if consteval {
            
            const auto is_positive_inf = [&]{ return value == +std::numeric_limits<T>::infinity(); };
            const auto is_negative_inf = [&]{ return value == -std::numeric_limits<T>::infinity(); };
            
            return is_positive_inf() or is_negative_inf();
            
        } else {
            
            return std::isinf( value );
            
        }
    }
    
};

inline constexpr auto isinf = isinf_fn{};

} // namespace tmc

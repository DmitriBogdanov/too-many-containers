// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Constexpr-friendly niebloid version of `std::isnan`
//

#pragma once

#include <cmath>    // std::isnan()
#include <concepts> // std::floating_point<>


namespace tmc {

struct isnan_fn {
    
    template <std::floating_point T>
    [[nodiscard]] static constexpr auto operator()( T value ) noexcept
        -> bool
    {
        if consteval {
            
            return value != value; // cannot produce FE_INVALID since compile-time signaling NaN is a failure
            
        } else {
            
            return std::isnan( value ); // does not raise FE_INVALID
            
        }
    }
    
};
    
inline constexpr auto isnan = isnan_fn{};

} // namespace tmc

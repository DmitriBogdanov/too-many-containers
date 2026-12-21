// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Constexpr-friendly niebloid version of `std::abs()`
//

#pragma once

#include <tmc/concept/is_arithmetic.hpp> // tmc::is_arithmetic<>


namespace tmc {

struct abs_fn {
    
    template <tmc::is_arithmetic T>
    [[nodiscard]] static constexpr auto operator()( T value ) noexcept
        -> T
    {
        return value >= T( 0 ) ? value : -value;
    }
    
};
    
inline constexpr auto abs = abs_fn{};

} // namespace tmc

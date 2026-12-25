// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content: 
// 
//    Bitmask with `1` in bits below and including given position.
//
//    Assumes valid position in a [ 0, digits ) range.
//

#pragma once

#include <concepts> // std::unsigned_integral<>


namespace tmc {

template <std::unsigned_integral T>
struct inclusive_lower_mask_fn {
    
    [[nodiscard]] static constexpr auto operator()( int bit ) noexcept
        -> T
    {
        const auto exclusive_pivot_mask = T( 1 ) << bit;
        const auto exclusive_lower_mask = exclusive_pivot_mask - T( 1 );
        
        return exclusive_pivot_mask | exclusive_lower_mask;
    }
    
};

template <std::unsigned_integral T>
inline constexpr auto inclusive_lower_mask = inclusive_lower_mask_fn<T>{};
    
} // namespace tmc

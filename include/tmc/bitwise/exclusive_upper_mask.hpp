// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content: 
// 
//    Bitmask with `1` in bits strictly above given position.
//
//    Assumes valid position in a [ 0, digits ) range.
//

#pragma once

#include <concepts> // std::unsigned_integral<>


namespace tmc {

template <std::unsigned_integral T>
struct exclusive_upper_mask_fn {
    
    [[nodiscard]] static constexpr auto operator()( int bit ) noexcept
        -> T
    {
        const auto inclusive_upper_mask = ~T( 0 ) << bit;
        const auto exclusive_pivot_mask =  T( 1 ) << bit;
        
        return inclusive_upper_mask & ~exclusive_pivot_mask;
    }
    
};

template <std::unsigned_integral T>
inline constexpr auto exclusive_lower_mask = exclusive_upper_mask_fn<T>{};
    
} // namespace tmc

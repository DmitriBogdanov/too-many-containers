// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content: 
// 
//    Upwards alignment of pointer offsets
//

#pragma once

#include <bit>     // std::has_single_bit()
#include <cstddef> // std::size_t


namespace tmc {

template <std::size_t alignment>
    requires (std::has_single_bit( alignment ))
struct upwards_aligned_fn {
    
    [[nodiscard]] static constexpr auto operator()( std::size_t offset ) noexcept
        -> std::size_t
    {
        constexpr std::size_t exclusive_lower_mask = alignment - std::size_t( 1 );
        constexpr std::size_t inclusive_upper_mask = ~exclusive_lower_mask;
        
        return (offset + exclusive_lower_mask) & inclusive_upper_mask;
    }
    
};

template <std::size_t alignment>
inline constexpr auto upwards_aligned = upwards_aligned_fn<alignment>{};
    
} // namespace tmc

// Note:
//
//    Under [basic.align] every valid alignment must be a non-negative integral power of two.
//     
//    Given this assumption, we can align upwards in 2 instructions using bitwise arithmetic, for example:
//
//       alignment = 8, offset = 5
//       
//       0000 1000 - alignment
//       0000 0111 - lower_mask
//       1111 1000 - upper_mask
//    
//       0000 0110 - offset
//    
//       0000 1101 - (offset + lower_mask)
//       0000 1000 - (offset + lower_mask) & upper_mask
//

// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
// 
//    Standalone niebloid implementation of `std::move()`
//

#pragma once

#include <type_traits> // std::remove_reference_t<>


namespace tmc {

struct move_fn {
    
    template <class T>
    [[nodiscard]] static constexpr auto operator()( T && value )
        -> decltype(auto)
    {
        using value_type = std::remove_reference_t<T>;
        
        return static_cast<value_type &&>( static_cast<T &&>( value ) );
    }
    
};

inline constexpr auto move = move_fn{};

} // namespace tmc

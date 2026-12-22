// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
// 
//    Niebloid version of `std::move()`
//

#pragma once

#include <utility> // std::move()

#include <tmc/utility/forward.hpp> // tmc::forward<>


namespace tmc {
    
struct move_fn {
    
    template <class T>
    [[nodiscard]] static constexpr auto operator()( T && value )
        -> decltype(auto)
    {
        return std::move( tmc::forward<T>( value ) );
    }
    
};

inline constexpr auto move = move_fn{};

} // namespace tmc

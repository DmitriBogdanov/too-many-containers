// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content: 
// 
//    Standalone niebloid implementation of `std::forward()`
//

#pragma once


namespace tmc {

template <class T>
struct forward_fn {
    
    template <class U>
    [[nodiscard]] static constexpr auto operator()( U && arg )
        -> decltype(auto)
    {
        return static_cast<T &&>( arg );
    }
    
};

template <class T>
inline constexpr auto forward = forward_fn<T>{};
    
} // namespace tmc

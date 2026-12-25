// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content: 
// 
//    Niebloid version of `std::addressof()`
//

#pragma once

#include <memory> // std::addressof()


namespace tmc {

struct addressof_fn {
    
    template <class T>
    [[nodiscard]] static constexpr auto operator()( T && arg )
        -> auto
    {
        return std::addressof( arg );
    }
    
};

inline constexpr auto addressof = addressof_fn{};
    
} // namespace tmc

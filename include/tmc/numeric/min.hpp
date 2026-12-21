// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Niebloid version of `std::min()`
//

#pragma once

#include <concepts> // std::strict_weak_order<>

#include <tmc/functional/invoke.hpp> // tmc::invoke
#include <tmc/functional/less.hpp>   // tmc::less


namespace tmc {

struct min_fn {
    
    template <class T, std::strict_weak_order<T, T> Comp = tmc::less>
    [[nodiscard]] static constexpr auto operator()( const T & lhs, const T & rhs, Comp comp = {} ) noexcept
        -> const T &
    {
        return tmc::invoke( comp, lhs, rhs ) ? lhs : rhs;
    }
    
};

inline constexpr auto min = min_fn{};

} // namespace tmc

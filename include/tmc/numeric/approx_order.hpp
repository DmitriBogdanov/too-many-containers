// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Approximate floating-point ordering.
//
//    Finite values with an absolute difference below certain tolerance (relative or absolute)
//    are considered equal, such behaviour preserves partial ordering of finite floats.
//    Non-finite values preserve their usual order.
//

#pragma once

#include <compare>  // std::partial_ordering
#include <concepts> // std::floating_point<>
#include <limits>   // std::numeric_limits<>

#include <tmc/numeric/abs.hpp>      // tmc::abs
#include <tmc/numeric/absdiff.hpp>  // tmc::absdiff
#include <tmc/numeric/isfinite.hpp> // tmc::isfinite
#include <tmc/numeric/max.hpp>      // tmc::max


namespace tmc {
    
struct approx_order_fn {
    
    template <std::floating_point T>
    [[nodiscard]] static constexpr auto operator()(
        T lhs, T rhs, T abs_tol = std::numeric_limits<T>::epsilon(), T rel_tol = std::numeric_limits<T>::epsilon()
    ) noexcept
        -> auto
    {
        if (tmc::isfinite( lhs ) and tmc::isfinite( rhs )) {
            
            const T  magnitude = tmc::max( tmc::abs( lhs ), tmc::abs( rhs ) );
            
            const T difference = tmc::absdiff( lhs, rhs );
            
            const bool clamped = (magnitude < T( 1 )) ? (difference < abs_tol) : (difference < rel_tol * magnitude);
            
            if (clamped) return std::partial_ordering::equivalent;
            
        }
        
        return std::partial_order( lhs, rhs );
    }
    
};

inline constexpr auto approx_order = approx_order_fn{};

} // namespace tmc

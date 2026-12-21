// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Floating-point wrapper that compares using `tmc::approx_order`.
//
//    A convenient and constexpr-friendly way of comparing floats with tolerance.
//

#pragma once

#include <compare>  // std::partial_ordering, std::is_eq()
#include <concepts> // std::floating_point<>
#include <limits>   // std::numeric_limits<>

#include <tmc/numeric/approx_order.hpp> // tmc::approx_order


namespace tmc {

template <
    std::floating_point auto abs_tolerance /* = epsilon */, 
    std::floating_point auto rel_tolerance = abs_tolerance
>
    requires std::same_as<decltype( abs_tolerance ), decltype( rel_tolerance )>
struct approx {

    using value_type = decltype( abs_tolerance );
    
    constexpr static value_type absolute_tolerance = abs_tolerance;
    constexpr static value_type relative_tolerance = rel_tolerance;

    value_type value = {};

public:

    // Implicit conversion constructor enables heterogenous comparison with other
    // arithmetic types (they get implicitly converted before comparison), cases
    // where such conversion is narrowing should be caught by compiler warnings
    
    [[nodiscard]] constexpr approx( value_type value ) noexcept : value( value ) {}

    // Approximate comparator
    //
    //    Note: Partial ordering does not synthesize equality unless we explicitly specify it
    //
    
    [[nodiscard]] constexpr std::partial_ordering operator<=>( approx other ) const noexcept {
        
        return tmc::approx_order( this->value, other.value, absolute_tolerance, relative_tolerance );
        
    }
    
    [[nodiscard]] constexpr bool operator==( approx other ) const noexcept { return std::is_eq( *this <=> other ); };
    
};

// CTAD guides
//
//    `tmc::approx{ value }` should deduce for floating-point values using their corresponding epsilon as default tolerance, 
//    non-floating-point cases such as `tmc::approx{ 0 }` should be discarded unless precision is explicitly provided.
//

template <std::floating_point T>
approx( T ) -> approx<std::numeric_limits<T>::epsilon(), std::numeric_limits<T>::epsilon()>;

} // namespace tmc

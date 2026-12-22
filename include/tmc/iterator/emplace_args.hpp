// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Tuple forwarding a pack of constructor arguments
//
//    This type should be distinct from a regular tuple in order to disambiguate cases 
//    that forward multiple arguments to a class that can be constructed from a tuple.
//    
//    In standard closure fashion, R-value references are captured as values to avoid dangling:
//    
//       tmc::emplace_args{ ... <  const reference> ... } -> tmc::emplace_args< ... const T & ... >
//       tmc::emplace_args{ ... <l-value reference> ... } -> tmc::emplace_args< ...       T & ... >
//       tmc::emplace_args{ ... <r-value reference> ... } -> tmc::emplace_args< ...       T   ... >
//       tmc::emplace_args{ ... <            value> ... } -> tmc::emplace_args< ...       T   ... >
//

#pragma once

#include <tmc/container/tuple.hpp>                      // tmc::tuple<>
#include <tmc/requirement/is_nothrow_constructible.hpp> // tmc::is_nothrow_constructible<>
#include <tmc/utility/forward.hpp>                      // tmc::forward<>


namespace tmc {

template <class... Args>
struct emplace_args {
    
    using value_type = tmc::tuple<Args...>;
    
    value_type value;
    
    constexpr emplace_args( Args && ... args ) noexcept(tmc::is_nothrow_constructible<value_type, Args...>)
        : value( tmc::forward<Args>( args )... )
    {}
    
};

template <class... Args>
emplace_args( Args && ... ) -> emplace_args<Args...>;

// Note: Dedicated factory function isn't particularly necessary since `tmc::emplace_args{ ... }`
//       is well-defined as is, but we still provide it for uniformity with similar `std` classes.

template <class... Args>
[[nodiscard]] constexpr auto make_emplace_args( Args && ... args )
    noexcept (tmc::is_nothrow_constructible<tmc::emplace_args<Args...>, Args...>)
{
    return tmc::emplace_args<Args...>{ tmc::forward<Args>( args )... };
}

} // namespace tmc

// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//    
//    `std::source_location` capture wrapper
//    
//    Problem:
//    
//       We want to write variadic functions that capture `std::source_location`, yet there is no way to
//       have a default `std::source_location` parameter after the argument pack, e.g. this will not work:
//       
//       > template <class Args...>
//       > void function( std::format_string<Args...> fmt, Args && ... args, std::source_location loc = ... );
//    
//    Solution:
//    
//       For functions that have a fixed non-variadic parameter (such as `std::format_string<Args...>`)
//       this parameter can be "exploited" by adding a thin wrapper around it that
//       automatically captures `std::source_location` in its constructor.
//

#pragma once

#include <concepts>        // std::constructible_from<>
#include <source_location> // std::source_location

#include <tmc/utility/forward.hpp> // tmc::forward<>


namespace tmc {

template <class T, class S = std::source_location>
struct source_location_capture {
    
    T val;
    S loc;

    template <class Arg>
        requires std::constructible_from<T, Arg>
    consteval source_location_capture( Arg && arg, S loc = S::current() ) noexcept
        : val( tmc::forward<Arg>( arg ) ), loc( loc ) {}
        
};

} // namespace tmc

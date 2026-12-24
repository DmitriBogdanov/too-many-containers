// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content: 
// 
//    Standalone niebloid implementation of `std::declval()`
//

#pragma once

#include <tmc/concept/is_always_false.hpp> // tmc::is_always_false<>


namespace tmc::detail {
    
template <class T> T && declare_rvalue_reference( int  );
template <class T> T    declare_rvalue_reference( long );

// Note:
// 
//    Conceptual implementation of declval should return `std::add_rvalue_reference<T>`.
//
//    To avoid instantiating a type trait every time (and bringing its transitive include) 
//    we can use the same trick as libstdc++ / libc++ and select case with cheap SFINAE.
//
//    For all non-void types `declare_rvalue_reference<T>( 0 )` will select `int` 
//    overload as most fitting and return `T &&`.
// 
//    For void type instantiation of `void &&` fails which causes `long` overload
//    to take priority and return `void`.
// 

} // namespace tmc::detail


namespace tmc {

template <class T>
struct declval_fn {
    
    [[nodiscard]] static constexpr auto operator()()
        -> decltype( detail::declare_rvalue_reference<T>( 0 ) )
    {
        static_assert( "`tmc::declval` cannot be used in evaluated context" );
    }
    
};

template <class T>
inline auto declval = declval_fn<T>{};

} // namespace tmc

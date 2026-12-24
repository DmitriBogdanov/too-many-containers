// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

#pragma once

// Content:
//
//    Optional-returning API for invoking algorithms that requires non-empty ranges
//
//    This enables safe single-line expressions for algorithm invocation, for example:
//    
//       > const auto max = tmc::try_execute( std::ranges::max, range ).value_or( 0 );
//
//    If passed functor returns `void`, optional is replaced with `std::true_type`.
//

#include <concepts>    // std::invocable<>
#include <functional>  // std::invoke()
#include <optional>    // std::optional<>
#include <ranges>      // std::ranges::input_range<>, std::ranges::empty()
#include <type_traits> // std::conditional_t<>, std::invoke_result_t<>, std::true_type
#include <utility>     // std::forward()

#include <tmc/concept/is_non_void.hpp> // tmc::is_non_void


namespace tmc {

template <class Func, class Range, class... Args>
    requires std::ranges::input_range<Range> and std::invocable<Func, Range, Args...>
class try_execute_result {
    
    using invoke_result = std::invoke_result_t<Func, Range, Args...>;
    
public:

    using type = std::conditional_t<tmc::is_non_void<invoke_result>, std::optional<invoke_result>, std::true_type>;
    
};

template <class Func, class Range, class... Args>
    requires std::ranges::input_range<Range> and std::invocable<Func, Range, Args...>
using try_execute_result_t = tmc::try_execute_result<Func, Range, Args...>::type;

} // namespace tmc


namespace tmc {

struct try_execute_fn {
    
    template <class Func, class Range, class... Args>
        requires std::ranges::input_range<Range> and std::invocable<Func, Range, Args...>
    static constexpr auto operator()( Func && func, Range && range, Args && ... args )
        -> tmc::try_execute_result_t<Func, Range, Args...>
    {
        using result_type = tmc::try_execute_result_t<Func, Range, Args...>;
        
        if (std::ranges::empty( range )) return result_type{};
        
        if constexpr (tmc::is_non_void<std::invoke_result_t<Func, Range, Args...>>) {
            
            return result_type{ std::invoke( func, std::forward<Range>( range ), std::forward<Args>( args )... ) };
            
        }
        else {
            
            std::invoke( func, std::forward<Range>( range ), std::forward<Args>( args )... );
            
            return result_type{};
            
        }
    }
    
};
    
inline constexpr auto try_execute = try_execute_fn{};
    
} // namespace tmc

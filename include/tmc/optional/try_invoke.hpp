// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Optional-returning API for invoking nullable function objects (e.g. `std::function`)
//
//    This enables safe single-line expressions for functor invocation, for example:
//    
//       > const auto value = tmc::try_invoke( func, arg ).value_or( 0 );
//
//    If passed functor returns `void`, optional is replaced with boolean.
//

#pragma once

#include <concepts>    // std::invocable<>
#include <optional>    // std::optional<>
#include <type_traits> // std::conditional_t<>, std::invoke_result_t<>

#include <tmc/concept/is_bool_testable.hpp> // tmc::is_bool_testable<>
#include <tmc/concept/is_non_void.hpp>      // tmc::is_non_void<>
#include <tmc/functional/invoke.hpp>        // tmc::invoke
#include <tmc/utility/forward.hpp>          // tmc::forward

namespace tmc {

template <class Func, class... Args>
    requires std::invocable<Func, Args...>
class try_invoke_result {
    
    using invoke_result = std::invoke_result_t<Func, Args...>;
    
public:

    using type = std::conditional_t<tmc::is_non_void<invoke_result>, std::optional<invoke_result>, bool>;
    
};

template <class Func, class... Args>
    requires std::invocable<Func, Args...>
using try_invoke_result_t = tmc::try_invoke_result<Func, Args...>::type;

} // namespace tmc


namespace tmc {

struct try_invoke_fn {
    
    template <class Func, class... Args>
        requires std::invocable<Func, Args...>
    static constexpr auto operator()( Func && func, Args && ... args )
        -> tmc::try_invoke_result_t<Func, Args...>
    {
        using result_type = tmc::try_invoke_result_t<Func, Args...>;
        
        constexpr bool requires_test = tmc::is_boolean_testable<Func>;
        constexpr bool returns_value = tmc::is_non_void<std::invoke_result_t<Func, Args...>>;
        
        if constexpr (requires_test) {
            
            if constexpr (returns_value) {
                
                return func ? result_type{ tmc::invoke( func, tmc::forward<Args>( args )... ) } : result_type{};
                
            }
            else {
                
                return func ? (tmc::invoke( func, tmc::forward<Args>( args )... ), true) : false;
                
            }
            
        }
        else {
            
            if constexpr (returns_value) {
                
                return result_type{ tmc::invoke( func, tmc::forward<Args>( args )... ) };
                
            }
            else {
                
                return (tmc::invoke( func, tmc::forward<Args>( args )... ), true);
                
            }
        }
    }
    
};

inline constexpr auto try_invoke = try_invoke_fn{};

} // namespace tmc

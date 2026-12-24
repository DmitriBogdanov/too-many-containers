// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Optional-returning API for popping from stacks and queues
//
//    Can be used in a loop to consume values until completion, e.g.:
//    
//       > while (const auto opt = tmc::try_pop( queue )) { /* process value */ }
//    
//    In particular, this can be very convenient when ingesting a queue of values that are nullable themselves:
//    
//       > while (const auto val = tmc::try_pop( queue ).value_or( {} )) { /* process value */ } 
//

#pragma once

#include <optional>    // std::optional<>
#include <type_traits> // std::conditional_t<>

#include <tmc/concept/has_empty.hpp>       // tmc::has_empty<>
#include <tmc/concept/has_front.hpp>       // tmc::has_front<>
#include <tmc/concept/has_pop.hpp>         // tmc::has_pop<>
#include <tmc/concept/has_top.hpp>         // tmc::has_top<>
#include <tmc/concept/is_always_false.hpp> // tmc::is_always_false<>
#include <tmc/utility/declval.hpp>         // tmc::declval
#include <tmc/utility/move.hpp>            // tmc::move


namespace tmc::detail {

template <class C> concept is_stack = tmc::has_empty<C> and tmc::has_pop<C> and not tmc::has_front<C> and     tmc::has_top<C>;
template <class C> concept is_queue = tmc::has_empty<C> and tmc::has_pop<C> and     tmc::has_front<C> and not tmc::has_top<C>;

} // namespace tmc::detail


namespace tmc {
    
template <class C>
struct try_pop_result {
    
    static_assert( tmc::is_always_false<C>, "Invalid instantiation of `tmc::try_pop_result`" );
    
};

template <class C>
    requires detail::is_stack<C> and detail::is_queue<C>
struct try_pop_result<C> {
    
    static_assert( tmc::is_always_false<C>, "Ambiguous instantiation of `tmc::try_pop_result`" );
    
};

template <detail::is_stack C>
struct try_pop_result<C> {
    
    using type = std::optional<std::remove_reference_t<decltype( tmc::declval<C>().top() )>>;
    
};

template <detail::is_queue C>
struct try_pop_result<C> {
    
    using type = std::optional<std::remove_reference_t<decltype( tmc::declval<C>().front() )>>;
    
};

template <class C>
    requires (detail::is_stack<C> or detail::is_queue<C>) and (detail::is_stack<C> != detail::is_queue<C>)
using try_pop_result_t = tmc::try_pop_result<C>::type;

} // namespace tmc


namespace tmc {

struct try_pop_fn {
    
    template <class C>
        requires (detail::is_stack<C> or detail::is_queue<C>) and (detail::is_stack<C> != detail::is_queue<C>)
    static constexpr auto operator()( C & container )
        -> tmc::try_pop_result_t<C>
    {
        using result_type = try_pop_result_t<C>;
        
        if (container.empty()) return result_type{};
        
        if constexpr (detail::is_stack<C>) {
            
            auto result = result_type{ tmc::move( container.top() ) };
            
            container.pop();
            
            return result;
        }
        else {
            
            auto result = result_type{ tmc::move( container.front() ) };
            
            container.pop();
            
            return result;
        }
    }
    
};

inline constexpr auto try_pop = try_pop_fn{};

} // namespace tmc

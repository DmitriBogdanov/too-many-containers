// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Output iterator using `container.try_emplace()`
// 
//    API matches the standard back inserter, with additional unpacking capabilities using `tmc::emplace_args<>`.
//

#pragma once

#include <cstddef>  // std::ptrdiff_t
#include <iterator> // std::output_iterator_tag

#include <tmc/concept/has_try_emplace.hpp> // tmc::has_try_emplace<>
#include <tmc/iterator/emplace_args.hpp>   // tmc::emplace_args<>
#include <tmc/memory/addressof.hpp>         // tmc::addressof
#include <tmc/utility/forward.hpp>         // tmc::forward
#include <tmc/utility/move.hpp>            // tmc::move


namespace tmc {

template <class Container>
struct try_emplace_iterator {
    
    using iterator_category = std::output_iterator_tag;
    using value_type        = void;
    using difference_type   = std::ptrdiff_t;
    using pointer           = void;
    using reference         = void;
    using container_type    = Container;

protected:

    container_type * c;

public:

    [[nodiscard]] explicit constexpr try_emplace_iterator( container_type & c ) noexcept : c( tmc::addressof( c ) ) {}

    constexpr try_emplace_iterator & operator* (   ) noexcept { return *this; }
    constexpr try_emplace_iterator & operator++(   ) noexcept { return *this; }
    constexpr try_emplace_iterator & operator++(int) noexcept { return *this; }

    // Single-argument emplacement
    
    template <class Arg>
        requires tmc::has_try_emplace<container_type, Arg>
    constexpr auto operator=( Arg && arg )
        -> try_emplace_iterator &
    {
        this->c->try_emplace( tmc::forward<Arg>( arg ) );
        
        return *this;
    }

    // Multi-argument emplacement with `tmc::emplace_args<>`
    
    template <class... Args>
        requires tmc::has_try_emplace<container_type, Args...>
    constexpr auto operator=( tmc::emplace_args<Args...> && packed_args )
        -> try_emplace_iterator &
    {
        const auto emplace = [&]( auto && ... args ) { this->c->try_emplace( tmc::forward<decltype(args)>( args )... ); };
        
        tmc::apply( emplace, tmc::move( packed_args.value ) );
        
        return *this;
    }

    template <class... Args>
        requires tmc::has_try_emplace<container_type, Args...>
    constexpr auto operator=( tmc::emplace_args<Args...> & packed_args )
        -> try_emplace_iterator &
    {
        const auto emplace = [&]( auto && ... args ) { this->c->try_emplace( tmc::forward<decltype(args)>( args )... ); };
        
        tmc::apply( emplace, packed_args.value );
        
        return *this;
    }

    template <class... Args>
        requires tmc::has_try_emplace<container_type, Args...>
    constexpr auto operator=( const tmc::emplace_args<Args...> & packed_args )
        -> try_emplace_iterator &
    {
        const auto emplace = [&]( auto && ... args ) { this->c->try_emplace( tmc::forward<decltype(args)>( args )... ); };
        
        tmc::apply( emplace, packed_args.value );
        
        return *this;
    }
    
};

template <class Container>
[[nodiscard]] constexpr auto try_emplacer( Container & c ) noexcept {
    
    return tmc::try_emplace_iterator<Container>{ c };
    
}

} // namespace tmc

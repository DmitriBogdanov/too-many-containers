// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Output iterator using `container.emplace_back()`
// 
//    API matches the standard back inserter, with additional unpacking capabilities using `tmc::emplace_args<>`.
//

#pragma once

#include <cstddef>  // std::ptrdiff_t
#include <iterator> // std::output_iterator_tag

#include <tmc/concept/has_emplace_back.hpp> // tmc::has_emplace_back<>
#include <tmc/iterator/emplace_args.hpp>    // tmc::emplace_args<>
#include <tmc/memory/addressof.hpp>         // tmc::addressof
#include <tmc/utility/forward.hpp>          // tmc::forward
#include <tmc/utility/move.hpp>             // tmc::move


namespace tmc {

template <class Container>
struct back_emplace_iterator {
    
    using iterator_category = std::output_iterator_tag;
    using value_type        = void;
    using difference_type   = std::ptrdiff_t;
    using pointer           = void;
    using reference         = void;
    using container_type    = Container;

protected:

    container_type * c;

public:

    [[nodiscard]] explicit constexpr back_emplace_iterator( container_type & c ) noexcept : c( tmc::addressof( c ) ) {}

    constexpr back_emplace_iterator & operator* (   ) noexcept { return *this; }
    constexpr back_emplace_iterator & operator++(   ) noexcept { return *this; }
    constexpr back_emplace_iterator & operator++(int) noexcept { return *this; }

    // Single-argument emplacement
    
    template <class Arg>
        requires tmc::has_emplace_back<container_type, Arg>
    constexpr auto operator=( Arg && arg )
        -> back_emplace_iterator &
    {
        this->c->emplace_back( tmc::forward<Arg>( arg ) );
        
        return *this;
    }

    // Multi-argument emplacement with `tmc::emplace_args<>`
    
    template <class... Args>
        requires tmc::has_emplace_back<container_type, Args...>
    constexpr auto operator=( tmc::emplace_args<Args...> && packed_args )
        -> back_emplace_iterator &
    {
        const auto emplace = [&]( auto && ... args ) { this->c->emplace_back( tmc::forward<decltype(args)>( args )... ); };
        
        tmc::apply( emplace, tmc::move( packed_args.value ) );
        
        return *this;
    }

    template <class... Args>
        requires tmc::has_emplace_back<container_type, Args...>
    constexpr auto operator=( tmc::emplace_args<Args...> & packed_args )
        -> back_emplace_iterator &
    {
        const auto emplace = [&]( auto && ... args ) { this->c->emplace_back( tmc::forward<decltype(args)>( args )... ); };
        
        tmc::apply( emplace, packed_args.value );
        
        return *this;
    }

    template <class... Args>
        requires tmc::has_emplace_back<container_type, Args...>
    constexpr auto operator=( const tmc::emplace_args<Args...> & packed_args)
        -> back_emplace_iterator &
    {
        const auto emplace = [&]( auto && ... args ) { this->c->emplace_back( tmc::forward<decltype(args)>( args )... ); };
        
        tmc::apply( emplace, packed_args.value );
        
        return *this;
    }
    
};

template <class Container>
[[nodiscard]] constexpr auto back_emplacer( Container & c ) noexcept {
    
    return tmc::back_emplace_iterator<Container>{ c };
    
}

} // namespace tmc

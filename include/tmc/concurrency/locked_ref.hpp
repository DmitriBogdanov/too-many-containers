// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

#pragma once

// Content: 
// 
//    Reference that locks the underlying value for its lifetime, in a way it can be
//    interpreted as an `std::atomic_ref<>` equivalent usable for non-atomic objects.
//

#include <concepts> // std::constructible_from<>, std::assignable_from<>
#include <mutex>    // std::scoped_lock<>

#include <tmc/memory/addressof.hpp>                     // tmc::addressof
#include <tmc/requirement/is_nothrow_constructible.hpp> // tmc::is_nothrow_constructible<>
#include <tmc/utility/forward.hpp>                      // tmc::forward


namespace tmc {

template <class T, class Guard>
struct locked_ref {
    
    using value_type = T;
    using guard_type = Guard;

    using reference = value_type &;
    using pointer   = value_type *;

private:

    reference  value;
    guard_type guard;

public:

    template <class... Args>
        requires std::constructible_from<guard_type, Args...>
    [[nodiscard]] constexpr locked_ref( reference value, Args && ... args )
        noexcept(tmc::is_nothrow_constructible<guard_type, Args...>)
    :
        value( value ), guard( tmc::forward<Args>( args )... )
    {}

    // Reference is non-nullable and cannot be rebound
    
    locked_ref() = delete;

    locked_ref( const locked_ref &  ) = delete;
    locked_ref(       locked_ref && ) = delete;

    locked_ref & operator=( const locked_ref &  ) = delete;
    locked_ref & operator=(       locked_ref && ) = delete;

    // Assignment applies to the underlying object
    
    template <class Arg>
        requires std::assignable_from<reference, Arg>
    constexpr auto operator=( Arg && arg )
        -> locked_ref &
    {
        this->value = tmc::forward<Arg>( arg );

        return *this;
    }

    // Underlying access
    
    [[nodiscard]] constexpr operator reference() const noexcept { return this->value; }

    [[nodiscard]] constexpr reference      get() const noexcept { return this->value; }

    [[nodiscard]] constexpr pointer operator->() const noexcept { return tmc::addressof( this->value ); }
    
};

// Default CTAD deduces a scoped lock over all the passed mutexes, for
// arbitrary lock types with arbitrary arguments (e.g. lock acquire
// policies) full parameters should be specified instead.

template <class T, class... Args>
locked_ref( T &, Args... ) -> locked_ref<T, std::scoped_lock<Args...>>;

} // namespace tmc

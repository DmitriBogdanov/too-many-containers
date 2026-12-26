// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content: 
// 
//    Allocator that throws on invocation
//
//    Used to guarantee lack of heap allocation or as a building block of memory arenas
//

#pragma once

#include <cstddef> // std::size_t, std::byte
#include <new>     // std::bad_alloc


namespace tmc {

template <class T = std::byte>
struct null_allocator {
    
    template <class U> friend struct null_allocator; // enables rebinding constructor
    
    using value_type = T;
    
public:
    
    null_allocator            (                         ) = default;
    null_allocator            ( const null_allocator &  ) = default;
    null_allocator            (       null_allocator && ) = default;
    null_allocator & operator=( const null_allocator &  ) = default;
    null_allocator & operator=(       null_allocator && ) = default;
    
    // Allocator requirements
    
    template <class U>
    constexpr null_allocator( const null_allocator<U> & ) noexcept {}
    
    static constexpr auto   allocate(      std::size_t )          -> T *  { throw std::bad_alloc{}; }
    static constexpr auto deallocate( T *, std::size_t ) noexcept -> void {                         }
    
    template <class U>
    constexpr bool operator==( const null_allocator<U> & ) const noexcept { return true; }
    
};

} // namespace tmc

// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content: 
// 
//    Allocator that delegates (de)allocation to a given memory arena
//

#pragma once

#include <tmc/memory/addressof.hpp>          // tmc::addressof
#include <tmc/memory/small_buffer_arena.hpp> // tmc::small_buffer_arena<>


namespace tmc {

template <class T, class Arena>
struct arena_allocator {

    template <class U, class A> friend struct arena_allocator; // enables rebinding constructor
    
    using value_type = T;
    using arena_type = Arena;
    
    // Allocator propagation
    
    using propagate_on_container_copy_assignment = std::false_type; // same propagation rules
    using propagate_on_container_move_assignment = std::false_type; // as standard PMR
    using propagate_on_container_swap            = std::false_type; // allocators
    using is_always_equal                        = std::false_type; //
    
    static constexpr arena_allocator select_on_container_copy_construction() noexcept { return {}; }
    
private:

    arena_type * arena = nullptr;
    
public:
    
    arena_allocator            (                          ) = delete ;
    arena_allocator            ( const arena_allocator &  ) = default;
    arena_allocator            (       arena_allocator && ) = default;
    arena_allocator & operator=( const arena_allocator &  ) = default;
    arena_allocator & operator=(       arena_allocator && ) = default; 
    
    [[nodiscard]] constexpr arena_allocator( arena_type & arena ) noexcept :
        arena( tmc::addressof( arena ) )
    {}
    
    // Allocator requirements
    
    template <class U>
    [[nodiscard]] constexpr arena_allocator( const arena_allocator<U, Arena> & other ) noexcept :
        arena( other.arena )
    {}
    
    constexpr auto allocate( std::size_t n )
        -> T *
    {
        return reinterpret_cast<T *>( this->arena->template allocate<alignof( T )>( n * sizeof( T ) ) );
    }
    
    constexpr auto deallocate( T * ptr, std::size_t n )
        -> void
    {
        return this->arena->template deallocate<alignof( T )>( reinterpret_cast<arena_type::byte_type *>( ptr ), n * sizeof( T ) );
    }
    
    template <class U, class A>
    constexpr auto operator==( const arena_allocator<U, A> & other ) const noexcept
        -> bool
    {
        return tmc::addressof( this->arena ) == tmc::addressof( other.arena );
    }
    
    // Extended API
    
    [[nodiscard]] const arena_type & get_arena() const noexcept { return *this->arena; }
    
};

template <class T = std::byte, class Arena>
[[nodiscard]] constexpr auto make_arena_allocator( Arena & arena ) noexcept {
    
    return tmc::arena_allocator<T, Arena>{ arena };
    
}

} // namespace tmc

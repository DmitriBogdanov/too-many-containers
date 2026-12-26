// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content: 
// 
//    Stack-allocated memory buffer that switches to upstream allocator when running out of capacity
//

#pragma once

#include <array>      // std::array<>
#include <cstddef>    // std::max_align_t
#include <functional> // std::less_equal<>

#include <tmc/macro/no_unique_address.hpp> // TMC_NO_UNIQUE_ADDRESS
#include <tmc/memory/allocator.hpp>        // tmc::allocator<>
#include <tmc/memory/upwards_aligned.hpp>  // tmc::upwards_aligned<>


namespace tmc {

constexpr std::size_t default_small_buffer_space = 256;
constexpr std::size_t default_small_buffer_align = alignof( std::max_align_t );

template <
    std::size_t space = tmc::default_small_buffer_space,
    std::size_t align = tmc::default_small_buffer_align,
    class       Alloc = tmc::allocator<std::byte>
>
struct small_buffer_arena {
    
    using size_type = std::size_t;
    using byte_type = std::byte;
    
    using container_type = std::array<byte_type, space>;
    using allocator_type = typename std::allocator_traits<Alloc>::template rebind_alloc<byte_type>;
    
private:
    
    size_type allocated = {};
    
    alignas( align )      container_type container = {};
    TMC_NO_UNIQUE_ADDRESS allocator_type allocator = {};
    
public:

    small_buffer_arena            (                             ) = default;
    small_buffer_arena            ( const small_buffer_arena &  ) = default;
    small_buffer_arena            (       small_buffer_arena && ) = default;
    small_buffer_arena & operator=( const small_buffer_arena &  ) = default;
    small_buffer_arena & operator=(       small_buffer_arena && ) = default;

    [[nodiscard]] explicit constexpr small_buffer_arena( const allocator_type & alloc ) : allocator( alloc ) {}

    [[nodiscard]] constexpr const byte_type * data() const noexcept { return this->container.data();                   }
    [[nodiscard]] constexpr       byte_type * data()       noexcept { return this->container.data();                   }
    [[nodiscard]] constexpr const byte_type * tail() const noexcept { return this->container.data() + this->allocated; }
    [[nodiscard]] constexpr       byte_type * tail()       noexcept { return this->container.data() + this->allocated; }
    [[nodiscard]] constexpr       size_type   size() const noexcept { return this->allocated;                          }
    
    [[nodiscard]] static constexpr size_type  capacity() noexcept { return space; }
    [[nodiscard]] static constexpr size_type alignment() noexcept { return align; }
    
    [[nodiscard]] constexpr allocator_type get_allocator() const noexcept { return this->allocator; }
    
    [[nodiscard]] constexpr bool contains( const byte_type * ptr ) const noexcept {
    
        constexpr auto strict_pointer_ordering = std::less_equal<>{};
        
        // Note: Naively comparing pointers outside of a single array is unspecified behavior.
        //       Use `std::less<>` which is guaranteed to provide strict total ordering over pointers.
        
        const byte_type * const beg = this->data();
        const byte_type * const end = this->tail();
        
        return strict_pointer_ordering( beg, ptr ) and strict_pointer_ordering( ptr, end );

    }
    
public:

    template <std::size_t allocation_align = align>
        requires (allocation_align <= align)
    constexpr auto allocate( size_type bytes )
        -> byte_type *
    {
        bytes = tmc::upwards_aligned<align>( bytes );
        
        // Enough space is available => allocate on stack
        
        if (this->allocated + bytes <= this->capacity()) {
            
            byte_type * ptr = this->tail();
            
            this->allocated += bytes;
            
            return ptr;
            
        }
        
        // Otherwise => forward to upstream allocator
        
        return this->allocator.allocate( bytes );
    }
    
    template <std::size_t allocation_align = align>
        requires (allocation_align <= align)
    constexpr auto deallocate( byte_type * ptr, size_type bytes )
        -> void
    {
        // Deallocating from this arena => try to free space in stack order
        
        if (this->contains( ptr )) {
            
            bytes = tmc::upwards_aligned<align>( bytes );
            
            if (ptr + bytes == this->tail()) this->allocated -= bytes;
            
            return;
            
        }
        
        // Otherwise => forward to upstream allocator
        
        return this->allocator.deallocate( ptr, bytes );
    }
    
    constexpr bool operator==( const small_buffer_arena & other ) const = default;
    
};

template <
    std::size_t space = tmc::default_small_buffer_space,
    std::size_t align = tmc::default_small_buffer_align,
    class       Alloc = tmc::allocator<std::byte>
>
[[nodiscard]] constexpr auto make_small_buffer_arena( const Alloc & alloc = {} ) noexcept {
    
    return tmc::small_buffer_arena<space, align, Alloc>{ alloc };
    
}

template <class T, std::size_t N, class Alloc = tmc::allocator<std::byte>>
[[nodiscard]] constexpr auto make_small_buffer_arena_for( const Alloc & alloc = {} ) noexcept {
    
    return tmc::small_buffer_arena<sizeof( T ) * N, alignof( T ), Alloc>{ alloc };
    
}

} // namespace tmc

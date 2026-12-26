// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

#include <common/unit_test.hpp>

#include <tmc/memory/null_allocator.hpp>     // tmc::null_allocator<>
#include <tmc/memory/small_buffer_arena.hpp> // tmc::small_buffer_arena<>
#include <tmc/utility/ignore.hpp>            // tmc::ignore


TEST_CASE( "tmc::small_buffer_arena<> / Constraints" )
{
    using arena_type = tmc::small_buffer_arena<>;

    static_assert( arena_type:: capacity() == tmc::default_small_buffer_space );
    static_assert( arena_type::alignment() == tmc::default_small_buffer_align );
    
    static_assert( std::semiregular<arena_type> );
}

TEST_CASE( "tmc::small_buffer_arena<> / LIFO deallocation" )
{
    tmc::small_buffer_arena<> arena;
    
    CHECK( arena.size() == 0            );
    CHECK( arena.tail() == arena.data() );
    
    // Allocate with alignment
    
    constexpr std::size_t chunk = 12;
    
    auto * ptr = arena.allocate( chunk );
    
    CHECK( arena.contains( ptr ) );
    
    CHECK( arena.size() >= chunk        );
    CHECK( arena.tail() >= arena.data() );
    
    // LIFO deallocation should be able to free space
    
    arena.deallocate( ptr, chunk );
    
    CHECK( arena.size() == 0            );
    CHECK( arena.tail() == arena.data() );
}

TEST_CASE( "tmc::small_buffer_arena<> / Upstream allocation" )
{
    auto arena = tmc::make_small_buffer_arena<64>( tmc::null_allocator<>{} );
    
    // First allocation is safe
    
    tmc::ignore( arena.allocate( 32 ) );
    
    // Second one should overflow into upstream and throw
    
    CHECK_THROWS( tmc::ignore( arena.allocate( 48 ) ) );
}

TEST_CASE( "tmc::small_buffer_arena<> / Upstream deallocation" )
{
    tmc::small_buffer_arena<> arena;
    
    CHECK( arena.size() == 0            );
    CHECK( arena.tail() == arena.data() );
    
    // Allocate outside buffer capacity
    
    constexpr std::size_t chunk = 8192;
    
    auto * ptr = arena.allocate( chunk );
    
    CHECK( arena.size() == 0            );
    CHECK( arena.tail() == arena.data() );
    
    // Deallocating such blocks should be safe
    
    arena.deallocate( ptr, chunk );
}

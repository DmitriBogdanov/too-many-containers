// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

#include <common/benchmark.hpp>
#include <common/unit_test.hpp>

#include <cstdint> // std::uint64_t
#include <vector>  // std::vector<>

#include <tmc/memory/arena_allocator.hpp>          // tmc::arena_allocator<>
#include <tmc/memory/null_allocator.hpp>           // tmc::null_allocator<>
#include <tmc/memory/polymorphic_allocator.hpp>    // tmc::polymorphic_allocator<>
#include <tmc/requirement/satisfies_allocator.hpp> // tmc::satisfies_allocator<>


TEST_CASE( "tmc::arena_allocator<> / Constraints" )
{
    using arena_type = tmc::small_buffer_arena<>;
    using alloc_type = tmc::arena_allocator<std::uint64_t, arena_type>;
    
    static_assert( tmc::satisfies_allocator<alloc_type> );
}

TEST_CASE( "tmc::arena_allocator<> / LIFO reclamation" )
{
    auto arena = tmc::make_small_buffer_arena<64>( tmc::null_allocator<>{} );
    
    const auto allocating_function = [&] {
        
        std::vector temporary{ { 0, 1, 2, 3 }, tmc::make_arena_allocator<int>( arena ) };
        
        CHECK( temporary.at( 0 ) == 0 );
        CHECK( temporary.at( 1 ) == 1 );
        CHECK( temporary.at( 2 ) == 2 );
        CHECK( temporary.at( 3 ) == 3 );
        
        CHECK( arena.size() > 0 );
        
    };
    
    for (std::size_t i = 0; i < 256; ++i) {
        
        CHECK( arena.size() == 0 );
        
        allocating_function(); // temporary memory is a single allocation so it gets fully reclaimed by LIFO
        
        CHECK( arena.size() == 0 );
        
    }
}

TEST_CASE( "tmc::arena_allocator<> / PMR upstream" )
{
    using value_type = std::int64_t;
    
    // Create vector with stack buffer for exactly 4 elements,
    // above this we go to upstream which throws
    
    auto dummy = tmc::pmr::allocator{ std::pmr::null_memory_resource() };
    
    auto arena = tmc::make_small_buffer_arena_for<value_type, 4>( dummy );
    
    auto alloc = tmc::make_arena_allocator<value_type>( arena );
    
    std::vector<value_type, decltype( alloc )> storage{ alloc };
    
    storage.reserve( 4 );
    
    // After 4 insertions we should got to upstream and fail
    
    const auto try_emplace = [&] { storage.emplace_back( 0 ); };
    
    CHECK_NOTHROW( try_emplace() ); CHECK( storage.size() == 1 );
    CHECK_NOTHROW( try_emplace() ); CHECK( storage.size() == 2 );
    CHECK_NOTHROW( try_emplace() ); CHECK( storage.size() == 3 );
    CHECK_NOTHROW( try_emplace() ); CHECK( storage.size() == 4 );
    
    CHECK_THROWS( try_emplace() );
}
// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

#include <common/framework.hpp>

#include <tmc/memory/static_buffer.hpp> // tmc::static_buffer<>
#include <tmc/utility/ignore.hpp>       // tmc::ignore


TEST_CASE( "tmc::static_buffer<> / Constraints" )
{
    using buffer_type = tmc::static_buffer<>;

    static_assert( buffer_type:: capacity() == tmc::static_buffer_default_space );
    static_assert( buffer_type::alignment() == tmc::static_buffer_default_align );
    
    static_assert( std::semiregular<buffer_type> );
}

TEST_CASE( "tmc::static_buffer<> / LIFO deallocation" )
{
    tmc::static_buffer<> buffer;
    
    CHECK( buffer.size() == 0             );
    CHECK( buffer.tail() == buffer.data() );
    
    // Allocate with alignment
    
    constexpr std::size_t chunk = 12;
    
    auto * ptr = buffer.allocate( chunk );
    
    CHECK( buffer.contains( ptr ) );
    
    CHECK( buffer.size() >= chunk         );
    CHECK( buffer.tail() >= buffer.data() );
    
    // LIFO deallocation should be able to free space
    
    buffer.deallocate( ptr, chunk );
    
    CHECK( buffer.size() == 0             );
    CHECK( buffer.tail() == buffer.data() );
}

TEST_CASE( "tmc::static_buffer<> / Upstream deallocation" )
{
    tmc::static_buffer<> buffer;
    
    CHECK( buffer.size() == 0             );
    CHECK( buffer.tail() == buffer.data() );
    
    // Allocate outside buffer capacity
    
    constexpr std::size_t chunk = 8192;
    
    auto * ptr = buffer.allocate( chunk );
    
    CHECK( buffer.size() == 0             );
    CHECK( buffer.tail() == buffer.data() );
    
    // Deallocation should delegate to the upstream allocator
    
    buffer.deallocate( ptr, chunk );
}

TEST_CASE( "tmc::static_buffer<> / PMR allocation" )
{
    const auto resource = std::pmr::null_memory_resource();
    
    tmc::pmr::static_buffer<64> buffer{ resource };
    
    // First allocation is safe
    
    tmc::ignore( buffer.allocate( 32 ) );
    
    // Second one should overflow into upstream memory resource and throw
    
    CHECK_THROWS( tmc::ignore( buffer.allocate( 48 ) ) );
}

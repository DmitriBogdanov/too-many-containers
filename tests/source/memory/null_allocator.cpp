// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

#include <common/framework.hpp>

#include <tmc/memory/null_allocator.hpp>           // tmc::null_allocator<>
#include <tmc/requirement/satisfies_allocator.hpp> // tmc::satisfies_allocator<>


TEST_CASE( "tmc::null_allocator<> / Constraints" )
{
    static_assert( tmc::satisfies_allocator<tmc::null_allocator<>> );
    
    static_assert( std::regular<tmc::null_allocator<>> );
}

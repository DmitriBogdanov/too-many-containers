// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

#include <common/framework.hpp>

#include <concepts> // std::same_as<>

#include <tmc/utility/declval.hpp> // tmc::declval
#include <tmc/utility/move.hpp>    // tmc::move


TEST_CASE( "tmc::move" )
{
    int   val = 100;
    int & ref = val;
    
    static_assert( std::same_as<decltype( tmc::move( val ) ), int &&> );
    static_assert( std::same_as<decltype( tmc::move( ref ) ), int &&> );
}

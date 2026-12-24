// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

#include <common/framework.hpp>

#include <concepts> // std::same_as<>

#include <tmc/utility/declval.hpp> // tmc::declval<>
#include <tmc/utility/forward.hpp> // tmc::forward<>


TEST_CASE( "tmc::forward" )
{
    using lref_correct_type =       int & ;
    using cref_correct_type = const int & ;
    using tref_correct_type =       int &&;
    
    using lref_checked_type = decltype( tmc::forward<lref_correct_type>( tmc::declval<lref_correct_type>() ) );
    using cref_checked_type = decltype( tmc::forward<cref_correct_type>( tmc::declval<cref_correct_type>() ) );
    using tref_checked_type = decltype( tmc::forward<tref_correct_type>( tmc::declval<tref_correct_type>() ) );
    
    static_assert( std::same_as<lref_checked_type, lref_correct_type> );
    static_assert( std::same_as<cref_checked_type, cref_correct_type> );
    static_assert( std::same_as<tref_checked_type, tref_correct_type> );
}

// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

#include <common/framework.hpp>

#include <concepts>   // std::same_as<>
#include <functional> // std::function<>
#include <optional>   // std::optional<>

#include <tmc/optional/try_invoke.hpp> // tmc::try_invoke


TEST_CASE( "tmc::try_invoke / Empty non-void function" )
{
    std::function<float( int, double )> function;
    
    const auto invoked = tmc::try_invoke( function, 0, 2.0 );
    
    CHECK( invoked.value_or( 0.f ) == 0.f );
    
    using checked_result_type = tmc::try_invoke_result_t<decltype( function ), int, double>;
    using correct_result_type = std::optional<float>;
    
    static_assert( std::same_as<checked_result_type, correct_result_type> );
}

TEST_CASE( "tmc::try_invoke / Non-empty non-void function" )
{
    std::function<float( int, double )> function = []( int, double ) { return 3.f; };
    
    const auto invoked = tmc::try_invoke( function, 0, 2.0 );
    
    CHECK( invoked.value_or( 0.f ) == 3.f );
    
    using checked_result_type = tmc::try_invoke_result_t<decltype( function ), int, double>;
    using correct_result_type = std::optional<float>;
    
    static_assert( std::same_as<checked_result_type, correct_result_type> );
}

TEST_CASE( "tmc::try_invoke / Empty void function" )
{
    std::function<void( int, double )> function;
    
    const bool invoked = tmc::try_invoke( function, 0, 2.0 );
    
    CHECK(not invoked);
    
    using checked_result_type = tmc::try_invoke_result_t<decltype( function ), int, double>;
    using correct_result_type = bool;
    
    static_assert( std::same_as<checked_result_type, correct_result_type> );
}

TEST_CASE( "tmc::try_invoke / Non-empty void function" )
{
    std::function<void( int, double )> function = []( int, double ) {};
    
    const bool invoked = tmc::try_invoke( function, 0, 2.0 );
    
    CHECK( invoked );
    
    using checked_result_type = tmc::try_invoke_result_t<decltype( function ), int, double>;
    using correct_result_type = bool;
    
    static_assert( std::same_as<checked_result_type, correct_result_type> );
}

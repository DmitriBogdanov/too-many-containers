// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

#include <common/framework.hpp>

#include <algorithm> // std::ranges::max
#include <optional>  // std::optional<>
#include <vector>    // std::vector<>

#include <tmc/optional/try_execute.hpp> // tmc::try_execute
#include <tmc/utility/ignore.hpp>       // tmc::ignore


TEST_CASE( "tmc::try_execute / Empty range" )
{
    using range_type = std::vector<int>;
    
    const auto max = tmc::try_execute( std::ranges::max, range_type{} ).value_or( 0 );
    
    CHECK( max == 0 );
    
    using checked_result_type = tmc::try_execute_result_t<decltype( std::ranges::max ), range_type>;
    using correct_result_type = std::optional<int>;
    
    static_assert( std::same_as<checked_result_type, correct_result_type> );
}

TEST_CASE( "tmc::try_execute / Non-empty range" )
{
    using range_type = std::vector<int>;
    
    const auto max = tmc::try_execute( std::ranges::max, range_type{ 2, 7, 3 } ).value_or( 0 );
    
    CHECK( max == 7 );
    
    using checked_result_type = tmc::try_execute_result_t<decltype( std::ranges::max ), range_type>;
    using correct_result_type = std::optional<int>;
    
    static_assert( std::same_as<checked_result_type, correct_result_type> );
}

TEST_CASE( "tmc::try_execute / Void return" )
{
    using range_type = std::vector<int>;
    
    using checked_result_type = tmc::try_execute_result_t<decltype( tmc::ignore ), range_type>;
    using correct_result_type = std::true_type;
    
    static_assert( std::same_as<checked_result_type, correct_result_type> );
}

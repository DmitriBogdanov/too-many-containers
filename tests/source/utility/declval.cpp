// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

#include <common/framework.hpp>

#include <concepts> // std::same_as<>

#include <tmc/utility/declval.hpp> // tmc::declval<>


TEST_CASE( "tmc::declval<>" )
{
    static_assert( std::same_as<decltype( tmc::declval<bool>() ), bool &&> );
    static_assert( std::same_as<decltype( tmc::declval<void>() ), void   > );
}

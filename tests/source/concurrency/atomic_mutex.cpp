// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

#include <common/framework.hpp>

#include <mutex>        // std::mutex
#include <shared_mutex> // std::shared_mutex

#include <tmc/concurrency/atomic_mutex.hpp>    // tmc::atomic_mutex
#include <tmc/requirement/satisfies_mutex.hpp> // tmc::satisfies_mutex<>


TEST_CASE( "tmc::atomic_mutex / Constraints" )
{
    static_assert( tmc::satisfies_mutex<std::       mutex> );
    static_assert( tmc::satisfies_mutex<std::shared_mutex> );
    static_assert( tmc::satisfies_mutex<tmc::atomic_mutex> );
}

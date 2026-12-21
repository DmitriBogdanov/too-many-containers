// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content: 
// 
//    Niebloid for universal function invocation
//

// Note:
//
//    It is an unfortunate quirk of the standard that we have to pull an
//    entire heavy <functional> for a single commonly used library function.
//    Investigate ways of implementing an independent version of `std::invoke()`.
//

#pragma once

#include <functional> // std::invoke()

#include <tmc/utility/forward.hpp> // tmc::forward<>


namespace tmc {

struct invoke_fn {

    template <class Func, class... Args>
    [[nodiscard]] static constexpr auto operator()( Func && func, Args && ... args )
        -> decltype(auto)
    {
        return std::invoke( tmc::forward<Func>( func ), tmc::forward<Args>( args )... );
    }
    
};

inline constexpr auto invoke = invoke_fn{};

} // namespace tmc

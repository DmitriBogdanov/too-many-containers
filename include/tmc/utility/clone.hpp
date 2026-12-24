// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
// 
//    Niebloid that invokes explicit copy constructor
//

#pragma once

#include <type_traits> // std::remove_cvref_t<>

#include <tmc/concept/is_explicitly_copyable.hpp> // tmc::is_explicitly_copyable<>


namespace tmc {
    
struct clone_fn {
    
    template <class T>
        requires tmc::is_explicitly_copyable<T>
    [[nodiscard]] static constexpr auto operator()( T && value )
        -> auto
    {
        using value_type = std::remove_cvref_t<T>;
        
        return value_type( static_cast<T &&>( value ) );
    }
    
};

inline constexpr auto clone = clone_fn{};

} // namespace tmc

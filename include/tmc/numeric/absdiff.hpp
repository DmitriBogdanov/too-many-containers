// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Overflow-safe absolute difference of 2 values
//

#pragma once

#include <tmc/concept/is_arithmetic.hpp> // tmc::is_arithmetic<>


namespace tmc {

struct absdiff_fn {
    
    template <tmc::is_arithmetic T1, tmc::is_arithmetic T2>
    [[nodiscard]] static constexpr auto operator()( T1 lhs, T2 rhs ) noexcept
        -> auto
    {
        const auto common_lhs = static_cast<std::common_type_t<T1, T2>>( lhs );
        const auto common_rhs = static_cast<std::common_type_t<T1, T2>>( rhs );
        
        return (common_lhs >= common_rhs) ? (common_lhs - common_rhs) : (common_rhs - common_lhs);
    }
    
};
    
inline constexpr auto absdiff = absdiff_fn{};

} // namespace tmc

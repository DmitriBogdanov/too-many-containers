// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content: 
// 
//    Niebloid that explicitly discards its arguments and assignment
//

#pragma once


namespace tmc {

struct ignore_fn {

    static constexpr void operator()( [[maybe_unused]] auto && ... ) noexcept {}

    constexpr const ignore_fn & operator=( [[maybe_unused]] auto && ) const noexcept { return *this; }
    
};

inline constexpr auto ignore = ignore_fn{};

} // namespace tmc

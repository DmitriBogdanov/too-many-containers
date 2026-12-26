// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content: 
// 
//    Default PMR allocator used by the library
//

#pragma once

#include <cstddef>         // std::byte
#include <memory_resource> // std::pmr::polymorphic_allocator<>


namespace tmc {

template <class T = std::byte>
using polymorphic_allocator = std::pmr::polymorphic_allocator<T>; // strict alias

} // namespace tmc


namespace tmc::pmr {

template <class T = std::byte>
using allocator = tmc::polymorphic_allocator<T>; // everyday-use alias

} // namespace tmc::pmr

// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content: 
// 
//    Default allocators used by the library
//

#pragma once

#include <memory>          // std::allocator<>
#include <memory_resource> // std::pmr::polymorphic_allocator<>


namespace tmc {

template <class T>
using allocator = std::allocator<T>;
    
} // namespace tmc


namespace tmc::pmr {

template <class T>
using allocator = std::pmr::polymorphic_allocator<T>;
    
} // namespace tmc::pmr

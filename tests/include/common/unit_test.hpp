// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
// 
//    Common include of all unit tests
// 

#pragma once

#define DOCTEST_CONFIG_VOID_CAST_EXPRESSIONS
// makes `CHECK_THROWS()` not warn for discarding [[nodiscard]]

#define DOCTEST_CONFIG_SUPER_FAST_ASSERTS
// makes assert macros faster to compile in exchange for slightly uglifying debugger stack trace

#include <doctest.h> // TEST_CASE(), CHECK(), ...


namespace ut {
    
using doctest::skip;
using doctest::description;
using doctest::timeout;
using doctest::may_fail;
using doctest::should_fail;
using doctest::timeout;
    
} // namespace ut

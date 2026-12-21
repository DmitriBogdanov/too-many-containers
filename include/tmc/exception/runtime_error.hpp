// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
//
//    Default exception type for runtime errors.
//

#pragma once

#include <tmc/exception/formattable_exception.hpp>


namespace tmc {

struct runtime_error : tmc::formattable_exception<> {
    
    using formattable_exception::formattable_exception;
    
};

} // namespace tmc

// SPDX-FileCopyrightText: Copyright (c) 2026 - present, Dmitri Bogdanov
// SPDX-FileCopyrightText: https://github.com/DmitriBogdanov/too-many-containers
//
// SPDX-License-Identifier: MIT

// Content:
// 
//    Common include of all benchmarks
// 

#pragma once

#include <random> // std::default_random_engine, std::uniform_int_distribution<>

#include <nanobench.h> // ankerl::nanobench::Bench


namespace ut {

inline auto benchmark() {
    
    return ankerl::nanobench::Bench{};
    
}

inline void do_not_optimize( auto && arg ) {
    
    ankerl::nanobench::doNotOptimizeAway( std::forward<decltype( arg )>( arg ) );
    
}

inline std::size_t thrash_memory( std::size_t rate = 256, std::size_t seed = 0 ) {
    
    const std::size_t block_count = rate;
    
    const std::size_t min_block = rate / 4;
    const std::size_t max_block = rate * 4;
    
    const std::size_t min_value = rate / 8;
    const std::size_t max_value = rate * 8;
    
    std::default_random_engine prng{ seed };
    
    std::uniform_int_distribution block_dist{ min_block, max_block };
    std::uniform_int_distribution value_dist{ min_value, max_value };
    
    // Allocate and copy a whole bunch of randomly sized blocks of memory
    
    std::vector<std::vector<std::size_t>> blocks;
    
    for (std::size_t i = 0; i < block_count; ++i) {
        
        const std::size_t block_size = block_dist( prng );
        
        std::vector<std::size_t> block;
        
        for (std::size_t j = 0; j < block_size; ++j) {
            
            block.push_back( value_dist( prng ) );
            
        }
        
        blocks.push_back( block );
        
    }
    
    // Collect checksum
    
    std::size_t checksum = 0;
    
    for (const auto & block : blocks) for (const auto & value : block) checksum += value;
    
    return checksum;
    
}

} // namespace ut
# Create unit test target

add_executable( ${DEV_UNIT_TEST_TARGET}

    "${DEV_UNIT_TEST_SOURCES}/main.cpp"
    
    "${DEV_UNIT_TEST_SOURCES}/action/sort.cpp"
    "${DEV_UNIT_TEST_SOURCES}/action/filter_unique.cpp"
    
    "${DEV_UNIT_TEST_SOURCES}/concept/has_is_transparent.cpp"
    
    "${DEV_UNIT_TEST_SOURCES}/concurrency/spin_mutex.cpp"
    "${DEV_UNIT_TEST_SOURCES}/concurrency/atomic_mutex.cpp"
    "${DEV_UNIT_TEST_SOURCES}/concurrency/locked_ref.cpp"
    
    "${DEV_UNIT_TEST_SOURCES}/functional/less_by.cpp"
    "${DEV_UNIT_TEST_SOURCES}/functional/less_than.cpp"
    "${DEV_UNIT_TEST_SOURCES}/functional/singular_closure.cpp"
    "${DEV_UNIT_TEST_SOURCES}/functional/variadic_closure.cpp"
    
    "${DEV_UNIT_TEST_SOURCES}/iterator/back_emplace_iterator.cpp"
    
    "${DEV_UNIT_TEST_SOURCES}/memory/null_allocator.cpp"
    "${DEV_UNIT_TEST_SOURCES}/memory/arena_allocator.cpp"
    "${DEV_UNIT_TEST_SOURCES}/memory/small_buffer_arena.cpp"
    
    "${DEV_UNIT_TEST_SOURCES}/numeric/approx.cpp"
    "${DEV_UNIT_TEST_SOURCES}/numeric/isfinite.cpp"
    
    "${DEV_UNIT_TEST_SOURCES}/optional/try_execute.cpp"
    "${DEV_UNIT_TEST_SOURCES}/optional/try_invoke.cpp"
    "${DEV_UNIT_TEST_SOURCES}/optional/try_pop.cpp"
    
    "${DEV_UNIT_TEST_SOURCES}/projection/bind.cpp"
    "${DEV_UNIT_TEST_SOURCES}/projection/element.cpp"
    "${DEV_UNIT_TEST_SOURCES}/projection/through.cpp"
    
    "${DEV_UNIT_TEST_SOURCES}/view/atomic.cpp"
    "${DEV_UNIT_TEST_SOURCES}/view/cast.cpp"
    "${DEV_UNIT_TEST_SOURCES}/view/construct.cpp"
    "${DEV_UNIT_TEST_SOURCES}/view/indices.cpp"
    "${DEV_UNIT_TEST_SOURCES}/view/through.cpp"
    
    "${DEV_UNIT_TEST_SOURCES}/utility/clone.cpp"
    "${DEV_UNIT_TEST_SOURCES}/utility/declval.cpp"
    "${DEV_UNIT_TEST_SOURCES}/utility/forward.cpp"
    "${DEV_UNIT_TEST_SOURCES}/utility/ignore.cpp"
    "${DEV_UNIT_TEST_SOURCES}/utility/move.cpp"
    
)

target_include_directories( ${DEV_UNIT_TEST_TARGET} PRIVATE ${DEV_UNIT_TEST_HEADERS}     )
target_compile_features   ( ${DEV_UNIT_TEST_TARGET} PRIVATE ${DEV_UNIT_TEST_OPTIONS}     )
target_compile_options    ( ${DEV_UNIT_TEST_TARGET} PRIVATE ${UNIT_TEST_COMPILE_OPTIONS} )
target_link_options       ( ${DEV_UNIT_TEST_TARGET} PRIVATE ${UNIT_TEST_LINKAGE_OPTIONS} )

# Fetch unit test dependencies

CPMAddPackage(
    URI  "gh:doctest/doctest#v2.5.3"
    NAME "doctest"
)

CPMAddPackage(
    URI  "gh:martinus/nanobench#v4.7.0"
    NAME "nanobench"
)

target_link_libraries( ${DEV_UNIT_TEST_TARGET} PRIVATE ${DEV_INTERFACE_TARGET} doctest nanobench )

# Register tests

include( "${doctest_SOURCE_DIR}/scripts/cmake/doctest.cmake" )

doctest_discover_tests( ${DEV_UNIT_TEST_TARGET} )

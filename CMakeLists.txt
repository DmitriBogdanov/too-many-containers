cmake_minimum_required( VERSION 3.21.0...3.22.1 )

# Setup project

set( DEV_PROJECT "tmc"    )
set( DEV_VERSION "0.21.0" )

set( DEV_DESCRIPTION "Comprehensive container library for C++23"             )
set( DEV_REPOSITORY  "https://github.com/DmitriBogdanov/too-many-containers" )

project( ${DEV_PROJECT}
    VERSION      ${DEV_VERSION}
    DESCRIPTION  ${DEV_DESCRIPTION}
    HOMEPAGE_URL ${DEV_REPOSITORY}
)

set( DEV_INTERFACE_TARGET "tmc_interface" )
set( DEV_UNIT_TEST_TARGET "tmc_unit_test" )

set( DEV_INTERFACE_ALIAS "tmc::tmc" )

set( DEV_INTERFACE_HEADERS "${PROJECT_SOURCE_DIR}/include/"       )
set( DEV_INTERFACE_SOURCES "${PROJECT_SOURCE_DIR}/source/"        )
set( DEV_INTERFACE_OPTIONS "cxx_std_23"                           )

set( DEV_UNIT_TEST_HEADERS "${PROJECT_SOURCE_DIR}/tests/include/" )
set( DEV_UNIT_TEST_SOURCES "${PROJECT_SOURCE_DIR}/tests/source/"  )
set( DEV_UNIT_TEST_OPTIONS "cxx_std_23"                           )

# Create interface target

add_library( ${DEV_INTERFACE_TARGET} INTERFACE )

target_include_directories( ${DEV_INTERFACE_TARGET} INTERFACE ${DEV_INTERFACE_HEADERS} )
target_compile_features   ( ${DEV_INTERFACE_TARGET} INTERFACE ${DEV_INTERFACE_OPTIONS} )

# Create interface alias

add_library( ${DEV_INTERFACE_ALIAS} ALIAS ${DEV_INTERFACE_TARGET} )

# Project is top-level => build developer targets

if( "${CMAKE_SOURCE_DIR}" STREQUAL "${PROJECT_SOURCE_DIR}" )

    include( "${PROJECT_SOURCE_DIR}/cmake/CPM.cmake" )
    
    include( CTest )
    
    enable_testing()
    
    add_subdirectory( "tests" )
    
endif()

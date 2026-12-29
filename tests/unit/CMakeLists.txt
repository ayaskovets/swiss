cmake_minimum_required(VERSION 3.25.0)
project(swiss-unit-tests LANGUAGES CXX)

# ------------------------------------------------------------------------------
# dependencies
# ------------------------------------------------------------------------------

find_package(GTest REQUIRED)

if(PROJECT_IS_TOP_LEVEL)
  find_package(swiss REQUIRED)
endif()

include(CTest)
include(GoogleTest)

# ------------------------------------------------------------------------------
# general settings and options
# ------------------------------------------------------------------------------

add_executable(swiss-unit-tests)

# ------------------------------------------------------------------------------
# sources
# ------------------------------------------------------------------------------

set(SOURCES
    aligned_test.cpp
    concepts_test.cpp
    ebo_test.cpp
    frozen_flat_set_test.cpp
    functional_test.cpp
    leak_detector_allocator_test.cpp
    manual_lifetime_test.cpp
    memory_test.cpp
    mocked_clock_test.cpp
    overloaded_test.cpp
    predicates_test.cpp
    refined_test.cpp
    scope_exit_test.cpp
    scope_fail_test.cpp
    sealable_stack_test.cpp
    static_pimpl_test.cpp
    strong_typedef_test.cpp
    trivial_pair_test.cpp
    unchecked_any_test.cpp
    variadic_traits_test.cpp)

# ------------------------------------------------------------------------------
# target
# ------------------------------------------------------------------------------

target_sources(swiss-unit-tests PRIVATE ${SOURCES})

target_link_libraries(swiss-unit-tests PRIVATE swiss::swiss GTest::gtest_main)

gtest_discover_tests(swiss-unit-tests)

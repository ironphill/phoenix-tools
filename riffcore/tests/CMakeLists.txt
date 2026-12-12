cmake_minimum_required(VERSION 3.10)
project(riffcore_unit_tests)

enable_testing()

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(-Wno-error=maybe-uninitialized)
endif()

set(Sources
test/riffcore_tests.cpp
test/frame_db_tests.cpp
test/pipeline_integer_tests.cpp
test/pipeline_string_tests.cpp
)

find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(riffcore_tests ${Sources})

target_link_libraries(riffcore_tests GTest::GTest GTest::Main riffcore)

gtest_discover_tests(riffcore_tests)
cmake_minimum_required(VERSION 3.10)
project(riff_unit_tests)

enable_testing()

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(-Wno-error=maybe-uninitialized)
endif()

set(Sources
test/test_riff.cpp
test/frame_db_tests.cpp
test/pipeline_integer_tests.cpp
test/pipeline_string_tests.cpp
)

find_package(GTest REQUIRED)

add_executable(test_riff ${Sources})

target_link_libraries(test_riff GTest::GTest GTest::Main riff_core)

add_test(NAME test_riff COMMAND test_riff)
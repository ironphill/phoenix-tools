cmake_minimum_required(VERSION 3.14)
project(scope_trace_testests)

set(This scopetrace_tests)

find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(${This} scopetrace_tests.cpp)

target_link_libraries(${This}
    PRIVATE
        scopetracelib::scopetracelib
        GTest::gtest
        GTest::gtest_main
)

target_compile_features(${This} PRIVATE cxx_std_17)

gtest_discover_tests(${This})
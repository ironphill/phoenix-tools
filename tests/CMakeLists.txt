cmake_minimum_required(VERSION 3.10)

project(gtest_hello_world)

set(CMAKE_CXX_STANDARD 14)

set(GTEST_ROOT "C:/Program Files/googletest")

add_executable(gtest_hello_world
    hello_world_test.cpp
)

target_include_directories(gtest_hello_world PRIVATE
    "${GTEST_ROOT}/include"
)

target_link_directories(gtest_hello_world PRIVATE
    "${GTEST_ROOT}/lib"
)

target_link_libraries(gtest_hello_world PRIVATE
    gtest
    gtest_main
)
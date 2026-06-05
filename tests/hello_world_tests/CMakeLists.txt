cmake_minimum_required(VERSION 3.10)

set(This gtest_hello_world)

project(gtest_hello_world)

set(CMAKE_CXX_STANDARD 14)

find_package(GTest REQUIRED)
include(GoogleTest)

#set(GTEST_ROOT "C:/Program Files/googletest")

add_executable(${This}
    hello_world_test.cpp
)

#target_include_directories(gtest_hello_world PRIVATE
#    "${GTEST_ROOT}/include"
#)

#target_link_directories(gtest_hello_world PRIVATE
#    "${GTEST_ROOT}/lib"
#)

#target_link_libraries(gtest_hello_world PRIVATE
#    gtest
#    gtest_main
#)

target_link_libraries(${This}
    PRIVATE
        GTest::gtest
        GTest::gtest_main
)
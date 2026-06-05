cmake_minimum_required(VERSION 3.19.0)

add_executable(example_basic main.cpp)

target_link_libraries(example_basic PRIVATE scopetracelib::scopetracelib)
cmake_minimum_required(VERSION 3.10)
project(phoenix-tools)
set(CMAKE_CXX_STANDARD 17)
enable_testing()

add_subdirectory(scopetrace)
add_subdirectory(riffcore)
add_subdirectory(tests)
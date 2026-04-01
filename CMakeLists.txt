cmake_minimum_required(VERSION 3.10)
project(BitsetProject)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(demo
    src/demo.cpp
    src/bitset.cpp
)

target_include_directories(demo PRIVATE src)
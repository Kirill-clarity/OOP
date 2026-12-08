cmake_minimum_required(VERSION 3.20)
project(auto_parts_warehouse CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(auto_parts
    src/main.cpp
    src/Part.cpp
)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(auto_parts PRIVATE -Wall -Wextra -Wpedantic)
endif()

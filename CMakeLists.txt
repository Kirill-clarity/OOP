cmake_minimum_required(VERSION 3.20)
project(room_schedule CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    doctest
    URL https://github.com/doctest/doctest/archive/refs/tags/v2.4.11.zip
)
FetchContent_MakeAvailable(doctest)

add_executable(room_app
    src/main.cpp
    src/room.cpp
)

add_executable(room_tests
    tests/room_test.cpp
    src/room.cpp
)

target_include_directories(room_tests PRIVATE
    ${doctest_SOURCE_DIR}/doctest
    src
)

target_link_libraries(room_tests PRIVATE doctest)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(room_app PRIVATE
        -Wall -Wextra -Wpedantic
        -fsanitize=address,undefined
    )
    target_link_options(room_app PRIVATE
        -fsanitize=address,undefined
    )
    target_compile_options(room_tests PRIVATE
        -Wall -Wextra -Wpedantic
        -fsanitize=address,undefined
    )
    target_link_options(room_tests PRIVATE
        -fsanitize=address,undefined
    )
endif()

enable_testing()
add_test(NAME room_tests COMMAND room_tests)

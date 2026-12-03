cmake_minimum_required(VERSION 3.16)
project(AlphabeticalIndex LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Бенчмарки имеют смысл только с оптимизациями
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

include_directories(${CMAKE_SOURCE_DIR}/include)

find_package(GTest REQUIRED)

add_executable(lab2
    src/main.cpp
)

add_executable(lab2_tests
    src/tests.cpp
)

target_link_libraries(lab2_tests
    PRIVATE
    GTest::gtest
    GTest::gtest_main
)

# Бенчмарк 1: BST против отсортированного массива
add_executable(lab2_bench
    src/bench.cpp
)

# Бенчмарк 2: поиск с индексом против поиска без индекса
add_executable(lab2_bench_index
    src/bench_index.cpp
)

add_executable(lab2_gui
    src/gui_server.cpp
)
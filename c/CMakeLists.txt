cmake_minimum_required(VERSION 3.16)
project(competitive_programming_c C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(problems add_two_numbers.c graph.c search_rotated.c)
target_include_directories(problems PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

enable_testing()
add_executable(test_problems tests/test_problems.c)
target_link_libraries(test_problems PRIVATE problems)
add_test(NAME problems COMMAND test_problems)

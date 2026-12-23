cmake_minimum_required(VERSION 3.16)
project(leetcode_solutions C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()
add_executable(leetcode_tests tests.cpp)
add_test(NAME leetcode COMMAND leetcode_tests)

file(GLOB C_SOLUTIONS CONFIGURE_DEPENDS "[0-9]*.c")
add_executable(leetcode_tests_c tests.c ${C_SOLUTIONS})
add_test(NAME leetcode_c COMMAND leetcode_tests_c)

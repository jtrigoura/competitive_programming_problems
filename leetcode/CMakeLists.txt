cmake_minimum_required(VERSION 3.16)
project(leetcode_solutions CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()
add_executable(leetcode_tests tests.cpp)
add_test(NAME leetcode COMMAND leetcode_tests)

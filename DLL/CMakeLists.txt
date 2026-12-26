cmake_minimum_required(VERSION 3.14)
project(DoublyLinkedList LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(demo examples/main.cpp)
target_include_directories(demo PRIVATE include)
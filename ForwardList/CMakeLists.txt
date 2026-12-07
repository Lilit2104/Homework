cmake_minimum_required(VERSION 3.14)
project(ForwardList LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(ForwardList INTERFACE)
target_include_directories(ForwardList INTERFACE include)

add_executable(demo examples/main.cpp)
target_link_libraries(demo PRIVATE ForwardList)

enable_testing()
add_executable(tests tests/ForwardListTests.cpp)
target_link_libraries(tests PRIVATE ForwardList)
add_test(NAME ForwardListTests COMMAND tests)

if (NOT MSVC)
  foreach(t demo tests)
    target_compile_options(${t} PRIVATE -Wall -Wextra -Wpedantic)
  endforeach()
endif()
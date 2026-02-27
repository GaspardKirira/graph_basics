cmake_minimum_required(VERSION 3.20)
project(graph_basics LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(graph_basics INTERFACE)
add_library(graph_basics::graph_basics ALIAS graph_basics)

target_include_directories(graph_basics INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

if (MSVC)
  target_compile_options(graph_basics INTERFACE /W4 /permissive-)
else()
  target_compile_options(graph_basics INTERFACE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
enable_testing()

add_executable(graph_basics_basic_test tests/test_basic.cpp)
target_link_libraries(graph_basics_basic_test PRIVATE graph_basics::graph_basics)
add_test(NAME graph_basics.basic COMMAND graph_basics_basic_test)

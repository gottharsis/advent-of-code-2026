cmake_minimum_required(VERSION 3.25)
project(aoc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(doctest
  GIT_REPOSITORY https://github.com/doctest/doctest.git
  GIT_TAG v2.4.12
  GIT_SHALLOW TRUE
  SYSTEM)
FetchContent_MakeAvailable(doctest)

find_package(Boost 1.74 REQUIRED CONFIG)

# System Z3 (sudo apt install libz3-dev)
find_package(Z3 CONFIG QUIET)
if(TARGET z3::libz3)
  set(Z3_TARGET z3::libz3)
else()
  find_library(Z3_LIB z3 REQUIRED)
  find_path(Z3_INCLUDE z3++.h REQUIRED)
  add_library(z3_system INTERFACE)
  target_link_libraries(z3_system INTERFACE ${Z3_LIB})
  target_include_directories(z3_system SYSTEM INTERFACE ${Z3_INCLUDE})
  set(Z3_TARGET z3_system)
endif()

enable_testing()

set(AOC_WARNINGS -Wall -Wextra -Wpedantic)

file(GLOB lib_sources CONFIGURE_DEPENDS src/lib/*.cpp)
add_library(aoc STATIC ${lib_sources})
target_include_directories(aoc PUBLIC src)
target_compile_options(aoc PRIVATE ${AOC_WARNINGS})
target_link_libraries(aoc PUBLIC doctest::doctest Boost::headers ${Z3_TARGET})

file(GLOB days CONFIGURE_DEPENDS src/days/day*.cpp)
foreach(src IN LISTS days)
  get_filename_component(day ${src} NAME_WE)
  add_executable(${day} ${src})
  target_compile_options(${day} PRIVATE ${AOC_WARNINGS})
  target_link_libraries(${day} PRIVATE aoc)
  target_compile_definitions(${day} PRIVATE
    INPUT_PATH="${CMAKE_SOURCE_DIR}/../inputs/${day}.txt"
    TESTS_PATH="${CMAKE_SOURCE_DIR}/../tests/${day}.txt")
  add_test(NAME ${day} COMMAND ${day} --exit)
endforeach()

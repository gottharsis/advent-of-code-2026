cmake_minimum_required(VERSION 3.25)
project(aoc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_compile_options(-Wall -Wextra -Wpedantic)

include(FetchContent)
FetchContent_Declare(doctest
  GIT_REPOSITORY https://github.com/doctest/doctest.git
  GIT_TAG v2.4.12
  GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(doctest)

find_package(Boost 1.74 REQUIRED CONFIG)

enable_testing()

file(GLOB lib_sources CONFIGURE_DEPENDS src/lib/*.cpp)
add_library(aoc STATIC ${lib_sources})
target_include_directories(aoc PUBLIC src)
target_link_libraries(aoc PUBLIC doctest::doctest Boost::headers)

file(GLOB days CONFIGURE_DEPENDS src/days/day*.cpp)
foreach(src IN LISTS days)
  get_filename_component(day ${src} NAME_WE)
  add_executable(${day} ${src})
  target_link_libraries(${day} PRIVATE aoc)
  target_compile_definitions(${day} PRIVATE
    INPUT_PATH="${CMAKE_SOURCE_DIR}/../inputs/${day}.txt"
    TESTS_PATH="${CMAKE_SOURCE_DIR}/../tests/${day}.txt")
  add_test(NAME ${day} COMMAND ${day} --exit)
endforeach()

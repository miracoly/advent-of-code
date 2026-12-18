cmake_minimum_required(VERSION 3.31)
project(aoc2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# Warnings and Debug instrumentation, linked into every target. The toolchain is
# pinned to clang by the flake, so the flags are not guarded by compiler ID.
add_library(project_options INTERFACE)
target_compile_options(
  project_options
  INTERFACE -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wsign-conversion
            -Wmissing-declarations
            -Wundef
            -Wold-style-cast
            -Wcast-align
            -Wdouble-promotion
            -Wformat=2
            -Wimplicit-fallthrough
            -Wmissing-include-dirs
            -Wnon-virtual-dtor
            -Woverloaded-virtual
            -Wextra-semi
            -Wextra-semi-stmt
            -Werror
            $<$<CONFIG:Debug>:-fsanitize=address,undefined>
            # Must be its own -fsanitize argument. Listing
            # signed-integer-overflow in the same comma list as `undefined`
            # silently drops it: the group wins.
            $<$<CONFIG:Debug>:-fsanitize=signed-integer-overflow>
            $<$<CONFIG:Debug>:-fno-sanitize-recover=all>
            $<$<CONFIG:Debug>:-O0>
)
target_link_options(
  project_options INTERFACE $<$<CONFIG:Debug>:-fsanitize=address,undefined>
  $<$<CONFIG:Debug>:-fsanitize=signed-integer-overflow>
)
target_compile_definitions(
  project_options INTERFACE $<$<CONFIG:Debug>:_GLIBCXX_ASSERTIONS>
)

find_package(GTest CONFIG REQUIRED)
include(GoogleTest)
enable_testing()

# Includes are spelled from this directory: "common/input.h",
# "day01/solution.h".
add_library(common STATIC common/input.cpp)
target_include_directories(common PUBLIC ${PROJECT_SOURCE_DIR})
target_link_libraries(common PRIVATE project_options)

add_executable(common_tests common/input_test.cpp common/grid_test.cpp)
target_link_libraries(
  common_tests PRIVATE common GTest::gtest_main project_options
)
gtest_discover_tests(common_tests PROPERTIES LABELS common)

# Each dayNN/ holds main.cpp, solution.{h,cpp} and test.cpp, and yields the
# executable dayNN and the test binary dayNN_tests. `task new DAY=N` creates
# the folder from template/ and appends its add_day() line at the end.
function(add_day day)
  add_library(${day}_solution STATIC ${day}/solution.cpp)
  target_link_libraries(
    ${day}_solution
    PUBLIC common
    PRIVATE project_options
  )

  add_executable(${day} ${day}/main.cpp)
  target_link_libraries(${day} PRIVATE ${day}_solution project_options)

  add_executable(${day}_tests ${day}/test.cpp)
  target_link_libraries(
    ${day}_tests PRIVATE ${day}_solution GTest::gtest_main project_options
  )
  gtest_discover_tests(${day}_tests PROPERTIES LABELS ${day})
endfunction()

add_day(day01)
add_day(day02)
add_day(day03)
add_day(day04)
add_day(day05)
add_day(day06)
add_day(day07)

cmake_minimum_required(VERSION 3.16)
project(MarathonLibrary CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(APPLE AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  # The macOS SDK mach headers assert struct sizes with C11 _Static_assert,
  # which g++ does not accept in C++ mode (clang takes it as an extension).
  add_compile_definitions(_Static_assert=static_assert)
endif()

foreach(dep googletest benchmark)
  if(NOT EXISTS ${CMAKE_SOURCE_DIR}/third_party/${dep}/CMakeLists.txt)
    message(FATAL_ERROR "${dep} is missing. Run: git submodule update --init")
  endif()
endforeach()

set(INSTALL_GTEST OFF)
add_subdirectory(third_party/googletest EXCLUDE_FROM_ALL)

set(BENCHMARK_ENABLE_TESTING OFF)
set(BENCHMARK_ENABLE_GTEST_TESTS OFF)
set(BENCHMARK_ENABLE_INSTALL OFF)
set(BENCHMARK_INSTALL_DOCS OFF)
add_subdirectory(third_party/benchmark EXCLUDE_FROM_ALL)

enable_testing()
add_subdirectory(tests)
add_subdirectory(benchmarks)

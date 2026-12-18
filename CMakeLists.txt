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
if(NOT EXISTS ${CMAKE_SOURCE_DIR}/ac-library/atcoder)
  message(FATAL_ERROR "ac-library is missing. Run: git submodule update --init")
endif()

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
add_subdirectory(verify)

# Every snippet has to compile on its own: one that uses another snippet must
# #include it rather than lean on the include order of main.cpp. Only the
# heuristic categories may assume the prelude of main.cpp; the others include
# the standard headers they use. Checked both as developed and as submitted.
set(heuristic_categories common grid search util)
file(GLOB_RECURSE snippet_headers CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/snippets/*.h)
set(header_check_sources)
foreach(header ${snippet_headers})
  file(RELATIVE_PATH relative ${CMAKE_SOURCE_DIR} ${header})
  string(REGEX MATCH "^snippets/([^/]+)/" unused ${relative})
  set(content "#include \"${relative}\"\n")
  if(CMAKE_MATCH_1 IN_LIST heuristic_categories)
    string(PREPEND content "#include \"snippets/common/prelude.h\"\n")
  endif()
  string(MAKE_C_IDENTIFIER ${relative} stem)
  set(source ${CMAKE_BINARY_DIR}/header_check/${stem}.cpp)
  file(GENERATE OUTPUT ${source} CONTENT "${content}")
  list(APPEND header_check_sources ${source})
endforeach()
set_source_files_properties(${header_check_sources} PROPERTIES GENERATED TRUE)
foreach(final_submit 0 1)
  set(target header_check_final_submit_${final_submit})
  add_library(${target} OBJECT ${header_check_sources})
  target_include_directories(${target} PRIVATE ${CMAKE_SOURCE_DIR})
  target_include_directories(${target} SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/ac-library)
  target_compile_definitions(${target} PRIVATE FINAL_SUBMIT=${final_submit})
  target_compile_options(${target} PRIVATE -Wall -O0)
  if(final_submit)
    target_compile_definitions(${target} PRIVATE NDEBUG)
  else()
    target_compile_options(${target} PRIVATE -UNDEBUG)
  endif()
endforeach()

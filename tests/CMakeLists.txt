include(GoogleTest)

# The build type is Release so that googletest and benchmark are optimised, but
# tests are compiled on top of that with -O0 and without NDEBUG, so every
# assert() in the snippets stays live. A test that runs long is a hung test, not
# a slow one, so the timeout sits far below what any case needs.
function(marathon_add_test source)
  get_filename_component(name ${source} NAME_WE)
  add_executable(${name} ${source})
  target_include_directories(${name} PRIVATE ${CMAKE_SOURCE_DIR})
  target_include_directories(${name} SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/ac-library)
  target_link_libraries(${name} PRIVATE GTest::gtest_main)
  target_compile_options(${name} PRIVATE -Wall -O0 -g -UNDEBUG)
  gtest_discover_tests(${name} PROPERTIES TIMEOUT 2)
endfunction()

# tests/<category>/<name>_test.cpp mirrors snippets/<category>/<name>.h, and
# dropping the file in is all it takes to register it.
file(GLOB_RECURSE test_sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/*_test.cpp)
foreach(source ${test_sources})
  marathon_add_test(${source})
endforeach()

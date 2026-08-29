include(GoogleTest)

# The build type is Release so that googletest and benchmark are optimised, but
# tests are compiled on top of that with -O0 and without NDEBUG, so every
# assert() in the snippets stays live. A test that runs long is a hung test, not
# a slow one, so the timeout sits far below what any case needs.
function(marathon_add_test name)
  add_executable(${name} ${name}.cpp)
  target_include_directories(${name} PRIVATE ${CMAKE_SOURCE_DIR})
  target_link_libraries(${name} PRIVATE GTest::gtest_main)
  target_compile_options(${name} PRIVATE -Wall -O0 -g -UNDEBUG)
  gtest_discover_tests(${name} PROPERTIES TIMEOUT 2)
endfunction()

marathon_add_test(reset_array_test)
marathon_add_test(hashmap_test)
marathon_add_test(profiler_test)
marathon_add_test(profiler_final_test)
marathon_add_test(unionfind_test)
marathon_add_test(deque_test)
marathon_add_test(dial_queue_test)
marathon_add_test(weight_queue_test)
marathon_add_test(grid_test)

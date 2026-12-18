function(marathon_add_benchmark source)
  get_filename_component(name ${source} NAME_WE)
  add_executable(${name} ${source})
  target_include_directories(${name} PRIVATE ${CMAKE_SOURCE_DIR})
  target_link_libraries(${name} PRIVATE benchmark::benchmark_main)
  target_compile_options(${name} PRIVATE -Wall)
endfunction()

# benchmarks/<category>/<name>_benchmark.cpp, registered by being there.
file(GLOB_RECURSE benchmark_sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/*_benchmark.cpp)
foreach(source ${benchmark_sources})
  marathon_add_benchmark(${source})
endforeach()

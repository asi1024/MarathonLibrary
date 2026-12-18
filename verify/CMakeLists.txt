# verify/<category>/<problem>.test.cpp solves a Library Checker problem with the
# snippets, and scripts/verify.py runs it against the generated cases. They are
# built here as well so that a change to a snippet cannot break one unnoticed.
file(GLOB_RECURSE verify_sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/*.test.cpp)
foreach(source ${verify_sources})
  file(RELATIVE_PATH relative ${CMAKE_CURRENT_SOURCE_DIR} ${source})
  string(REGEX REPLACE "\\.test\\.cpp$" "" stem ${relative})
  string(MAKE_C_IDENTIFIER "verify_${stem}" name)
  add_executable(${name} ${source})
  target_include_directories(${name} PRIVATE ${CMAKE_SOURCE_DIR})
  target_include_directories(${name} SYSTEM PRIVATE ${CMAKE_SOURCE_DIR}/ac-library)
  target_compile_options(${name} PRIVATE -Wall)
endforeach()

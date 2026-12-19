cmake_minimum_required(VERSION 3.20)
project(MetaRebuild LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# Writes build/compile_commands.json so editors know the include paths and the C++ standard.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra -Wpedantic -Werror)

enable_testing()

# Registers one test program: builds SOURCE into an executable named NAME, links it with LINK, and
# adds it to ctest, tagged with LABELS when given.
function(meta_add_test)
  cmake_parse_arguments(ARG "" "NAME;SOURCE" "LINK;LABELS" ${ARGN})
  add_executable(${ARG_NAME} ${ARG_SOURCE})
  target_link_libraries(${ARG_NAME} PRIVATE ${ARG_LINK})
  add_test(NAME ${ARG_NAME} COMMAND ${ARG_NAME})
  if(ARG_LABELS)
    set_tests_properties(${ARG_NAME} PROPERTIES LABELS "${ARG_LABELS}")
  endif()
endfunction()

# Each layer adds its own add_subdirectory line when its skeleton is written, because CMake rejects
# a library target that has no source files yet.
add_subdirectory(src/TBLS.Core)
add_subdirectory(src/TBLS.MetaModel)
add_subdirectory(src/TBLS.Entities)

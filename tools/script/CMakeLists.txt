cmake_minimum_required(VERSION 3.16)

# set project information
project(cgraph C)
set(PRO cgraph)
set(VERSION 0.0.0)

# locate the repository root (works when this file is at the root or in tools/script)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src")
  set(ROOT "${CMAKE_CURRENT_SOURCE_DIR}")
elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../src")
  get_filename_component(ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
else()
  set(ROOT "${CMAKE_CURRENT_SOURCE_DIR}")
endif()

# project directories
set(INC "${ROOT}/include")
set(SRC "${ROOT}/src")
set(SRC_TYPE "${SRC}/type")
set(TST "${ROOT}/tests")
set(LIB "${ROOT}/lib")
set(DOC "${ROOT}/doc")

# build mode: default to debug, honor MODE=release from the environment
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  if(DEFINED ENV{MODE} AND "$ENV{MODE}" STREQUAL "release")
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
  else()
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
  endif()
endif()

set(CMAKE_C_FLAGS_DEBUG "-g -DDEBUG -O0")
set(CMAKE_C_FLAGS_RELEASE "-O2")

add_compile_options(-std=c99 -Wall -pedantic -fPIC -fgnu89-inline)
if(NOT CMAKE_C_COMPILER_ID MATCHES "[Tt][Cc][Cc]" AND NOT CMAKE_C_COMPILER MATCHES "[Tt][Cc][Cc]")
  add_compile_options(-pedantic-errors)
endif()

# recursively discover all C sources (ignore hidden files)
file(GLOB_RECURSE SRC_LIST CONFIGURE_DEPENDS "${SRC}/*.c")
foreach(_file IN LISTS SRC_LIST)
  file(RELATIVE_PATH _rel "${SRC}" "${_file}")
  if(_rel MATCHES "(^|/)\\.")
    list(REMOVE_ITEM SRC_LIST "${_file}")
  endif()
endforeach()
list(SORT SRC_LIST)

# discover the C tests (ignore hidden files)
file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS "${TST}/*.c")
foreach(_file IN LISTS TEST_SOURCES)
  get_filename_component(_name "${_file}" NAME)
  if(_name MATCHES "^\\.")
    list(REMOVE_ITEM TEST_SOURCES "${_file}")
  endif()
endforeach()
list(SORT TEST_SOURCES)

# shared library of cgraph
add_library(cgraph_shared SHARED ${SRC_LIST})
set_target_properties(cgraph_shared PROPERTIES
  OUTPUT_NAME ${PRO}
  LIBRARY_OUTPUT_DIRECTORY "${LIB}"
  ARCHIVE_OUTPUT_DIRECTORY "${LIB}"
  RUNTIME_OUTPUT_DIRECTORY "${LIB}")
target_include_directories(cgraph_shared PUBLIC "${INC}" "${SRC_TYPE}")
if(NOT WIN32)
  target_link_libraries(cgraph_shared PRIVATE m)
endif()
add_custom_target(cgraph_libdir ALL
  COMMAND ${CMAKE_COMMAND} -E make_directory "${LIB}"
  COMMENT "ensure lib directory exists")
add_dependencies(cgraph_shared cgraph_libdir)

# static library of cgraph
add_library(cgraph_static STATIC ${SRC_LIST})
set_target_properties(cgraph_static PROPERTIES
  OUTPUT_NAME ${PRO}
  ARCHIVE_OUTPUT_DIRECTORY "${LIB}"
  RUNTIME_OUTPUT_DIRECTORY "${LIB}")
target_include_directories(cgraph_static PUBLIC "${INC}" "${SRC_TYPE}")
add_dependencies(cgraph_static cgraph_libdir)

# test executables, registered with CTest
enable_testing()
set(TEST_EXECUTABLES "")
foreach(_test_source IN LISTS TEST_SOURCES)
  get_filename_component(_test_name "${_test_source}" NAME_WE)
  add_executable(${_test_name} "${_test_source}")
  target_include_directories(${_test_name} PRIVATE "${INC}" "${SRC_TYPE}")
  target_link_libraries(${_test_name} PRIVATE cgraph_static)
  if(NOT WIN32)
    target_link_libraries(${_test_name} PRIVATE m)
    if(NOT CMAKE_C_COMPILER_ID MATCHES "[Tt][Cc][Cc]" AND NOT CMAKE_C_COMPILER MATCHES "[Tt][Cc][Cc]")
      target_link_options(${_test_name} PRIVATE -static)
    endif()
  endif()
  set_target_properties(${_test_name} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${TST}")
  add_test(NAME ${_test_name} COMMAND ${_test_name} WORKING_DIRECTORY "${TST}")
  list(APPEND TEST_EXECUTABLES "${TST}/${_test_name}${CMAKE_EXECUTABLE_SUFFIX}")
endforeach()

# remove generated files and the lib directory
add_custom_target(distclean
  COMMAND ${CMAKE_COMMAND} -E remove -f ${TEST_EXECUTABLES}
  COMMAND ${CMAKE_COMMAND} -E remove_directory "${LIB}"
  COMMENT "clean all the generated files and directories"
  VERBATIM)

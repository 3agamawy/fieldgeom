# The Python module `fieldgeom`: the facade as C functions in a shared library, and a package that
# calls it through ctypes. It lands in <build>/python/fieldgeom. Nothing has to be installed but
# Python and numpy.
add_library(fieldgeom_native SHARED native.cpp)
target_link_libraries(fieldgeom_native PRIVATE fieldgeom::fieldgeom)
fg_set_compiler_flags(fieldgeom_native)
set_target_properties(
  fieldgeom_native PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/fieldgeom
                              LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/fieldgeom)
configure_file(fieldgeom/__init__.py ${CMAKE_CURRENT_BINARY_DIR}/fieldgeom/__init__.py COPYONLY)

# The test needs a Python with numpy. The first one that has it is used.
if(FG_BUILD_TESTS AND NOT FG_PYTHON)
  find_package(Python3 COMPONENTS Interpreter QUIET)
  foreach(candidate IN ITEMS python python3 "${Python3_EXECUTABLE}")
    execute_process(
      COMMAND ${candidate} -c "import numpy"
      RESULT_VARIABLE FG_NO_NUMPY
      OUTPUT_QUIET ERROR_QUIET)
    if(FG_NO_NUMPY EQUAL 0)
      set(FG_PYTHON
          ${candidate}
          CACHE STRING "A Python with numpy")
      break()
    endif()
  endforeach()
endif()
if(FG_BUILD_TESTS AND FG_PYTHON)
  add_test(NAME python.simulate COMMAND ${FG_PYTHON} ${CMAKE_CURRENT_SOURCE_DIR}/test_fieldgeom.py
                                        ${PROJECT_SOURCE_DIR}/tests/data)
  set_tests_properties(
    python.simulate PROPERTIES LABELS unit ENVIRONMENT
                               "FIELDGEOM_NATIVE=$<TARGET_FILE:fieldgeom_native>;PYTHONDONTWRITEBYTECODE=1")
elseif(FG_BUILD_TESTS)
  message(STATUS "No Python with numpy: the Python module is built and not tested")
endif()

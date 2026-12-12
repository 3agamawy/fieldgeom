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
# Shapes written in Python and saved as .shape.json (step #20, first part). Plain Python: it
# writes the file itself and needs the library only to load it afterwards.
configure_file(fieldgeom/shapes.py ${CMAKE_CURRENT_BINARY_DIR}/fieldgeom/shapes.py COPYONLY)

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
  # Step #20, first part: shapes written in Python give the bytes the engine writes, and the
  # engine reads them. Step #7: the example of the README runs as it stands.
  # Step #34: the requirements of a design, answered from Python with the bytes of `fg require`.
  foreach(case "shapes:test_shapes.py:${PROJECT_SOURCE_DIR}/tests/data"
               "readme:test_readme.py:${PROJECT_SOURCE_DIR}"
               "requirements:test_requirements.py:${PROJECT_SOURCE_DIR}/tests/data")
    string(REPLACE ":" ";" case "${case}")
    list(GET case 0 name)
    list(GET case 1 script)
    list(REMOVE_AT case 0 1)
    list(JOIN case ":" where)  # a Windows path holds a colon of its own
    add_test(NAME python.${name} COMMAND ${FG_PYTHON} ${CMAKE_CURRENT_SOURCE_DIR}/${script} ${where})
    set_tests_properties(
      python.${name} PROPERTIES LABELS unit ENVIRONMENT
                                "FIELDGEOM_NATIVE=$<TARGET_FILE:fieldgeom_native>;PYTHONDONTWRITEBYTECODE=1;FG_CLI=$<TARGET_FILE:fg>")
  endforeach()
  # Step #5: every shape file of the repository against the published schema of version 1, and
  # the shared cases, good and bad. The checker is plain Python: it needs no package.
  add_test(NAME shape.schema COMMAND ${FG_PYTHON} ${PROJECT_SOURCE_DIR}/tools/check_shape_schema.py
                                     ${PROJECT_SOURCE_DIR})
  set_tests_properties(shape.schema PROPERTIES LABELS unit ENVIRONMENT "PYTHONDONTWRITEBYTECODE=1")
elseif(FG_BUILD_TESTS)
  message(STATUS "No Python with numpy: the Python module is built and not tested")
endif()

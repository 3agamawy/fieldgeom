# Runs `fg inspect <model> --json` and compares what it prints with a stored report, byte for
# byte, and its exit code with the expected one.
#   cmake -DFG=<fg executable> -DMODEL=<file> -DEXPECTED=<report.json> -DCODE=<0|2> -P
#         tools/check_inspect.cmake
cmake_minimum_required(VERSION 3.24)

# What was printed goes to a file in the folder the test runs in, named after the model, so
# that tests running side by side do not share it.
get_filename_component(name "${MODEL}" NAME)
set(printed "${CMAKE_CURRENT_BINARY_DIR}/fg_inspect_${name}.json")

execute_process(
  COMMAND "${FG}" inspect "${MODEL}" --json
  OUTPUT_FILE "${printed}"
  ERROR_VARIABLE said
  RESULT_VARIABLE code)
if(NOT code STREQUAL "${CODE}")
  message(FATAL_ERROR "fg inspect ended with ${code}, expected ${CODE}. ${said}")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" -E compare_files "${printed}" "${EXPECTED}"
                RESULT_VARIABLE differs)
if(differs)
  message(FATAL_ERROR "what fg inspect printed (${printed}) is not ${EXPECTED}")
endif()
file(REMOVE "${printed}")

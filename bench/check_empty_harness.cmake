# Runs fg_bench so that no benchmark is selected and checks the JSON document it writes.
# Usage: cmake -DFG_BENCH=<exe> -DFG_OUT=<file> -P check_empty_harness.cmake
execute_process(COMMAND "${FG_BENCH}" --filter "no benchmark has this name" --out "${FG_OUT}"
                RESULT_VARIABLE exit_code)
if(NOT exit_code EQUAL 0)
  message(FATAL_ERROR "fg_bench exited with code ${exit_code}")
endif()

file(READ "${FG_OUT}" document)
string(JSON schema_version GET "${document}" schema_version) # fails the test if the JSON is invalid
string(JSON result_count LENGTH "${document}" results)
string(JSON compiler GET "${document}" build compiler)

if(NOT schema_version EQUAL 1)
  message(FATAL_ERROR "unexpected schema_version: ${schema_version}")
endif()
if(NOT result_count EQUAL 0)
  message(FATAL_ERROR "expected an empty result list, found ${result_count} results")
endif()
if(compiler STREQUAL "")
  message(FATAL_ERROR "build.compiler is empty")
endif()

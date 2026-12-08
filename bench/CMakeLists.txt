# The harness is a library so that it can be unit tested (tests/bench_harness_test.cpp).
add_library(fg_bench_harness STATIC harness.cpp)
target_include_directories(fg_bench_harness PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(fg_bench_harness PUBLIC fieldgeom::fieldgeom)
target_compile_definitions(
  fg_bench_harness
  PRIVATE FG_BENCH_COMPILER="${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}"
          FG_BENCH_BUILD_TYPE="${CMAKE_BUILD_TYPE}")
fg_set_compiler_flags(fg_bench_harness)

add_executable(fg_bench main.cpp)
target_link_libraries(fg_bench PRIVATE fg_bench_harness)
target_compile_definitions(fg_bench PRIVATE FG_BENCH_DATA_DIR="${PROJECT_SOURCE_DIR}/tests/data")
fg_set_compiler_flags(fg_bench)

# The graphics card speed check. Takes its files on the command line.
add_executable(fg_speed_check speed_check.cpp)
target_link_libraries(fg_speed_check PRIVATE fieldgeom::fieldgeom)
fg_set_compiler_flags(fg_speed_check)

# Our half of the comparison with Open CASCADE (tools/race.py).
add_executable(fg_engine_race engine_race.cpp)
target_link_libraries(fg_engine_race PRIVATE fieldgeom::fieldgeom)
fg_set_compiler_flags(fg_engine_race)

# Designs on the graphics card by their formulas alone, next to their tables and bricks.
add_executable(fg_design_speed design_speed.cpp)
target_link_libraries(fg_design_speed PRIVATE fieldgeom::fieldgeom)
fg_set_compiler_flags(fg_design_speed)

# Where the formula of a design is not exact.
add_executable(fg_formula_gaps formula_gaps.cpp)
target_link_libraries(fg_formula_gaps PRIVATE fieldgeom::fieldgeom)
fg_set_compiler_flags(fg_formula_gaps)

# The harness itself is tested: with a filter that matches nothing it must still write a valid
# document with an empty result list.
add_test(
  NAME bench.empty_harness
  COMMAND
    ${CMAKE_COMMAND} -DFG_BENCH=$<TARGET_FILE:fg_bench>
    -DFG_OUT=${CMAKE_CURRENT_BINARY_DIR}/empty_harness.json -P
    ${CMAKE_CURRENT_SOURCE_DIR}/check_empty_harness.cmake)
set_tests_properties(bench.empty_harness PROPERTIES LABELS unit)

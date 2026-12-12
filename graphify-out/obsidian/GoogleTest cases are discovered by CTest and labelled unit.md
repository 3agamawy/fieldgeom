---
source_file: "tests/CMakeLists.txt"
type: "concept"
community: "Community 36"
location: "L66"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_36
---

# GoogleTest cases are discovered by CTest and labelled unit

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[testsCMakeLists.txt|tests/CMakeLists.txt]] · [tests/CMakeLists.txt:66-105](vscode://file/C:/Users/3agamawy/fieldgeom/tests/CMakeLists.txt:66)

```cmake
target_include_directories(fg_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/data ${PROJECT_SOURCE_DIR}/src/brep)
target_compile_definitions(
  fg_tests
  PRIVATE FG_EXPECTED_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
          FG_EXPECTED_VERSION_MINOR=${PROJECT_VERSION_MINOR}
          FG_EXPECTED_VERSION_PATCH=${PROJECT_VERSION_PATCH}
          FG_EXPECTED_VERSION_STRING="${PROJECT_VERSION}"
          FG_SAMPLES_DIR="${PROJECT_SOURCE_DIR}/samples"
          FG_TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")
fg_set_compiler_flags(fg_tests)
if(TARGET fg_bench_harness)
  target_sources(fg_tests PRIVATE bench_harness_test.cpp)
  target_link_libraries(fg_tests PRIVATE fg_bench_harness)
endif()

# Module layering: which module may include which (docs/ARCHITECTURE.md, section 2).
add_test(NAME layering COMMAND ${CMAKE_COMMAND} -DFG_ROOT=${PROJECT_SOURCE_DIR} -P
                               ${PROJECT_SOURCE_DIR}/tools/check_layering.cmake)
set_tests_properties(layering PROPERTIES LABELS unit)
# The check can fail: a tree with a planted fault is refused, and for the reason planted.
add_test(NAME layering.sees_rounding
         COMMAND ${CMAKE_COMMAND} -DFG_ROOT=${CMAKE_CURRENT_SOURCE_DIR}/data/layering/rounding -P
                 ${PROJECT_SOURCE_DIR}/tools/check_layering.cmake)
set_tests_properties(
  layering.sees_rounding PROPERTIES LABELS unit PASS_REGULAR_EXPRESSION
                                    "planted.cpp:[ \r\n]+rounds outside fieldgeom/core/interval_math.h")
# Step #4: a module that answers a point asks for no angle. Step #6: no geometry module includes
# `process` or `motion`, and none holds one of their terms. The first Linux run: the engine does
# not call the C library's length of (x, y).
foreach(case "angles:asks for an angle where a point is answered"
             "process:module 'eval' must not include module 'process'"
             "terms:module 'eval' holds a term of process or motion"
             "length:calls the library's hypot")
  string(REPLACE ":" ";" case "${case}")
  list(GET case 0 fault)
  list(GET case 1 said)
  string(REPLACE " " "[ \r\n]+" said "${said}")  # a long message is wrapped
  add_test(NAME layering.sees_${fault}
           COMMAND ${CMAKE_COMMAND} -DFG_ROOT=${CMAKE_CURRENT_SOURCE_DIR}/data/layering/${fault} -P
                   ${PROJECT_SOURCE_DIR}/tools/check_layering.cmake)
```
<!-- context:end -->

## Connections
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - `references` [INFERRED]
- [[testsCMakeLists.txt]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_36
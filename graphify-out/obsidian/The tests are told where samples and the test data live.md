---
source_file: "tests/CMakeLists.txt"
type: "concept"
community: "Reader and CLI Tests"
location: "L34"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Reader_and_CLI_Tests
---

# The tests are told where samples/ and the test data live

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[testsCMakeLists.txt|tests/CMakeLists.txt]] · [tests/CMakeLists.txt:34-70](vscode://file/C:/Users/3agamawy/fieldgeom/tests/CMakeLists.txt:34)

```cmake
target_include_directories(fg_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/data)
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

# The tool itself, as a user starts it: what `fg inspect --json` prints is the stored report,
# byte for byte, and its exit code says whether the model has errors.
foreach(case "box:0" "assembly_nauo:0" "box_bspline:0" "box_missing_face:2")
  string(REPLACE ":" ";" case "${case}")
  list(GET case 0 model)
  list(GET case 1 code)
  add_test(
    NAME fg_inspect_${model}
    COMMAND
      ${CMAKE_COMMAND} -DFG=$<TARGET_FILE:fg> -DMODEL=${CMAKE_CURRENT_SOURCE_DIR}/data/step/${model}.stp
      -DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/data/step/reports/${model}.stp.json -DCODE=${code} -P
      ${PROJECT_SOURCE_DIR}/tools/check_inspect.cmake)
  set_tests_properties(fg_inspect_${model} PROPERTIES LABELS unit)
endforeach()

include(GoogleTest)
gtest_discover_tests(fg_tests PROPERTIES LABELS unit DISCOVERY_TIMEOUT 60)
```
<!-- context:end -->

## Connections
- [[P1 criterion 12 every real file under samples loads]] - `references` [INFERRED]
- [[Rule 6 generated STEP files are committed; files from elsewhere stay in samples and their tests are skipped when absent]] - `references` [INFERRED]
- [[real_files_test.cpp]] - `references` [INFERRED]
- [[testsCMakeLists.txt]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Reader_and_CLI_Tests
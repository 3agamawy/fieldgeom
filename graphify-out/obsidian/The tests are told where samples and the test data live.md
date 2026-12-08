---
source_file: "tests/CMakeLists.txt"
type: "concept"
community: "Community 87"
location: "L36"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_87
---

# The tests are told where samples/ and the test data live

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[testsCMakeLists.txt|tests/CMakeLists.txt]] · [tests/CMakeLists.txt:36-60](vscode://file/C:/Users/3agamawy/fieldgeom/tests/CMakeLists.txt:36)

```cmake
  spline_test.cpp
  api_test.cpp
  determinism_test.cpp
  report_test.cpp
  shape_fingerprint_test.cpp
  shape_test.cpp
  feature_test.cpp
  fingerprint_test.cpp
  mesh_test.cpp
  oracle_test.cpp
  cli_test.cpp)
target_link_libraries(fg_tests PRIVATE fieldgeom::fieldgeom fg_cli GTest::gtest_main)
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
```
<!-- context:end -->

## Connections
- [[P1 criterion 12 every real file under samples loads]] - `references` [INFERRED]
- [[Rule 6 generated STEP files are committed; files from elsewhere stay in samples and their tests are skipped when absent]] - `references` [INFERRED]
- [[real_files_test.cpp]] - `references` [INFERRED]
- [[testsCMakeLists.txt]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_87
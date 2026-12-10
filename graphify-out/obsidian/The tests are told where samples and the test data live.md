---
source_file: "tests/CMakeLists.txt"
type: "concept"
community: "Community 201"
location: "L36"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_201
---

# The tests are told where samples/ and the test data live

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[testsCMakeLists.txt|tests/CMakeLists.txt]] · [tests/CMakeLists.txt:36-60](vscode://file/C:/Users/3agamawy/fieldgeom/tests/CMakeLists.txt:36)

```cmake
  spline_test.cpp
  stl_test.cpp
  api_test.cpp
  determinism_test.cpp
  ray_test.cpp
  report_test.cpp
  service_test.cpp
  shape_fingerprint_test.cpp
  shape_test.cpp
  shell_test.cpp
  feature_test.cpp
  fingerprint_test.cpp
  mesh_test.cpp
  oracle_test.cpp
  cli_test.cpp)
target_link_libraries(fg_tests PRIVATE fieldgeom::fieldgeom fg_cli fg_service_lib GTest::gtest_main)
target_include_directories(fg_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/data ${PROJECT_SOURCE_DIR}/src/brep)
target_compile_definitions(
  fg_tests
  PRIVATE FG_EXPECTED_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
          FG_EXPECTED_VERSION_MINOR=${PROJECT_VERSION_MINOR}
          FG_EXPECTED_VERSION_PATCH=${PROJECT_VERSION_PATCH}
          FG_EXPECTED_VERSION_STRING="${PROJECT_VERSION}"
          FG_SAMPLES_DIR="${PROJECT_SOURCE_DIR}/samples"
          FG_TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")
```
<!-- context:end -->

## Connections
- [[P1 criterion 12 every real file under samples loads]] - `references` [INFERRED]
- [[Rule 6 generated STEP files are committed; files from elsewhere stay in samples and their tests are skipped when absent]] - `references` [INFERRED]
- [[real_files_test.cpp]] - `references` [INFERRED]
- [[testsCMakeLists.txt]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_201
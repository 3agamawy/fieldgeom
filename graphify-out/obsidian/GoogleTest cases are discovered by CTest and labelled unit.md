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

From [[testsCMakeLists.txt|tests/CMakeLists.txt]] · [tests/CMakeLists.txt:66-72](vscode://file/C:/Users/3agamawy/fieldgeom/tests/CMakeLists.txt:66)

```cmake
          FG_SAMPLES_DIR="${PROJECT_SOURCE_DIR}/samples"
          FG_TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")
fg_set_compiler_flags(fg_tests)
if(TARGET fg_bench_harness)
  target_sources(fg_tests PRIVATE bench_harness_test.cpp)
  target_link_libraries(fg_tests PRIVATE fg_bench_harness)
endif()
```
<!-- context:end -->

## Connections
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - `references` [INFERRED]
- [[testsCMakeLists.txt]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_36
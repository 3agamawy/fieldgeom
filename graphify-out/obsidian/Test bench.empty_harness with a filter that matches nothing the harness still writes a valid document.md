---
source_file: "bench/CMakeLists.txt"
type: "concept"
community: "Benchmark Build and Tests"
location: "L15"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Benchmark_Build_and_Tests
---

# Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[benchCMakeLists.txt|bench/CMakeLists.txt]] · [bench/CMakeLists.txt:15-23](vscode://file/C:/Users/3agamawy/fieldgeom/bench/CMakeLists.txt:15)

```cmake
# The harness itself is tested: with a filter that matches nothing it must still write a valid
# document with an empty result list.
add_test(
  NAME bench.empty_harness
  COMMAND
    ${CMAKE_COMMAND} -DFG_BENCH=$<TARGET_FILE:fg_bench>
    -DFG_OUT=${CMAKE_CURRENT_BINARY_DIR}/empty_harness.json -P
    ${CMAKE_CURRENT_SOURCE_DIR}/check_empty_harness.cmake)
set_tests_properties(bench.empty_harness PROPERTIES LABELS unit)
```
<!-- context:end -->

## Connections
- [[M0 pass criteria a clean build and passing tests on both presets, an empty benchmark document, the format check]] - `references` [INFERRED]
- [[benchCMakeLists.txt]] - `references` [EXTRACTED]
- [[benchmain.cpp]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Benchmark_Build_and_Tests
---
source_file: "bench/CMakeLists.txt"
type: "concept"
community: "Benchmark Build and Tests"
location: "L5"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Benchmark_Build_and_Tests
---

# The harness records the compiler and the build type with every run

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[benchCMakeLists.txt|bench/CMakeLists.txt]] · [bench/CMakeLists.txt:5-8](vscode://file/C:/Users/3agamawy/fieldgeom/bench/CMakeLists.txt:5)

```cmake
target_compile_definitions(
  fg_bench_harness
  PRIVATE FG_BENCH_COMPILER="${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}"
          FG_BENCH_BUILD_TYPE="${CMAKE_BUILD_TYPE}")
```
<!-- context:end -->

## Connections
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - `references` [INFERRED]
- [[benchCMakeLists.txt]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Benchmark_Build_and_Tests
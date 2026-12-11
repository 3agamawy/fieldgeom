---
source_file: "bench/CMakeLists.txt"
type: "rationale"
community: "Community 355"
location: "L1"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_355
---

# The benchmark harness is a library so that it can be unit tested

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[benchCMakeLists.txt|bench/CMakeLists.txt]] · [bench/CMakeLists.txt:1-9](vscode://file/C:/Users/3agamawy/fieldgeom/bench/CMakeLists.txt:1)

```cmake
# The harness is a library so that it can be unit tested (tests/bench_harness_test.cpp).
add_library(fg_bench_harness STATIC harness.cpp)
target_include_directories(fg_bench_harness PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(fg_bench_harness PUBLIC fieldgeom::fieldgeom)
target_compile_definitions(
  fg_bench_harness
  PRIVATE FG_BENCH_COMPILER="${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}"
          FG_BENCH_BUILD_TYPE="${CMAKE_BUILD_TYPE}")
fg_set_compiler_flags(fg_bench_harness)
```

Groups it belongs to:

- How the build is wired: one library, the command library, the harness library, GoogleTest and the CMake-script tests: with [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]], [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]], [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]], [[Test layering which module may include which]], [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]]
<!-- context:end -->

## Connections
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - `references` [INFERRED]
- [[T5 benchmarks use an in-house harness with JSON output]] - `semantically_similar_to` [INFERRED]
- [[The bench folder comes before the tests, because the harness has unit tests of its own]] - `references` [EXTRACTED]
- [[benchCMakeLists.txt]] - `references` [EXTRACTED]
- [[bench_harness_test.cpp]] - `references` [EXTRACTED]
- [[harness.cpp]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_355
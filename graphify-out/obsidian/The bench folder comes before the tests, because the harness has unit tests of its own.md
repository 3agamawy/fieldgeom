---
source_file: "CMakeLists.txt"
type: "concept"
community: "Benchmark Build and Tests"
location: "L52"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Benchmark_Build_and_Tests
---

# The bench folder comes before the tests, because the harness has unit tests of its own

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[CMakeLists.txt|CMakeLists.txt]] · [CMakeLists.txt:52](vscode://file/C:/Users/3agamawy/fieldgeom/CMakeLists.txt:52)

```cmake
  add_subdirectory(bench) # before tests: the harness has unit tests of its own
```
<!-- context:end -->

## Connections
- [[CMakeLists.txt]] - `references` [EXTRACTED]
- [[The benchmark harness is a library so that it can be unit tested]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Benchmark_Build_and_Tests
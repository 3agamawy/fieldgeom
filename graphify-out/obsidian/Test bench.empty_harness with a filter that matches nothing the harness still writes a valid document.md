---
source_file: "bench/CMakeLists.txt"
type: "concept"
community: "Community 344"
location: "L15"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_344
---

# Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[benchCMakeLists.txt|bench/CMakeLists.txt]] · [bench/CMakeLists.txt:16-19](vscode://file/C:/Users/3agamawy/fieldgeom/bench/CMakeLists.txt:16)

```cmake
# The graphics card speed check. Takes its files on the command line.
add_executable(fg_speed_check speed_check.cpp)
target_link_libraries(fg_speed_check PRIVATE fieldgeom::fieldgeom)
fg_set_compiler_flags(fg_speed_check)
```
<!-- context:end -->

## Connections
- [[M0 pass criteria a clean build and passing tests on both presets, an empty benchmark document, the format check]] - `references` [INFERRED]
- [[benchCMakeLists.txt]] - `references` [EXTRACTED]
- [[benchmain.cpp]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_344
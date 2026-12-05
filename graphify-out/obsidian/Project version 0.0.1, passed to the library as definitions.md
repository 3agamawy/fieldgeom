---
source_file: "CMakeLists.txt"
type: "concept"
community: "Library Sources and Version"
location: "L40"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Library_Sources_and_Version
---

# Project version 0.0.1, passed to the library as definitions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[CMakeLists.txt|CMakeLists.txt]] · [CMakeLists.txt:40-56](vscode://file/C:/Users/3agamawy/fieldgeom/CMakeLists.txt:40)

```cmake
target_compile_definitions(
  fieldgeom
  PRIVATE FG_VERSION_MAJOR=${PROJECT_VERSION_MAJOR} FG_VERSION_MINOR=${PROJECT_VERSION_MINOR}
          FG_VERSION_PATCH=${PROJECT_VERSION_PATCH} FG_VERSION_STRING="${PROJECT_VERSION}")
fg_set_compiler_flags(fieldgeom)

add_subdirectory(apps)

if(FG_BUILD_TESTS OR FG_BUILD_BENCH)
  enable_testing()
endif()
if(FG_BUILD_BENCH)
  add_subdirectory(bench) # before tests: the harness has unit tests of its own
endif()
if(FG_BUILD_TESTS)
  add_subdirectory(tests)
endif()
```
<!-- context:end -->

## Connections
- [[CMakeLists.txt]] - `references` [EXTRACTED]
- [[version.cpp]] - `references` [INFERRED]
- [[version.h]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Library_Sources_and_Version
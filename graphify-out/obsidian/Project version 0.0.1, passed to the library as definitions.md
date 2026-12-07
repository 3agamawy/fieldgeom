---
source_file: "CMakeLists.txt"
type: "concept"
community: "Community 214"
location: "L44"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_214
---

# Project version 0.0.1, passed to the library as definitions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[CMakeLists.txt|CMakeLists.txt]] · [CMakeLists.txt:44-68](vscode://file/C:/Users/3agamawy/fieldgeom/CMakeLists.txt:44)

```cmake
  src/eval/reference.cpp
  src/query/query.cpp
  src/feature/check.cpp
  src/mesh/elements.cpp
  src/mesh/surface.cpp
  src/io/source.cpp
  src/io/importer.cpp
  src/io/report.cpp
  src/step/part21.cpp
  src/step/schema.cpp
  src/step/reader.cpp
  src/step/reader_units.cpp
  src/step/reader_geometry.cpp
  src/step/reader_topology.cpp
  src/step/reader_assembly.cpp
  src/api/scene.cpp
  src/api/engine.cpp)
add_library(fieldgeom::fieldgeom ALIAS fieldgeom)
target_include_directories(fieldgeom PUBLIC include)
target_compile_definitions(
  fieldgeom
  PRIVATE FG_VERSION_MAJOR=${PROJECT_VERSION_MAJOR} FG_VERSION_MINOR=${PROJECT_VERSION_MINOR}
          FG_VERSION_PATCH=${PROJECT_VERSION_PATCH} FG_VERSION_STRING="${PROJECT_VERSION}")
fg_set_compiler_flags(fieldgeom)
include(cmake/FgCuda.cmake)
```
<!-- context:end -->

## Connections
- [[CMakeLists.txt]] - `references` [EXTRACTED]
- [[version.cpp]] - `references` [INFERRED]
- [[version.h]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_214
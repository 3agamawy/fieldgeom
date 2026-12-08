---
source_file: "CMakeLists.txt"
type: "concept"
community: "Community 225"
location: "L56"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_225
---

# The bench folder comes before the tests, because the harness has unit tests of its own

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[CMakeLists.txt|CMakeLists.txt]] · [CMakeLists.txt:56-80](vscode://file/C:/Users/3agamawy/fieldgeom/CMakeLists.txt:56)

```cmake
  src/boundary/table.cpp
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
  src/api/formula_evaluator.cpp
  src/api/gpu_evaluator.cpp
  src/api/scene.cpp
  src/api/simulator.cpp
  src/api/engine.cpp)
add_library(fieldgeom::fieldgeom ALIAS fieldgeom)
target_include_directories(fieldgeom PUBLIC include)
set_target_properties(fieldgeom PROPERTIES POSITION_INDEPENDENT_CODE ON) # for python/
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
- [[The benchmark harness is a library so that it can be unit tested]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_225
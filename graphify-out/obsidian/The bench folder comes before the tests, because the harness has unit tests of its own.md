---
source_file: "CMakeLists.txt"
type: "concept"
community: "Community 184"
location: "L56"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_184
---

# The bench folder comes before the tests, because the harness has unit tests of its own

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[CMakeLists.txt|CMakeLists.txt]] · [CMakeLists.txt:56-80](vscode://file/C:/Users/3agamawy/fieldgeom/CMakeLists.txt:56)

```cmake
  src/view/camera.cpp
  src/view/cells.cpp
  src/view/spans.cpp
  src/view/direct.cpp
  src/view/witness.cpp
  src/feature/check.cpp
  src/feature/recognise.cpp
  src/feature/edit.cpp
  src/mesh/elements.cpp
  src/mesh/faces.cpp
  src/mesh/surface.cpp
  src/mesh/export.cpp
  src/scan/compare.cpp
  src/dfm/dfm.cpp
  src/boundary/curves.cpp
  src/boundary/table.cpp
  src/io/source.cpp
  src/io/stl.cpp
  src/io/importer.cpp
  src/io/report.cpp
  src/step/part21.cpp
  src/step/schema.cpp
  src/step/reader.cpp
  src/step/reader_units.cpp
  src/step/reader_geometry.cpp
```
<!-- context:end -->

## Connections
- [[CMakeLists.txt]] - `references` [EXTRACTED]
- [[The benchmark harness is a library so that it can be unit tested]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_184
---
source_file: "CMakeLists.txt"
type: "rationale"
community: "Diagnostic Record"
location: "L15"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Diagnostic_Record
---

# One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** One target keeps the build simple while the rule is still enforced

From [[CMakeLists.txt|CMakeLists.txt]] · [CMakeLists.txt:15-39](vscode://file/C:/Users/3agamawy/fieldgeom/CMakeLists.txt:15)

```cmake
# One library, sources grouped by module. Which module may include which is checked by the
# "layering" test (tools/check_layering.cmake), not by separate targets.
add_library(
  fieldgeom STATIC
  src/version.cpp
  src/core/vec.cpp
  src/core/diagnostic.cpp
  src/core/job.cpp
  src/core/json.cpp
  src/core/json_value.cpp
  src/core/sha256.cpp
  src/graph/graph.cpp
  src/graph/feature.cpp
  src/graph/history.cpp
  src/graph/shape.cpp
  src/prim/primitive.cpp
  src/brep/model.cpp
  src/brep/check.cpp
  src/brep/tessellate.cpp
  src/brep/kernel.cpp
  src/brep/trim.cpp
  src/brep/face_set_build.cpp
  src/brep/face_set.cpp
  src/compile/compile.cpp
  src/eval/reference.cpp
```

Groups it belongs to:

- How the build is wired: one library, the command library, the harness library, GoogleTest and the CMake-script tests: with [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]], [[The benchmark harness is a library so that it can be unit tested]], [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]], [[Test layering which module may include which]], [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]]
<!-- context:end -->

## Connections
- [[CMakeLists.txt]] - `references` [EXTRACTED]
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [INFERRED]
- [[S2 modules and dependency order as in ARCHITECTURE section 2]] - `semantically_similar_to` [INFERRED]
- [[Test layering which module may include which]] - `references` [EXTRACTED]
- [[brepcheck.cpp]] - `references` [EXTRACTED]
- [[brepmodel.cpp]] - `references` [EXTRACTED]
- [[diagnostic.cpp]] - `references` [EXTRACTED]
- [[engine.cpp]] - `references` [EXTRACTED]
- [[feature.cpp]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `references` [EXTRACTED]
- [[history.cpp]] - `references` [EXTRACTED]
- [[importer.cpp]] - `references` [EXTRACTED]
- [[job.cpp]] - `references` [EXTRACTED]
- [[json.cpp]] - `references` [EXTRACTED]
- [[part21.cpp]] - `references` [EXTRACTED]
- [[reader.cpp]] - `references` [EXTRACTED]
- [[reader_assembly.cpp]] - `references` [EXTRACTED]
- [[reader_geometry.cpp]] - `references` [EXTRACTED]
- [[reader_topology.cpp]] - `references` [EXTRACTED]
- [[reader_units.cpp]] - `references` [EXTRACTED]
- [[report.cpp]] - `references` [EXTRACTED]
- [[schema.cpp]] - `references` [EXTRACTED]
- [[source.cpp]] - `references` [EXTRACTED]
- [[tessellate.cpp]] - `references` [EXTRACTED]
- [[vec.cpp]] - `references` [EXTRACTED]
- [[version.cpp]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Diagnostic_Record
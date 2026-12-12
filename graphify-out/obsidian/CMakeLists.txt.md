---
source_file: "CMakeLists.txt"
type: "document"
community: "Community 355"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_355
---

# CMakeLists.txt

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [CMakeLists.txt](vscode://file/C:/Users/3agamawy/fieldgeom/CMakeLists.txt) · 120 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time
- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-08 · `a2c00703d` · mesh: cut triangles where one face runs smoothly into the next
- 2026-12-08 · `0845ddc94` · io: read STL scans, text and binary
- 2026-12-08 · `71b6088db` · A solid whose surface passes through itself is read as one body
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-08 · `3dae35261` · Exact distances at edges from a design's formula, and a map of which shapes matter where
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `890eb22b3` · A design is answered by its formula first, and its table is made when needed
- and 26 earlier

> [!abstract]- Full source (120 lines)
> ```cmake
> cmake_minimum_required(VERSION 3.24)
>
> project(fieldgeom VERSION 0.0.1 DESCRIPTION "Field-based geometry engine" LANGUAGES CXX)
>
> set(CMAKE_CXX_STANDARD 20)
> set(CMAKE_CXX_STANDARD_REQUIRED ON)
> set(CMAKE_CXX_EXTENSIONS OFF)
> set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
>
> option(FG_BUILD_TESTS "Build the unit and property tests" ON)
> option(FG_BUILD_BENCH "Build the benchmark harness" ON)
>
> include(cmake/FgCompilerFlags.cmake)
>
> # One library, sources grouped by module. Which module may include which is checked by the
> # "layering" test (tools/check_layering.cmake), not by separate targets.
> add_library(
>   fieldgeom STATIC
>   src/version.cpp
>   src/core/vec.cpp
>   src/core/diagnostic.cpp
>   src/core/job.cpp
>   src/core/json.cpp
>   src/core/json_value.cpp
>   src/core/own_frame.cpp
>   src/core/sha256.cpp
>   src/graph/graph.cpp
>   src/graph/feature.cpp
>   src/graph/fingerprint.cpp
>   src/graph/history.cpp
>   src/graph/shape.cpp
>   src/prim/primitive.cpp
>   src/brep/model.cpp
>   src/brep/check.cpp
>   src/brep/tessellate.cpp
>   src/brep/kernel.cpp
>   src/brep/curvature.cpp
>   src/brep/patch.cpp
>   src/brep/patch_ray.cpp
>   src/brep/patch_pieces.cpp
>   src/brep/patch_trim.cpp
>   src/brep/bezier.cpp
>   src/brep/trim.cpp
>   src/brep/face_set_build.cpp
>   src/brep/fingerprint.cpp
>   src/brep/fingerprint_text.cpp
>   src/brep/face_set.cpp
>   src/brep/bricks_build.cpp
>   src/brep/bricks_score.cpp
>   src/sweep/profile.cpp
>   src/sweep/sweep.cpp
>   src/compile/compile.cpp
>   src/compile/formula.cpp
>   src/compile/formula_edges.cpp
>   src/eval/reference.cpp
>   src/eval/budget.cpp
>   src/query/query.cpp
>   src/query/curvature.cpp
>   src/view/camera.cpp
>   src/view/cells.cpp
>   src/view/spans.cpp
>   src/view/direct.cpp
>   src/view/witness.cpp
>   src/feature/check.cpp
>   src/feature/recognise.cpp
>   src/feature/edit.cpp
>   src/mesh/elements.cpp
>   src/mesh/faces.cpp
>   src/mesh/surface.cpp
>   src/mesh/export.cpp
>   src/scan/compare.cpp
>   src/dfm/dfm.cpp
>   src/boundary/curves.cpp
>   src/boundary/table.cpp
>   src/io/source.cpp
>   src/io/stl.cpp
>   src/io/importer.cpp
>   src/io/report.cpp
>   src/step/part21.cpp
>   src/step/schema.cpp
>   src/step/reader.cpp
>   src/step/reader_units.cpp
>   src/step/reader_geometry.cpp
>   src/step/reader_topology.cpp
>   src/step/reader_assembly.cpp
>   src/process/frames.cpp
>   src/process/stock.cpp
>   src/api/formula_evaluator.cpp
>   src/api/gpu_evaluator.cpp
>   src/api/scene.cpp
>   src/api/document.cpp
>   src/api/checks.cpp
>   src/api/simulator.cpp
>   src/api/engine.cpp)
> add_library(fieldgeom::fieldgeom ALIAS fieldgeom)
> target_include_directories(fieldgeom PUBLIC include)
> set_target_properties(fieldgeom PROPERTIES POSITION_INDEPENDENT_CODE ON) # for python/
> target_compile_definitions(
>   fieldgeom
>   PRIVATE FG_VERSION_MAJOR=${PROJECT_VERSION_MAJOR} FG_VERSION_MINOR=${PROJECT_VERSION_MINOR}
>           FG_VERSION_PATCH=${PROJECT_VERSION_PATCH} FG_VERSION_STRING="${PROJECT_VERSION}")
> fg_set_compiler_flags(fieldgeom)
> include(cmake/FgCuda.cmake)
> fg_add_gpu(fieldgeom)
>
> add_subdirectory(apps)
>
> if(FG_BUILD_TESTS OR FG_BUILD_BENCH)
>   enable_testing()
> endif()
> if(FG_BUILD_BENCH)
>   add_subdirectory(bench) # before tests: the harness has unit tests of its own
> endif()
> if(FG_BUILD_TESTS)
>   add_subdirectory(tests)
> endif()
> option(FG_BUILD_PYTHON "Build the Python module" ON)
> if(FG_BUILD_PYTHON)
>   add_subdirectory(python)
> endif()
> ```
<!-- context:end -->

## Connections
- [[C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH]] - `references` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[Project version 0.0.1, passed to the library as definitions]] - `references` [EXTRACTED]
- [[The bench folder comes before the tests, because the harness has unit tests of its own]] - `references` [EXTRACTED]
- [[appsCMakeLists.txt]] - `references` [EXTRACTED]
- [[benchCMakeLists.txt]] - `references` [EXTRACTED]
- [[testsCMakeLists.txt]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_355
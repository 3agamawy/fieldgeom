cmake_minimum_required(VERSION 3.24)

project(fieldgeom VERSION 0.0.1 DESCRIPTION "Field-based geometry engine" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(FG_BUILD_TESTS "Build the unit and property tests" ON)
option(FG_BUILD_BENCH "Build the benchmark harness" ON)

include(cmake/FgCompilerFlags.cmake)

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
  src/core/own_frame.cpp
  src/core/sha256.cpp
  src/graph/graph.cpp
  src/graph/feature.cpp
  src/graph/fingerprint.cpp
  src/graph/history.cpp
  src/graph/shape.cpp
  src/prim/primitive.cpp
  src/brep/model.cpp
  src/brep/check.cpp
  src/brep/tessellate.cpp
  src/brep/kernel.cpp
  src/brep/curvature.cpp
  src/brep/patch.cpp
  src/brep/patch_ray.cpp
  src/brep/patch_pieces.cpp
  src/brep/patch_trim.cpp
  src/brep/bezier.cpp
  src/brep/trim.cpp
  src/brep/face_set_build.cpp
  src/brep/fingerprint.cpp
  src/brep/fingerprint_text.cpp
  src/brep/face_set.cpp
  src/brep/bricks_build.cpp
  src/brep/bricks_score.cpp
  src/sweep/move_index.cpp
  src/sweep/packed.cpp
  src/sweep/profile.cpp
  src/sweep/sweep.cpp
  src/compile/compile.cpp
  src/compile/formula.cpp
  src/compile/formula_edges.cpp
  src/eval/reference.cpp
  src/eval/budget.cpp
  src/query/query.cpp
  src/query/curvature.cpp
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
  src/step/reader_topology.cpp
  src/step/reader_assembly.cpp
  src/process/float32.cpp
  src/process/frames.cpp
  src/process/stock.cpp
  src/api/formula_evaluator.cpp
  src/api/gpu_evaluator.cpp
  src/api/scene.cpp
  src/api/document.cpp
  src/api/checks.cpp
  src/api/requirements.cpp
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
fg_add_gpu(fieldgeom)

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
option(FG_BUILD_PYTHON "Build the Python module" ON)
if(FG_BUILD_PYTHON)
  add_subdirectory(python)
endif()

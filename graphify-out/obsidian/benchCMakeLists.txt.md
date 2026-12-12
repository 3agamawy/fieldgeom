---
source_file: "bench/CMakeLists.txt"
type: "document"
community: "Community 355"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_355
---

# bench/CMakeLists.txt

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/CMakeLists.txt](vscode://file/C:/Users/3agamawy/fieldgeom/bench/CMakeLists.txt) · 83 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-10 · `7d8a50b7c` · bench: fg_face_work counts the work of a drawing by kind of face; open question A11
- 2026-12-09 · `12e58a19c` · bench: fg_census loads many files through one engine
- 2026-12-09 · `2bbc8dd9c` · bench: fg_draw_check, a drawing as the viewer makes it and where its points went
- 2026-12-08 · `2e9e35cc4` · bench: the freeform trial as it passed, and its result
- 2026-12-08 · `3dae35261` · Exact distances at edges from a design's formula, and a map of which shapes matter where
- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once
- 2026-12-07 · `a3f72ff5c` · Bench: fieldgeom against Open CASCADE and CadQuery
- 2026-12-07 · `986ce8b68` · bench: fg_speed_check, the graphics card against all cores at the same error
- 2026-12-05 · `29f2f83ea` · bench: time per answer for the bracket and the assembly
- and 1 earlier

Opening comment:

```cmake
# The harness is a library so that it can be unit tested (tests/bench_harness_test.cpp).
```

> [!abstract]- Full source (83 lines)
> ```cmake
> # The harness is a library so that it can be unit tested (tests/bench_harness_test.cpp).
> add_library(fg_bench_harness STATIC harness.cpp)
> target_include_directories(fg_bench_harness PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
> target_link_libraries(fg_bench_harness PUBLIC fieldgeom::fieldgeom)
> target_compile_definitions(
>   fg_bench_harness
>   PRIVATE FG_BENCH_COMPILER="${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}"
>           FG_BENCH_BUILD_TYPE="${CMAKE_BUILD_TYPE}")
> fg_set_compiler_flags(fg_bench_harness)
>
> add_executable(fg_bench main.cpp)
> target_link_libraries(fg_bench PRIVATE fg_bench_harness)
> target_compile_definitions(fg_bench PRIVATE FG_BENCH_DATA_DIR="${PROJECT_SOURCE_DIR}/tests/data")
> fg_set_compiler_flags(fg_bench)
>
> # The graphics card speed check. Takes its files on the command line.
> add_executable(fg_speed_check speed_check.cpp)
> target_link_libraries(fg_speed_check PRIVATE fieldgeom::fieldgeom)
> fg_set_compiler_flags(fg_speed_check)
>
> # A drawing as the viewer makes it: where its points were answered, and its time (plans/P6.md).
> add_executable(fg_draw_check draw_check.cpp)
> target_link_libraries(fg_draw_check PRIVATE fieldgeom::fieldgeom)
> fg_set_compiler_flags(fg_draw_check)
>
> # One engine over many files: load times, what each solid could not answer, and the entity kinds
> # (plans/P6.md, items 4 and 5).
> add_executable(fg_census census.cpp)
> target_link_libraries(fg_census PRIVATE fieldgeom::fieldgeom)
> fg_set_compiler_flags(fg_census)
>
> # Our half of the comparison with Open CASCADE (tools/race.py).
> add_executable(fg_engine_race engine_race.cpp)
> target_link_libraries(fg_engine_race PRIVATE fieldgeom::fieldgeom)
> fg_set_compiler_flags(fg_engine_race)
>
> # Designs on the graphics card by their formulas alone, next to their tables and bricks.
> add_executable(fg_design_speed design_speed.cpp)
> target_link_libraries(fg_design_speed PRIVATE fieldgeom::fieldgeom)
> fg_set_compiler_flags(fg_design_speed)
>
> # Where the formula of a design is not exact.
> add_executable(fg_formula_gaps formula_gaps.cpp)
> target_link_libraries(fg_formula_gaps PRIVATE fieldgeom::fieldgeom)
> fg_set_compiler_flags(fg_formula_gaps)
>
> # The harness itself is tested: with a filter that matches nothing it must still write a valid
> # document with an empty result list.
> add_test(
>   NAME bench.empty_harness
>   COMMAND
>     ${CMAKE_COMMAND} -DFG_BENCH=$<TARGET_FILE:fg_bench>
>     -DFG_OUT=${CMAKE_CURRENT_BINARY_DIR}/empty_harness.json -P
>     ${CMAKE_CURRENT_SOURCE_DIR}/check_empty_harness.cmake)
> set_tests_properties(bench.empty_harness PROPERTIES LABELS unit)
>
> # The trial of docs/specs/FREEFORM_GPU.md. Built only when it is asked for by name.
> if(FG_CUDA_ROOT AND FG_NVCC AND MSVC AND NOT CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
>   set(trial "${CMAKE_CURRENT_BINARY_DIR}/freeform_trial.cu.obj")
>   add_custom_command(
>     OUTPUT "${trial}"
>     COMMAND
>       "${FG_NVCC}" -c -std=c++20 -arch=${FG_CUDA_ARCH} -O3 -fmad=false -ftz=false -prec-div=true
>       -prec-sqrt=true -Xcompiler "/MD,/EHsc,/O2,/fp:precise,/utf-8,/DNOMINMAX" -I
>       "${PROJECT_SOURCE_DIR}/include" -o "${trial}" "${CMAKE_CURRENT_SOURCE_DIR}/freeform_trial.cu"
>     DEPENDS freeform_trial.cu freeform_trial.h
>     COMMENT "Building the freeform trial"
>     VERBATIM)
>   add_executable(fg_freeform_trial EXCLUDE_FROM_ALL freeform_trial.cpp "${trial}")
>   set_source_files_properties("${trial}" PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
>   target_link_libraries(fg_freeform_trial PRIVATE fieldgeom::fieldgeom)
>   fg_set_compiler_flags(fg_freeform_trial)
> endif()
>
> # Where the work of a drawing goes, by kind of face.
> add_executable(fg_face_work face_work.cpp)
> target_link_libraries(fg_face_work PRIVATE fieldgeom::fieldgeom)
> fg_set_compiler_flags(fg_face_work)
>
> # The three ways to a picture, side by side on the same parts (docs/specs/PHASE_1_5.md, #8).
> add_executable(fg_surface_paths surface_paths.cpp)
> target_link_libraries(fg_surface_paths PRIVATE fieldgeom::fieldgeom)
> fg_set_compiler_flags(fg_surface_paths)
> ```
<!-- context:end -->

## Connections
- [[CMakeLists.txt]] - `references` [EXTRACTED]
- [[Test bench.empty_harness with a filter that matches nothing the harness still writes a valid document]] - `references` [EXTRACTED]
- [[The benchmark harness is a library so that it can be unit tested]] - `references` [EXTRACTED]
- [[The harness records the compiler and the build type with every run]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_355
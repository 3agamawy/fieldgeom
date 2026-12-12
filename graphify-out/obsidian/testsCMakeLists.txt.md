---
source_file: "tests/CMakeLists.txt"
type: "document"
community: "Community 80"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_80
---

# tests/CMakeLists.txt

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/CMakeLists.txt](vscode://file/C:/Users/3agamawy/fieldgeom/tests/CMakeLists.txt) · 130 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time
- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-08 · `c645b8dea` · service: the engine behind a local web interface, with jobs, probes and comparisons
- 2026-12-08 · `0845ddc94` · io: read STL scans, text and binary
- 2026-12-08 · `6461e93ee` · query: ray_cast, marching by the proven lower bound
- 2026-12-08 · `835fad907` · Reader: solids that touch themselves, corners written twice and loops written the wrong way round
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- and 28 earlier

Opening comment:

```cmake
# GoogleTest is fetched at configure time and pinned by archive hash. Nothing is copied into the
# repository. See docs/DECISIONS.md, T3 and T9.
```

> [!abstract]- Full source (130 lines)
> ```cmake
> # GoogleTest is fetched at configure time and pinned by archive hash. Nothing is copied into the
> # repository. See docs/DECISIONS.md, T3 and T9.
> include(FetchContent)
> set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
> set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
> set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
> FetchContent_Declare(
>   googletest
>   URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.tar.gz
>   URL_HASH SHA256=6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5
>   DOWNLOAD_EXTRACT_TIMESTAMP FALSE)
> FetchContent_MakeAvailable(googletest)
>
> add_executable(
>   fg_tests
>   smoke_test.cpp
>   core_test.cpp
>   interval_test.cpp
>   prim_test.cpp
>   graph_test.cpp
>   compile_test.cpp
>   eval_test.cpp
>   kernel_test.cpp
>   bezier_test.cpp
>   face_set_test.cpp
>   curve_edges_test.cpp
>   boundary_test.cpp
>   bricks_test.cpp
>   solid_leaf_test.cpp
>   assembly_test.cpp
>   part21_test.cpp
>   patch_test.cpp
>   reader_test.cpp
>   reader_fuzz_test.cpp
>   real_files_test.cpp
>   spline_test.cpp
>   stl_test.cpp
>   api_test.cpp
>   determinism_test.cpp
>   ray_test.cpp
>   report_test.cpp
>   service_test.cpp
>   shape_fingerprint_test.cpp
>   shape_test.cpp
>   shell_test.cpp
>   feature_test.cpp
>   fingerprint_test.cpp
>   mesh_test.cpp
>   patch_id_test.cpp
>   far_from_origin_test.cpp
>   interval_math_test.cpp
>   seam_free_test.cpp
>   shape_v1_test.cpp
>   field_apart_test.cpp
>   surface_golden_test.cpp
>   view_test.cpp
>   curvature_test.cpp
>   export_test.cpp
>   scan_test.cpp
>   dfm_test.cpp
>   recognise_test.cpp
>   edit_test.cpp
>   oracle_test.cpp
>   sweep_test.cpp
>   stock_test.cpp
>   frames_test.cpp
>   budget_test.cpp
>   cli_test.cpp)
> target_link_libraries(fg_tests PRIVATE fieldgeom::fieldgeom fg_cli fg_service_lib GTest::gtest_main)
> target_include_directories(fg_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/data ${PROJECT_SOURCE_DIR}/src/brep)
> target_compile_definitions(
>   fg_tests
>   PRIVATE FG_EXPECTED_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
>           FG_EXPECTED_VERSION_MINOR=${PROJECT_VERSION_MINOR}
>           FG_EXPECTED_VERSION_PATCH=${PROJECT_VERSION_PATCH}
>           FG_EXPECTED_VERSION_STRING="${PROJECT_VERSION}"
>           FG_SAMPLES_DIR="${PROJECT_SOURCE_DIR}/samples"
>           FG_TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")
> fg_set_compiler_flags(fg_tests)
> if(TARGET fg_bench_harness)
>   target_sources(fg_tests PRIVATE bench_harness_test.cpp)
>   target_link_libraries(fg_tests PRIVATE fg_bench_harness)
> endif()
>
> # Module layering: which module may include which (docs/ARCHITECTURE.md, section 2).
> add_test(NAME layering COMMAND ${CMAKE_COMMAND} -DFG_ROOT=${PROJECT_SOURCE_DIR} -P
>                                ${PROJECT_SOURCE_DIR}/tools/check_layering.cmake)
> set_tests_properties(layering PROPERTIES LABELS unit)
> # The check can fail: a tree with a planted fault is refused, and for the reason planted.
> add_test(NAME layering.sees_rounding
>          COMMAND ${CMAKE_COMMAND} -DFG_ROOT=${CMAKE_CURRENT_SOURCE_DIR}/data/layering/rounding -P
>                  ${PROJECT_SOURCE_DIR}/tools/check_layering.cmake)
> set_tests_properties(
>   layering.sees_rounding PROPERTIES LABELS unit PASS_REGULAR_EXPRESSION
>                                     "planted.cpp:[ \r\n]+rounds outside fieldgeom/core/interval_math.h")
> # Step #4: a module that answers a point asks for no angle. Step #6: no geometry module includes
> # `process` or `motion`, and none holds one of their terms. The first Linux run: the engine does
> # not call the C library's length of (x, y).
> foreach(case "angles:asks for an angle where a point is answered"
>              "process:module 'eval' must not include module 'process'"
>              "terms:module 'eval' holds a term of process or motion"
>              "length:calls the library's hypot")
>   string(REPLACE ":" ";" case "${case}")
>   list(GET case 0 fault)
>   list(GET case 1 said)
>   string(REPLACE " " "[ \r\n]+" said "${said}")  # a long message is wrapped
>   add_test(NAME layering.sees_${fault}
>            COMMAND ${CMAKE_COMMAND} -DFG_ROOT=${CMAKE_CURRENT_SOURCE_DIR}/data/layering/${fault} -P
>                    ${PROJECT_SOURCE_DIR}/tools/check_layering.cmake)
>   set_tests_properties(layering.sees_${fault} PROPERTIES LABELS unit PASS_REGULAR_EXPRESSION
>                                                          "planted.cpp:[ \r\n]+${said}")
> endforeach()
>
> # The tool itself, as a user starts it: what `fg inspect --json` prints is the stored report,
> # byte for byte, and its exit code says whether the model has errors.
> foreach(case "box:0" "assembly_nauo:0" "box_bspline:0" "box_missing_face:2")
>   string(REPLACE ":" ";" case "${case}")
>   list(GET case 0 model)
>   list(GET case 1 code)
>   add_test(
>     NAME fg_inspect_${model}
>     COMMAND
>       ${CMAKE_COMMAND} -DFG=$<TARGET_FILE:fg> -DMODEL=${CMAKE_CURRENT_SOURCE_DIR}/data/step/${model}.stp
>       -DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/data/step/reports/${model}.stp.json -DCODE=${code} -P
>       ${PROJECT_SOURCE_DIR}/tools/check_inspect.cmake)
>   set_tests_properties(fg_inspect_${model} PROPERTIES LABELS unit)
> endforeach()
>
> include(GoogleTest)
> gtest_discover_tests(fg_tests PROPERTIES LABELS unit DISCOVERY_TIMEOUT 60)
> ```
<!-- context:end -->

## Connections
- [[CMakeLists.txt]] - `references` [EXTRACTED]
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - `references` [EXTRACTED]
- [[GoogleTest cases are discovered by CTest and labelled unit]] - `references` [EXTRACTED]
- [[Test layering which module may include which]] - `references` [EXTRACTED]
- [[The tests are told where samples and the test data live]] - `references` [EXTRACTED]
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - `references` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_80
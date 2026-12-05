---
source_file: "tests/CMakeLists.txt"
type: "document"
community: "GoogleTest and Dependencies"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/GoogleTest_and_Dependencies
---

# tests/CMakeLists.txt

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/CMakeLists.txt](vscode://file/C:/Users/3agamawy/fieldgeom/tests/CMakeLists.txt) · 63 lines

Recent commits:

- 2026-12-03 · `1f4a21e` · P1: inspection report, engine facade, fg inspect and fg view
- 2026-12-03 · `2e072c1` · P1: B-spline edge curves read as data, edges as polylines, extents
- 2026-12-03 · `02b021f` · P1: 10,000 corrupted copies through the whole reader, and the crash they found
- 2026-12-03 · `120dcd9` · P1: reader test against the generated STEP files
- 2026-12-03 · `1041823` · P1: exchange-file test on the real sample files
- 2026-12-03 · `a617feb` · P1.2: exchange-file parser
- 2026-12-03 · `d081c52` · P1.1: core types, B-rep data model, byte sources
- 2026-12-03 · `f643d8e` · Build M0: CMake skeleton, test runner and empty benchmark harness

Opening comment:

```cmake
# GoogleTest is fetched at configure time and pinned by archive hash. Nothing is copied into the
# repository. See docs/DECISIONS.md, T3 and T9.
```

> [!abstract]- Full source (63 lines)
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
>   part21_test.cpp
>   reader_test.cpp
>   reader_fuzz_test.cpp
>   real_files_test.cpp
>   spline_test.cpp
>   api_test.cpp
>   report_test.cpp
>   cli_test.cpp)
> target_link_libraries(fg_tests PRIVATE fieldgeom::fieldgeom fg_cli GTest::gtest_main)
> target_include_directories(fg_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/data)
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
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report and CLI tests]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/GoogleTest_and_Dependencies
---
type: community
members: 36
---

# Reader and CLI Tests

**Members:** 36 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 13
- [[specsP1|docs/specs/P1.md]]: 9
- [[reportsP1|docs/reports/P1.md]]: 2
- [[README|README.md]]: 1
- [[cli.cpp|apps/fg/cli.cpp]]: 1
- [[cli.h|apps/fg/cli.h]]: 1
- [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]]: 1
- [[reader.h|include/fieldgeom/step/reader.h]]: 1
- [[testsCMakeLists.txt|tests/CMakeLists.txt]]: 1
- [[api_test.cpp|tests/api_test.cpp]]: 1
- [[cli_test.cpp|tests/cli_test.cpp]]: 1
- [[reader_fuzz_test.cpp|tests/reader_fuzz_test.cpp]]: 1
- [[reader_test.cpp|tests/reader_test.cpp]]: 1
- [[report_test.cpp|tests/report_test.cpp]]: 1
- [[smoke_test.cpp|tests/smoke_test.cpp]]: 1
<!-- context:end -->

## Members
- [[10,000 corrupted copies no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s]] - concept - docs/reports/P1.md
- [[Measured in December 2026 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings]] - concept - README.md
- [[P1 criterion 10 determinism across runs, thread counts and compilers]] - concept - docs/specs/P1.md
- [[P1 criterion 1 exchange-file parsing]] - concept - docs/specs/P1.md
- [[P1 criterion 2 damaged input (10,000 randomly corrupted copies, no crash and no hang)]] - concept - docs/specs/P1.md
- [[P1 criterion 3 geometry within one unit in the last place]] - concept - docs/specs/P1.md
- [[P1 criterion 4 units (the mm, inch and metre models agree)]] - concept - docs/specs/P1.md
- [[P1 criterion 5 topology checks (closed, oriented, genus; damaged models report their defect)]] - concept - docs/specs/P1.md
- [[P1 criterion 6 assemblies (tree and transforms, both mechanisms)]] - concept - docs/specs/P1.md
- [[P1 criterion 9 fg inspect --json equals the stored report]] - concept - docs/specs/P1.md
- [[P1 pass criteria (twelve checks)]] - concept - docs/specs/P1.md
- [[P1 pass criteria results all twelve pass (184 of 184 tests on each compiler)]] - concept - docs/reports/P1.md
- [[P1 tests by module]] - concept - docs/specs/TEST_PLAN.md
- [[api_test.cpp]] - code - tests/api_test.cpp
- [[array_3]] - concept
- [[cctype]] - concept
- [[chrono]] - concept
- [[cli.cpp]] - code - apps/fg/cli.cpp
- [[cli.h]] - code - apps/fg/cli.h
- [[cli_test.cpp]] - code - tests/cli_test.cpp
- [[cstdlib]] - concept
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report and CLI tests]] - concept - tests/CMakeLists.txt
- [[filesystem]] - concept
- [[fstream]] - concept
- [[future]] - concept
- [[gtest]] - concept
- [[map_3]] - concept
- [[memory]] - concept
- [[reader.h]] - code - include/fieldgeom/step/reader.h
- [[reader_fuzz_test.cpp]] - code - tests/reader_fuzz_test.cpp
- [[reader_test.cpp]] - code - tests/reader_test.cpp
- [[report_test.cpp]] - code - tests/report_test.cpp
- [[set]] - concept
- [[smoke_test.cpp]] - code - tests/smoke_test.cpp
- [[sstream]] - concept
- [[system_error]] - concept

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Reader_and_CLI_Tests
SORT file.name ASC
```

## Connections to other communities
- 62 edges to [[_COMMUNITY_Core Headers and Tests]]
- 8 edges to [[_COMMUNITY_Python Tools and Fixtures]]
- 8 edges to [[_COMMUNITY_Expected Geometry Checks]]
- 8 edges to [[_COMMUNITY_fg Tool Build]]
- 7 edges to [[_COMMUNITY_CLI Tests]]
- 7 edges to [[_COMMUNITY_Generated-File Test Cases]]
- 6 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 4 edges to [[_COMMUNITY_Expected Face Loops]]
- 4 edges to [[_COMMUNITY_Fuzz Test]]
- 4 edges to [[_COMMUNITY_Importer Tests]]
- 4 edges to [[_COMMUNITY_Engine Import Jobs]]
- 3 edges to [[_COMMUNITY_Inspect Report Contract]]
- 3 edges to [[_COMMUNITY_API Tests]]
- 3 edges to [[_COMMUNITY_Harness JSON Output]]
- 3 edges to [[_COMMUNITY_Benchmark Build and Tests]]
- 2 edges to [[_COMMUNITY_Expected Part Data]]
- 2 edges to [[_COMMUNITY_Importer Registry Tests]]
- 2 edges to [[_COMMUNITY_Expected Geometry Data]]
- 2 edges to [[_COMMUNITY_Library Sources and Version]]
- 2 edges to [[_COMMUNITY_Reader Main Pass]]
- 2 edges to [[_COMMUNITY_Test Plan Rules]]
- 2 edges to [[_COMMUNITY_No Silent Skips]]
- 2 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 1 edge to [[_COMMUNITY_Expected Shell Data]]
- 1 edge to [[_COMMUNITY_Expected Solid Data]]
- 1 edge to [[_COMMUNITY_Expected Diagnostics]]
- 1 edge to [[_COMMUNITY_Expected Edge Data]]
- 1 edge to [[_COMMUNITY_View Index Entries]]
- 1 edge to [[_COMMUNITY_Smoke Test]]
- 1 edge to [[_COMMUNITY_Exchange-File Parser]]
- 1 edge to [[_COMMUNITY_Schema Classification]]
- 1 edge to [[_COMMUNITY_Benchmark Harness API]]
- 1 edge to [[_COMMUNITY_P1 Work Items]]
- 1 edge to [[_COMMUNITY_Build Script and M0]]
- 1 edge to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_GoogleTest and Dependencies]]

## Top bridge nodes
- [[reader_test.cpp]] - degree 57, connects to 13 communities
- [[report_test.cpp]] - degree 30, connects to 5 communities
- [[reader_fuzz_test.cpp]] - degree 23, connects to 5 communities
- [[api_test.cpp]] - degree 19, connects to 5 communities
- [[cli.cpp]] - degree 17, connects to 5 communities
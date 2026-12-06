---
type: community
members: 43
---

# Reader and CLI Tests

**Members:** 43 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 11
- [[specsP1|docs/specs/P1.md]]: 9
- [[testsCMakeLists.txt|tests/CMakeLists.txt]]: 4
- [[appsCMakeLists.txt|apps/CMakeLists.txt]]: 3
- [[fgmain.cpp|apps/fg/main.cpp]]: 2
- [[cli.cpp|apps/fg/cli.cpp]]: 1
- [[cli.h|apps/fg/cli.h]]: 1
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 1
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]]: 1
- [[tessellate.h|include/fieldgeom/brep/tessellate.h]]: 1
- [[report.h|include/fieldgeom/io/report.h]]: 1
- [[reader.h|include/fieldgeom/step/reader.h]]: 1
- [[api_test.cpp|tests/api_test.cpp]]: 1
- [[cli_test.cpp|tests/cli_test.cpp]]: 1
- [[reader_test.cpp|tests/reader_test.cpp]]: 1
- [[real_files_test.cpp|tests/real_files_test.cpp]]: 1
- [[report_test.cpp|tests/report_test.cpp]]: 1
- [[spline_test.cpp|tests/spline_test.cpp]]: 1
<!-- context:end -->

## Members
- [[Client cli (fg executable, P1)]] - concept - docs/ARCHITECTURE.md
- [[P1 criterion 10 determinism across runs, thread counts and compilers]] - concept - docs/specs/P1.md
- [[P1 criterion 12 every real file under samples loads]] - concept - docs/specs/P1.md
- [[P1 criterion 1 exchange-file parsing]] - concept - docs/specs/P1.md
- [[P1 criterion 3 geometry within one unit in the last place]] - concept - docs/specs/P1.md
- [[P1 criterion 4 units (the mm, inch and metre models agree)]] - concept - docs/specs/P1.md
- [[P1 criterion 5 topology checks (closed, oriented, genus; damaged models report their defect)]] - concept - docs/specs/P1.md
- [[P1 criterion 6 assemblies (tree and transforms, both mechanisms)]] - concept - docs/specs/P1.md
- [[P1 criterion 9 fg inspect --json equals the stored report]] - concept - docs/specs/P1.md
- [[P1 pass criteria (twelve checks)]] - concept - docs/specs/P1.md
- [[P1 tests by module]] - concept - docs/specs/TEST_PLAN.md
- [[Process P9 the public sample files are 33 NIST PMI test cases and files from the implementor forum's test rounds]] - rationale - docs/DECISIONS.md
- [[The commands of fg are a library (cli, view and the embedded page), so the tests can run them; both are clients of the facade]] - rationale - apps/CMakeLists.txt
- [[The executable fg, from main.cpp, linked to the command library]] - concept - apps/CMakeLists.txt
- [[The tests are told where samples and the test data live]] - concept - tests/CMakeLists.txt
- [[api_test.cpp]] - code - tests/api_test.cpp
- [[appsCMakeLists.txt]] - document - apps/CMakeLists.txt
- [[cctype]] - concept
- [[cli.cpp]] - code - apps/fg/cli.cpp
- [[cli.h]] - code - apps/fg/cli.h
- [[cli_test.cpp]] - code - tests/cli_test.cpp
- [[cstdio]] - concept
- [[fcntl]] - concept
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - concept - tests/CMakeLists.txt
- [[fgmain.cpp]] - code - apps/fg/main.cpp
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report and CLI tests]] - concept - tests/CMakeLists.txt
- [[filesystem]] - concept
- [[fstream]] - concept
- [[future]] - concept
- [[io]] - concept
- [[main()]] - code - apps/fg/main.cpp
- [[map_4]] - concept
- [[reader.h]] - code - include/fieldgeom/step/reader.h
- [[reader_test.cpp]] - code - tests/reader_test.cpp
- [[real_files_test.cpp]] - code - tests/real_files_test.cpp
- [[report.h]] - code - include/fieldgeom/io/report.h
- [[report_test.cpp]] - code - tests/report_test.cpp
- [[set_1]] - concept
- [[spline_test.cpp]] - code - tests/spline_test.cpp
- [[sstream]] - concept
- [[system_error]] - concept
- [[tessellate.h]] - code - include/fieldgeom/brep/tessellate.h
- [[testsCMakeLists.txt]] - document - tests/CMakeLists.txt

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Reader_and_CLI_Tests
SORT file.name ASC
```

## Connections to other communities
- 41 edges to [[_COMMUNITY_Community 60]]
- 39 edges to [[_COMMUNITY_Core Headers and Tests]]
- 9 edges to [[_COMMUNITY_Reader Test Helpers]]
- 8 edges to [[_COMMUNITY_Python Tools and Fixtures]]
- 8 edges to [[_COMMUNITY_Expected Geometry Checks]]
- 8 edges to [[_COMMUNITY_Community 57]]
- 8 edges to [[_COMMUNITY_Fuzz Test]]
- 7 edges to [[_COMMUNITY_CLI Tests]]
- 7 edges to [[_COMMUNITY_Community 55]]
- 6 edges to [[_COMMUNITY_Community 88]]
- 5 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 4 edges to [[_COMMUNITY_Expected Face Loops]]
- 4 edges to [[_COMMUNITY_Community 145]]
- 4 edges to [[_COMMUNITY_Spline and Edge Tests]]
- 4 edges to [[_COMMUNITY_Edge Tessellation]]
- 4 edges to [[_COMMUNITY_Engine Import Jobs]]
- 4 edges to [[_COMMUNITY_Format Sources and Process]]
- 3 edges to [[_COMMUNITY_Community 30]]
- 3 edges to [[_COMMUNITY_API Tests]]
- 3 edges to [[_COMMUNITY_Community 99]]
- 2 edges to [[_COMMUNITY_Community 34]]
- 2 edges to [[_COMMUNITY_Expected Part Data]]
- 2 edges to [[_COMMUNITY_Importer Registry Tests]]
- 2 edges to [[_COMMUNITY_B-spline Forms]]
- 2 edges to [[_COMMUNITY_Expected Geometry Data]]
- 2 edges to [[_COMMUNITY_Real Files Tests]]
- 2 edges to [[_COMMUNITY_Inspect Report Writer]]
- 2 edges to [[_COMMUNITY_Exchange-File Records]]
- 2 edges to [[_COMMUNITY_Community 141]]
- 2 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 2 edges to [[_COMMUNITY_Community 18]]
- 2 edges to [[_COMMUNITY_Community 148]]
- 2 edges to [[_COMMUNITY_Community 143]]
- 2 edges to [[_COMMUNITY_Community 94]]
- 1 edge to [[_COMMUNITY_Model Extent]]
- 1 edge to [[_COMMUNITY_Expected Shell Data]]
- 1 edge to [[_COMMUNITY_Expected Solid Data]]
- 1 edge to [[_COMMUNITY_Community 107]]
- 1 edge to [[_COMMUNITY_Expected Edge Data]]
- 1 edge to [[_COMMUNITY_View Index Entries]]
- 1 edge to [[_COMMUNITY_Diagnostics Test Helpers]]
- 1 edge to [[_COMMUNITY_Community 40]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Community 45]]
- 1 edge to [[_COMMUNITY_Geometry Reader]]
- 1 edge to [[_COMMUNITY_Community 10]]
- 1 edge to [[_COMMUNITY_Community 133]]
- 1 edge to [[_COMMUNITY_Community 101]]
- 1 edge to [[_COMMUNITY_Community 35]]
- 1 edge to [[_COMMUNITY_Brief, Phases and Plan]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Community 147]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]

## Top bridge nodes
- [[reader_test.cpp]] - degree 57, connects to 14 communities
- [[spline_test.cpp]] - degree 41, connects to 9 communities
- [[cstdio]] - degree 12, connects to 9 communities
- [[api_test.cpp]] - degree 19, connects to 6 communities
- [[P1 pass criteria (twelve checks)]] - degree 15, connects to 6 communities
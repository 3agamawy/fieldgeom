---
type: community
members: 24
---

# Reader and CLI Tests

**Members:** 24 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[specsP1|docs/specs/P1.md]]: 9
- names from outside the repository: 6
- [[appsCMakeLists.txt|apps/CMakeLists.txt]]: 1
- [[cli.cpp|apps/fg/cli.cpp]]: 1
- [[cli.h|apps/fg/cli.h]]: 1
- [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]]: 1
- [[reader.h|include/fieldgeom/step/reader.h]]: 1
- [[testsCMakeLists.txt|tests/CMakeLists.txt]]: 1
- [[cli_test.cpp|tests/cli_test.cpp]]: 1
- [[reader_test.cpp|tests/reader_test.cpp]]: 1
- [[report_test.cpp|tests/report_test.cpp]]: 1
<!-- context:end -->

## Members
- [[P1 criterion 10 determinism across runs, thread counts and compilers]] - concept - docs/specs/P1.md
- [[P1 criterion 1 exchange-file parsing]] - concept - docs/specs/P1.md
- [[P1 criterion 3 geometry within one unit in the last place]] - concept - docs/specs/P1.md
- [[P1 criterion 4 units (the mm, inch and metre models agree)]] - concept - docs/specs/P1.md
- [[P1 criterion 5 topology checks (closed, oriented, genus; damaged models report their defect)]] - concept - docs/specs/P1.md
- [[P1 criterion 6 assemblies (tree and transforms, both mechanisms)]] - concept - docs/specs/P1.md
- [[P1 criterion 8 the measured tolerance equals the constructed displacement]] - concept - docs/specs/P1.md
- [[P1 criterion 9 fg inspect --json equals the stored report]] - concept - docs/specs/P1.md
- [[P1 pass criteria (twelve checks)]] - concept - docs/specs/P1.md
- [[P1 tests by module]] - concept - docs/specs/TEST_PLAN.md
- [[The commands of fg are a library (cli, view and the embedded page), so the tests can run them; both are clients of the facade]] - rationale - apps/CMakeLists.txt
- [[cli.cpp]] - code - apps/fg/cli.cpp
- [[cli.h]] - code - apps/fg/cli.h
- [[cli_test.cpp]] - code - tests/cli_test.cpp
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report and CLI tests]] - concept - tests/CMakeLists.txt
- [[filesystem]] - concept
- [[fstream]] - concept
- [[map_4]] - concept
- [[reader.h]] - code - include/fieldgeom/step/reader.h
- [[reader_test.cpp]] - code - tests/reader_test.cpp
- [[report_test.cpp]] - code - tests/report_test.cpp
- [[set]] - concept
- [[sstream]] - concept
- [[system_error]] - concept

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Reader_and_CLI_Tests
SORT file.name ASC
```

## Connections to other communities
- 36 edges to [[_COMMUNITY_Core Headers and Tests]]
- 13 edges to [[_COMMUNITY_Community 60]]
- 9 edges to [[_COMMUNITY_Community 55]]
- 8 edges to [[_COMMUNITY_Python Tools and Fixtures]]
- 8 edges to [[_COMMUNITY_Expected Geometry Checks]]
- 7 edges to [[_COMMUNITY_CLI Tests]]
- 7 edges to [[_COMMUNITY_Community 120]]
- 6 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 6 edges to [[_COMMUNITY_Fuzz Test]]
- 3 edges to [[_COMMUNITY_Expected Face Loops]]
- 3 edges to [[_COMMUNITY_Community 18]]
- 2 edges to [[_COMMUNITY_Expected Part Data]]
- 2 edges to [[_COMMUNITY_Community 107]]
- 2 edges to [[_COMMUNITY_Expected Geometry Data]]
- 2 edges to [[_COMMUNITY_Inspect Report Contract]]
- 2 edges to [[_COMMUNITY_Library Sources and Version]]
- 2 edges to [[_COMMUNITY_Community 16]]
- 2 edges to [[_COMMUNITY_Benchmark Harness API]]
- 1 edge to [[_COMMUNITY_Expected Shell Data]]
- 1 edge to [[_COMMUNITY_Expected Solid Data]]
- 1 edge to [[_COMMUNITY_Expected Edge Data]]
- 1 edge to [[_COMMUNITY_View Index Entries]]
- 1 edge to [[_COMMUNITY_B-rep Topology Types]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Community 103]]
- 1 edge to [[_COMMUNITY_Community 132]]
- 1 edge to [[_COMMUNITY_Community 101]]
- 1 edge to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 1 edge to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_Build Script and M0]]
- 1 edge to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Community 94]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]

## Top bridge nodes
- [[reader_test.cpp]] - degree 57, connects to 15 communities
- [[report_test.cpp]] - degree 30, connects to 6 communities
- [[P1 pass criteria (twelve checks)]] - degree 15, connects to 6 communities
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report and CLI tests]] - degree 11, connects to 6 communities
- [[cli.cpp]] - degree 17, connects to 4 communities
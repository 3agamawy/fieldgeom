---
type: community
members: 71
---

# Community 256

**Members:** 71 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[10,000 corrupted copies no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s]] - concept - docs/reports/P1.md
- [[Case_3]] - code - tests/oracle_test.cpp
- [[Criterion 23 passes the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused]] - concept - docs/reports/P2.md
- [[Determinism]] - code
- [[F14 determinism is checked against stored digests, written by one compiler and checked by both]] - rationale - docs/DECISIONS.md
- [[H2 a number is written in the shortest form that reads back to the same float64, and minus zero as -0]] - rationale - docs/DECISIONS.md
- [[H8 the shape file has no checksum; a changed digit gives another valid shape]] - rationale - docs/DECISIONS.md
- [[Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one]] - concept - docs/reports/P2.md
- [[OutsideCheck]] - code
- [[P1 criterion 10 determinism across runs, thread counts and compilers]] - concept - docs/specs/P1.md
- [[P1 criterion 1 exchange-file parsing]] - concept - docs/specs/P1.md
- [[P1 criterion 2 damaged input (10,000 randomly corrupted copies, no crash and no hang)]] - concept - docs/specs/P1.md
- [[P1 criterion 3 geometry within one unit in the last place]] - concept - docs/specs/P1.md
- [[P1 criterion 4 units (the mm, inch and metre models agree)]] - concept - docs/specs/P1.md
- [[P1 criterion 5 topology checks (closed, oriented, genus; damaged models report their defect)]] - concept - docs/specs/P1.md
- [[P1 criterion 6 assemblies (tree and transforms, both mechanisms)]] - concept - docs/specs/P1.md
- [[P1 criterion 8 the measured tolerance equals the constructed displacement]] - concept - docs/specs/P1.md
- [[P1 criterion 9 fg inspect --json equals the stored report]] - concept - docs/specs/P1.md
- [[P1 pass criteria (twelve checks)]] - concept - docs/specs/P1.md
- [[P1 tests by module]] - concept - docs/specs/TEST_PLAN.md
- [[P2 criterion 23 a saved shape reads back as the same shape]] - concept - docs/specs/P2.md
- [[Sha256Sha256()]] - code - src/core/sha256.cpp
- [[TEST()_16]] - code - tests/determinism_test.cpp
- [[TEST()_17]] - code - tests/oracle_test.cpp
- [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]] - rationale - apps/CMakeLists.txt
- [[The executable fg, from main.cpp, linked to the command library]] - concept - apps/CMakeLists.txt
- [[TheFieldIsTheSameBitsOnEveryRunWithAnyThreadsAndFromBothCompilers]] - code
- [[TheStoredShapeFilesAreThePartsBuiltHere]] - code
- [[Trying it fg inspect and fg view on a generated test model; exit codes 0, 2 and 1]] - concept - README.md
- [[VolumesAgreeWithSolidCraftsWithinFourStandardErrors]] - code
- [[api_test.cpp]] - code - tests/api_test.cpp
- [[appsCMakeLists.txt]] - document - apps/CMakeLists.txt
- [[bit]] - concept
- [[cctype]] - concept
- [[cli.h]] - code - apps/fg/cli.h
- [[cli_test.cpp]] - code - tests/cli_test.cpp
- [[cstdio]] - concept
- [[cstdlib]] - concept
- [[determinism_test.cpp]] - code - tests/determinism_test.cpp
- [[expected_models.inc]] - code - tests/data/step/expected_models.inc
- [[fcntl]] - concept
- [[fgmain.cpp]] - code - apps/fg/main.cpp
- [[fgmodel.cpp]] - code - apps/fg/model.cpp
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - concept - tests/CMakeLists.txt
- [[file_of()]] - code - tests/oracle_test.cpp
- [[filesystem]] - concept
- [[fstream]] - concept
- [[future]] - concept
- [[hi_11]] - code - tests/oracle_test.cpp
- [[id_11]] - code - tests/oracle_test.cpp
- [[io]] - concept
- [[job.h]] - code - include/fieldgeom/core/job.h
- [[json_value.h]] - code - include/fieldgeom/core/json_value.h
- [[lo_12]] - code - tests/oracle_test.cpp
- [[main()_9]] - code - apps/fg/main.cpp
- [[oracle_test.cpp]] - code - tests/oracle_test.cpp
- [[part21_test.cpp]] - code - tests/part21_test.cpp
- [[path_1]] - code
- [[read_file()_4]] - code - tests/oracle_test.cpp
- [[reader.h]] - code - include/fieldgeom/step/reader.h
- [[reader_fuzz_test.cpp]] - code - tests/reader_fuzz_test.cpp
- [[reader_test.cpp]] - code - tests/reader_test.cpp
- [[report_test.cpp]] - code - tests/report_test.cpp
- [[sha256.cpp]] - code - src/core/sha256.cpp
- [[shape_test.cpp]] - code - tests/shape_test.cpp
- [[simulate.cpp]] - code - apps/fg/simulate.cpp
- [[spline_test.cpp]] - code - tests/spline_test.cpp
- [[sstream]] - concept
- [[string_62]] - code
- [[update_wanted()_1]] - code - tests/determinism_test.cpp
- [[volume]] - code - tests/oracle_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_256
SORT file.name ASC
```

## Connections to other communities
- 90 edges to [[_COMMUNITY_Community 225]]
- 60 edges to [[_COMMUNITY_Community 92]]
- 29 edges to [[_COMMUNITY_Community 38]]
- 19 edges to [[_COMMUNITY_Community 87]]
- 14 edges to [[_COMMUNITY_Community 201]]
- 12 edges to [[_COMMUNITY_Community 97]]
- 11 edges to [[_COMMUNITY_Community 59]]
- 9 edges to [[_COMMUNITY_Community 102]]
- 9 edges to [[_COMMUNITY_Community 70]]
- 8 edges to [[_COMMUNITY_Community 108]]
- 8 edges to [[_COMMUNITY_Community 124]]
- 8 edges to [[_COMMUNITY_Community 138]]
- 8 edges to [[_COMMUNITY_Community 58]]
- 6 edges to [[_COMMUNITY_Community 78]]
- 6 edges to [[_COMMUNITY_Community 128]]
- 6 edges to [[_COMMUNITY_Community 234]]
- 6 edges to [[_COMMUNITY_Community 3]]
- 5 edges to [[_COMMUNITY_Community 289]]
- 5 edges to [[_COMMUNITY_Community 169]]
- 5 edges to [[_COMMUNITY_Community 251]]
- 4 edges to [[_COMMUNITY_Community 125]]
- 4 edges to [[_COMMUNITY_Community 196]]
- 4 edges to [[_COMMUNITY_Community 150]]
- 4 edges to [[_COMMUNITY_Community 311]]
- 4 edges to [[_COMMUNITY_Community 294]]
- 4 edges to [[_COMMUNITY_Community 35]]
- 4 edges to [[_COMMUNITY_Diagnostic Severity]]
- 4 edges to [[_COMMUNITY_Community 31]]
- 4 edges to [[_COMMUNITY_Community 228]]
- 3 edges to [[_COMMUNITY_Community 193]]
- 3 edges to [[_COMMUNITY_Community 127]]
- 3 edges to [[_COMMUNITY_Community 236]]
- 3 edges to [[_COMMUNITY_Community 88]]
- 3 edges to [[_COMMUNITY_Community 84]]
- 2 edges to [[_COMMUNITY_Community 293]]
- 2 edges to [[_COMMUNITY_Community 126]]
- 2 edges to [[_COMMUNITY_Community 262]]
- 2 edges to [[_COMMUNITY_Community 139]]
- 2 edges to [[_COMMUNITY_Community 53]]
- 2 edges to [[_COMMUNITY_Community 10]]
- 2 edges to [[_COMMUNITY_Community 151]]
- 2 edges to [[_COMMUNITY_Community 16]]
- 2 edges to [[_COMMUNITY_Community 272]]
- 2 edges to [[_COMMUNITY_Community 37]]
- 2 edges to [[_COMMUNITY_Community 173]]
- 1 edge to [[_COMMUNITY_Community 137]]
- 1 edge to [[_COMMUNITY_Community 279]]
- 1 edge to [[_COMMUNITY_Community 134]]
- 1 edge to [[_COMMUNITY_Community 172]]
- 1 edge to [[_COMMUNITY_Community 295]]
- 1 edge to [[_COMMUNITY_Community 300]]
- 1 edge to [[_COMMUNITY_Community 237]]
- 1 edge to [[_COMMUNITY_Community 165]]
- 1 edge to [[_COMMUNITY_Community 15]]
- 1 edge to [[_COMMUNITY_Community 312]]
- 1 edge to [[_COMMUNITY_Community 94]]
- 1 edge to [[_COMMUNITY_Community 50]]
- 1 edge to [[_COMMUNITY_Community 149]]
- 1 edge to [[_COMMUNITY_Community 330]]
- 1 edge to [[_COMMUNITY_Community 258]]
- 1 edge to [[_COMMUNITY_Community 22]]
- 1 edge to [[_COMMUNITY_Community 167]]
- 1 edge to [[_COMMUNITY_Community 163]]
- 1 edge to [[_COMMUNITY_Community 74]]
- 1 edge to [[_COMMUNITY_Community 204]]
- 1 edge to [[_COMMUNITY_Community 33]]
- 1 edge to [[_COMMUNITY_Community 36]]

## Top bridge nodes
- [[reader_test.cpp]] - degree 64, connects to 16 communities
- [[cstdio]] - degree 28, connects to 16 communities
- [[cli_test.cpp]] - degree 39, connects to 9 communities
- [[job.h]] - degree 22, connects to 9 communities
- [[cstdlib]] - degree 19, connects to 9 communities
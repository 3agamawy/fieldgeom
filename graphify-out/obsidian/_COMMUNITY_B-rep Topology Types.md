---
type: community
members: 49
---

# B-rep Topology Types

**Members:** 49 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[face_set.cpp|src/brep/face_set.cpp]]: 29
- [[vec.h|include/fieldgeom/core/vec.h]]: 6
- names from outside the repository: 4
- [[face_set.h|include/fieldgeom/brep/face_set.h]]: 3
- [[interval.h|include/fieldgeom/core/interval.h]]: 1
- [[ivec.h|include/fieldgeom/core/ivec.h]]: 1
- [[vec.cpp|src/core/vec.cpp]]: 1
- [[query.cpp|src/query/query.cpp]]: 1
<!-- context:end -->

## Members
- [[10,000 corrupted copies no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s]] - concept - docs/reports/P1.md
- [[A7 a closed shell that is not the boundary of a solid (faces cross or overlap) is still answered as certified a known gap, found in three files of the BenchCAD edit set]] - concept - docs/OPEN_QUESTIONS.md
- [[F17 the test on real files reads at most 100 files of each top folder in the quick run and all of them in the full run; a file where the two signs disagree gives one failure with its count]] - rationale - docs/DECISIONS.md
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
- [[P2 criterion 22 on real files the normal rule agrees with ray parity]] - concept - docs/specs/P2.md
- [[Real files (criterion 22) 0 disagreements between the sign and the ray count]] - concept - docs/reports/P2.md
- [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]] - rationale - apps/CMakeLists.txt
- [[atomic_2]] - concept
- [[brepcheck.h]] - code - include/fieldgeom/brep/check.h
- [[brep_support.h]] - code - tests/brep_support.h
- [[cctype]] - concept
- [[cli.cpp]] - code - apps/fg/cli.cpp
- [[cli.h]] - code - apps/fg/cli.h
- [[cli_test.cpp]] - code - tests/cli_test.cpp
- [[cstdio]] - concept
- [[cstdlib]] - concept
- [[engine.cpp]] - code - src/api/engine.cpp
- [[exception]] - concept
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - concept - tests/CMakeLists.txt
- [[filesystem]] - concept
- [[fstream]] - concept
- [[importer.h]] - code - include/fieldgeom/io/importer.h
- [[job.h]] - code - include/fieldgeom/core/job.h
- [[map_5]] - concept
- [[mutex_2]] - concept
- [[oracle_test.cpp]] - code - tests/oracle_test.cpp
- [[reader.h]] - code - include/fieldgeom/step/reader.h
- [[reader_fuzz_test.cpp]] - code - tests/reader_fuzz_test.cpp
- [[reader_test.cpp]] - code - tests/reader_test.cpp
- [[real_files_test.cpp]] - code - tests/real_files_test.cpp
- [[report.h]] - code - include/fieldgeom/io/report.h
- [[report_test.cpp]] - code - tests/report_test.cpp
- [[spline_test.cpp]] - code - tests/spline_test.cpp
- [[sstream]] - concept
- [[system_error]] - concept
- [[tessellate.h]] - code - include/fieldgeom/brep/tessellate.h
- [[thread_2]] - concept
- [[view.cpp]] - code - apps/fg/view.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/B-rep_Topology_Types
SORT file.name ASC
```

## Connections to other communities
- 64 edges to [[_COMMUNITY_Community 30]]
- 45 edges to [[_COMMUNITY_Community 56]]
- 33 edges to [[_COMMUNITY_Community 102]]
- 18 edges to [[_COMMUNITY_Community 115]]
- 15 edges to [[_COMMUNITY_Community 13]]
- 13 edges to [[_COMMUNITY_Community 54]]
- 13 edges to [[_COMMUNITY_Community 32]]
- 9 edges to [[_COMMUNITY_Community 18]]
- 9 edges to [[_COMMUNITY_Community 67]]
- 9 edges to [[_COMMUNITY_Expected Shell Data]]
- 9 edges to [[_COMMUNITY_Community 28]]
- 8 edges to [[_COMMUNITY_Community 100]]
- 7 edges to [[_COMMUNITY_Community 158]]
- 6 edges to [[_COMMUNITY_Community 31]]
- 6 edges to [[_COMMUNITY_Community 124]]
- 6 edges to [[_COMMUNITY_Byte Sources]]
- 6 edges to [[_COMMUNITY_Community 83]]
- 5 edges to [[_COMMUNITY_Diagnostic Severity]]
- 5 edges to [[_COMMUNITY_Community 113]]
- 5 edges to [[_COMMUNITY_Community 123]]
- 5 edges to [[_COMMUNITY_Community 69]]
- 5 edges to [[_COMMUNITY_Community 23]]
- 5 edges to [[_COMMUNITY_Exchange-File Records]]
- 4 edges to [[_COMMUNITY_Community 44]]
- 4 edges to [[_COMMUNITY_Community 135]]
- 4 edges to [[_COMMUNITY_Community 51]]
- 4 edges to [[_COMMUNITY_Community 77]]
- 4 edges to [[_COMMUNITY_Community 163]]
- 4 edges to [[_COMMUNITY_Community 35]]
- 4 edges to [[_COMMUNITY_Community 160]]
- 3 edges to [[_COMMUNITY_Community 85]]
- 3 edges to [[_COMMUNITY_Community 53]]
- 3 edges to [[_COMMUNITY_Community 25]]
- 3 edges to [[_COMMUNITY_Community 34]]
- 3 edges to [[_COMMUNITY_Community 68]]
- 3 edges to [[_COMMUNITY_Community 16]]
- 3 edges to [[_COMMUNITY_Community 96]]
- 2 edges to [[_COMMUNITY_Fixture Part Writers]]
- 2 edges to [[_COMMUNITY_Community 170]]
- 2 edges to [[_COMMUNITY_Community 122]]
- 2 edges to [[_COMMUNITY_Community 137]]
- 2 edges to [[_COMMUNITY_Community 136]]
- 2 edges to [[_COMMUNITY_Community 175]]
- 2 edges to [[_COMMUNITY_Community 154]]
- 2 edges to [[_COMMUNITY_Community 43]]
- 2 edges to [[_COMMUNITY_Community 11]]
- 2 edges to [[_COMMUNITY_Community 27]]
- 2 edges to [[_COMMUNITY_Explainer Pages]]
- 2 edges to [[_COMMUNITY_Community 95]]
- 2 edges to [[_COMMUNITY_Community 8]]
- 2 edges to [[_COMMUNITY_Community 64]]
- 1 edge to [[_COMMUNITY_Community 130]]
- 1 edge to [[_COMMUNITY_Community 179]]
- 1 edge to [[_COMMUNITY_Community 188]]
- 1 edge to [[_COMMUNITY_Community 173]]
- 1 edge to [[_COMMUNITY_Community 33]]
- 1 edge to [[_COMMUNITY_Community 114]]
- 1 edge to [[_COMMUNITY_Community 109]]
- 1 edge to [[_COMMUNITY_Community 17]]
- 1 edge to [[_COMMUNITY_Community 72]]
- 1 edge to [[_COMMUNITY_Community 90]]
- 1 edge to [[_COMMUNITY_Web Stack Licences]]
- 1 edge to [[_COMMUNITY_Community 86]]
- 1 edge to [[_COMMUNITY_Community 2]]
- 1 edge to [[_COMMUNITY_Geometry Reader]]
- 1 edge to [[_COMMUNITY_Community 36]]
- 1 edge to [[_COMMUNITY_Community 19]]
- 1 edge to [[_COMMUNITY_Community 71]]
- 1 edge to [[_COMMUNITY_Community 176]]

## Top bridge nodes
- [[reader_test.cpp]] - degree 59, connects to 16 communities
- [[importer.h]] - degree 39, connects to 11 communities
- [[spline_test.cpp]] - degree 41, connects to 10 communities
- [[engine.cpp]] - degree 38, connects to 10 communities
- [[real_files_test.cpp]] - degree 35, connects to 9 communities
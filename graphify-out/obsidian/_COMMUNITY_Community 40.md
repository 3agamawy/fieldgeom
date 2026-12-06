---
type: community
members: 36
---

# Community 40

**Members:** 36 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[10,000 corrupted copies no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s]] - concept - docs/reports/P1.md
- [[Criterion 23 passes the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused]] - concept - docs/reports/P2.md
- [[H2 a number is written in the shortest form that reads back to the same float64, and minus zero as -0]] - rationale - docs/DECISIONS.md
- [[H8 the shape file has no checksum; a changed digit gives another valid shape]] - rationale - docs/DECISIONS.md
- [[Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one]] - concept - docs/reports/P2.md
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
- [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]] - rationale - apps/CMakeLists.txt
- [[cctype]] - concept
- [[cli.h]] - code - apps/fg/cli.h
- [[cli_test.cpp]] - code - tests/cli_test.cpp
- [[cstdlib]] - concept
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - concept - tests/CMakeLists.txt
- [[filesystem]] - concept
- [[fstream]] - concept
- [[json.h]] - code - include/fieldgeom/core/json.h
- [[reader.h]] - code - include/fieldgeom/step/reader.h
- [[reader_fuzz_test.cpp]] - code - tests/reader_fuzz_test.cpp
- [[reader_test.cpp]] - code - tests/reader_test.cpp
- [[report.h]] - code - include/fieldgeom/io/report.h
- [[report_test.cpp]] - code - tests/report_test.cpp
- [[shape_test.cpp]] - code - tests/shape_test.cpp
- [[spline_test.cpp]] - code - tests/spline_test.cpp
- [[sstream]] - concept
- [[tessellate.h]] - code - include/fieldgeom/brep/tessellate.h
- [[view.cpp]] - code - apps/fg/view.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_40
SORT file.name ASC
```

## Connections to other communities
- 41 edges to [[_COMMUNITY_Expected Face Loops]]
- 34 edges to [[_COMMUNITY_Community 41]]
- 25 edges to [[_COMMUNITY_File Header]]
- 19 edges to [[_COMMUNITY_Assembly Reader]]
- 15 edges to [[_COMMUNITY_Community 76]]
- 8 edges to [[_COMMUNITY_Community 72]]
- 8 edges to [[_COMMUNITY_Community 101]]
- 7 edges to [[_COMMUNITY_Community 153]]
- 6 edges to [[_COMMUNITY_Community 52]]
- 5 edges to [[_COMMUNITY_Community 114]]
- 5 edges to [[_COMMUNITY_Community 120]]
- 5 edges to [[_COMMUNITY_Community 159]]
- 5 edges to [[_COMMUNITY_Community 85]]
- 4 edges to [[_COMMUNITY_Community 130]]
- 4 edges to [[_COMMUNITY_Census State]]
- 4 edges to [[_COMMUNITY_Community 152]]
- 4 edges to [[_COMMUNITY_Community 77]]
- 4 edges to [[_COMMUNITY_Community 133]]
- 4 edges to [[_COMMUNITY_Community 10]]
- 3 edges to [[_COMMUNITY_Community 23]]
- 3 edges to [[_COMMUNITY_Community 107]]
- 3 edges to [[_COMMUNITY_Community 179]]
- 2 edges to [[_COMMUNITY_Assembly Representation Mapping]]
- 2 edges to [[_COMMUNITY_Community 55]]
- 2 edges to [[_COMMUNITY_Community 119]]
- 2 edges to [[_COMMUNITY_Community 129]]
- 2 edges to [[_COMMUNITY_Expected Edge Data]]
- 2 edges to [[_COMMUNITY_Community 165]]
- 2 edges to [[_COMMUNITY_Community 90]]
- 2 edges to [[_COMMUNITY_Byte Sources]]
- 2 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 2 edges to [[_COMMUNITY_Community 33]]
- 2 edges to [[_COMMUNITY_Community 64]]
- 2 edges to [[_COMMUNITY_View Page Builder]]
- 2 edges to [[_COMMUNITY_Community 155]]
- 2 edges to [[_COMMUNITY_Community 6]]
- 1 edge to [[_COMMUNITY_Community 183]]
- 1 edge to [[_COMMUNITY_Community 126]]
- 1 edge to [[_COMMUNITY_Community 170]]
- 1 edge to [[_COMMUNITY_Community 178]]
- 1 edge to [[_COMMUNITY_Community 163]]
- 1 edge to [[_COMMUNITY_Community 136]]
- 1 edge to [[_COMMUNITY_Community 131]]
- 1 edge to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Community 92]]
- 1 edge to [[_COMMUNITY_Community 19]]
- 1 edge to [[_COMMUNITY_Brief, Phases and Plan]]
- 1 edge to [[_COMMUNITY_Community 95]]
- 1 edge to [[_COMMUNITY_Community 154]]
- 1 edge to [[_COMMUNITY_Community 17]]
- 1 edge to [[_COMMUNITY_JSON Writer]]
- 1 edge to [[_COMMUNITY_Community 43]]

## Top bridge nodes
- [[reader_test.cpp]] - degree 59, connects to 15 communities
- [[spline_test.cpp]] - degree 41, connects to 12 communities
- [[shape_test.cpp]] - degree 27, connects to 8 communities
- [[json.h]] - degree 15, connects to 8 communities
- [[report_test.cpp]] - degree 30, connects to 7 communities
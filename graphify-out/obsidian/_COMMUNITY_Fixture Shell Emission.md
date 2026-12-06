---
type: community
members: 30
---

# Fixture Shell Emission

**Members:** 30 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reference.cpp|src/eval/reference.cpp]]: 21
- [[evaluator.h|include/fieldgeom/eval/evaluator.h]]: 6
- names from outside the repository: 2
- [[interval.h|include/fieldgeom/core/interval.h]]: 1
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
- [[P1 criterion 8 the measured tolerance equals the constructed displacement]] - concept - docs/specs/P1.md
- [[P1 criterion 9 fg inspect --json equals the stored report]] - concept - docs/specs/P1.md
- [[P1 pass criteria (twelve checks)]] - concept - docs/specs/P1.md
- [[P1 pass criteria results all twelve pass (184 of 184 tests on each compiler)]] - concept - docs/reports/P1.md
- [[P1 tests by module]] - concept - docs/specs/TEST_PLAN.md
- [[Smoke]] - code
- [[TEST()_16]] - code - tests/smoke_test.cpp
- [[Version]] - code - include/fieldgeom/version.h
- [[VersionMatchesBuild]] - code
- [[cctype]] - concept
- [[cstdlib]] - concept
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - concept - tests/CMakeLists.txt
- [[major_version]] - code - include/fieldgeom/version.h
- [[minor_version]] - code - include/fieldgeom/version.h
- [[patch_version]] - code - include/fieldgeom/version.h
- [[reader_fuzz_test.cpp]] - code - tests/reader_fuzz_test.cpp
- [[reader_test.cpp]] - code - tests/reader_test.cpp
- [[report_test.cpp]] - code - tests/report_test.cpp
- [[set_5]] - concept
- [[smoke_test.cpp]] - code - tests/smoke_test.cpp
- [[version.h]] - code - include/fieldgeom/version.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Fixture_Shell_Emission
SORT file.name ASC
```

## Connections to other communities
- 18 edges to [[_COMMUNITY_Community 40]]
- 16 edges to [[_COMMUNITY_Community 82]]
- 16 edges to [[_COMMUNITY_Community 86]]
- 8 edges to [[_COMMUNITY_Community 102]]
- 8 edges to [[_COMMUNITY_Community 138]]
- 8 edges to [[_COMMUNITY_Expected Edge Data]]
- 8 edges to [[_COMMUNITY_Community 87]]
- 6 edges to [[_COMMUNITY_Community 92]]
- 5 edges to [[_COMMUNITY_Community 128]]
- 4 edges to [[_COMMUNITY_Community 125]]
- 4 edges to [[_COMMUNITY_Community 157]]
- 3 edges to [[_COMMUNITY_Community 116]]
- 2 edges to [[_COMMUNITY_Community 126]]
- 2 edges to [[_COMMUNITY_Community 139]]
- 2 edges to [[_COMMUNITY_Community 106]]
- 2 edges to [[_COMMUNITY_Community 167]]
- 2 edges to [[_COMMUNITY_Community 135]]
- 2 edges to [[_COMMUNITY_Community 26]]
- 2 edges to [[_COMMUNITY_Community 155]]
- 2 edges to [[_COMMUNITY_Community 11]]
- 2 edges to [[_COMMUNITY_Community 36]]
- 1 edge to [[_COMMUNITY_Community 134]]
- 1 edge to [[_COMMUNITY_Community 172]]
- 1 edge to [[_COMMUNITY_Community 186]]
- 1 edge to [[_COMMUNITY_Community 165]]
- 1 edge to [[_COMMUNITY_Community 94]]
- 1 edge to [[_COMMUNITY_Community 35]]
- 1 edge to [[_COMMUNITY_Community 10]]
- 1 edge to [[_COMMUNITY_Fixture Solid Builders]]
- 1 edge to [[_COMMUNITY_Community 96]]
- 1 edge to [[_COMMUNITY_Fixture Part Writers]]
- 1 edge to [[_COMMUNITY_Diagnostics Test Helpers]]
- 1 edge to [[_COMMUNITY_Community 129]]
- 1 edge to [[_COMMUNITY_Community 169]]
- 1 edge to [[_COMMUNITY_Community 24]]
- 1 edge to [[_COMMUNITY_Explainer Pages]]
- 1 edge to [[_COMMUNITY_Geometry Reader]]

## Top bridge nodes
- [[reader_test.cpp]] - degree 61, connects to 19 communities
- [[report_test.cpp]] - degree 30, connects to 9 communities
- [[reader_fuzz_test.cpp]] - degree 23, connects to 8 communities
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - degree 13, connects to 7 communities
- [[cstdlib]] - degree 9, connects to 6 communities
---
type: community
members: 41
---

# Assembly Reader

**Members:** 41 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 15
- [[version.h|include/fieldgeom/version.h]]: 5
- [[source.cpp|src/io/source.cpp]]: 3
- [[fgmain.cpp|apps/fg/main.cpp]]: 2
- [[smoke_test.cpp|tests/smoke_test.cpp]]: 2
- [[README|README.md]]: 1
- [[cli.cpp|apps/fg/cli.cpp]]: 1
- [[features.h|apps/fg/features.h]]: 1
- [[probe.h|apps/fg/probe.h]]: 1
- [[view_slices.cpp|apps/fg/view_slices.cpp]]: 1
- [[harness.cpp|bench/harness.cpp]]: 1
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 1
- [[reportsP2|docs/reports/P2.md]]: 1
- [[specsP1|docs/specs/P1.md]]: 1
- [[specsP2|docs/specs/P2.md]]: 1
- [[json_value.cpp|src/core/json_value.cpp]]: 1
- [[testsCMakeLists.txt|tests/CMakeLists.txt]]: 1
- [[real_files_test.cpp|tests/real_files_test.cpp]]: 1
<!-- context:end -->

## Members
- [[A7 a closed shell that is not the boundary of a solid (faces cross or overlap) is still answered as certified a known gap, found in three files of the BenchCAD edit set]] - concept - docs/OPEN_QUESTIONS.md
- [[F17 the test on real files reads at most 100 files of each top folder in the quick run and all of them in the full run; a file where the two signs disagree gives one failure with its count]] - rationale - docs/DECISIONS.md
- [[FileSourceFileSource()]] - code - src/io/source.cpp
- [[MemorySourceMemorySource()]] - code - src/io/source.cpp
- [[P1 criterion 12 every real file under samples loads]] - concept - docs/specs/P1.md
- [[P2 criterion 22 on real files the normal rule agrees with ray parity]] - concept - docs/specs/P2.md
- [[Real files (criterion 22) 0 disagreements between the sign and the ray count]] - concept - docs/reports/P2.md
- [[Smoke]] - code
- [[TEST()_10]] - code - tests/smoke_test.cpp
- [[The tests are told where samples and the test data live]] - concept - tests/CMakeLists.txt
- [[Trying it fg inspect and fg view on a generated test model; exit codes 0, 2 and 1]] - concept - README.md
- [[Version]] - code - include/fieldgeom/version.h
- [[VersionMatchesBuild]] - code
- [[charconv]] - concept
- [[cli.cpp]] - code - apps/fg/cli.cpp
- [[cstdio]] - concept
- [[cstring]] - concept
- [[fcntl]] - concept
- [[features.h]] - code - apps/fg/features.h
- [[fgmain.cpp]] - code - apps/fg/main.cpp
- [[harness.cpp]] - code - bench/harness.cpp
- [[io]] - concept
- [[json_value.cpp]] - code - src/core/json_value.cpp
- [[main()_1]] - code - apps/fg/main.cpp
- [[major_version]] - code - include/fieldgeom/version.h
- [[map_5]] - concept
- [[minor_version]] - code - include/fieldgeom/version.h
- [[patch_version]] - code - include/fieldgeom/version.h
- [[probe.h]] - code - apps/fg/probe.h
- [[psapi]] - concept
- [[real_files_test.cpp]] - code - tests/real_files_test.cpp
- [[resource_1]] - concept
- [[smoke_test.cpp]] - code - tests/smoke_test.cpp
- [[source.cpp]] - code - src/io/source.cpp
- [[string_29]] - code
- [[system_error]] - concept
- [[thread_2]] - concept
- [[tuple]] - concept
- [[version.h]] - code - include/fieldgeom/version.h
- [[view_slices.cpp]] - code - apps/fg/view_slices.cpp
- [[windows]] - concept

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Assembly_Reader
SORT file.name ASC
```

## Connections to other communities
- 22 edges to [[_COMMUNITY_Expected Face Loops]]
- 19 edges to [[_COMMUNITY_Community 40]]
- 18 edges to [[_COMMUNITY_File Header]]
- 15 edges to [[_COMMUNITY_Community 41]]
- 7 edges to [[_COMMUNITY_Community 116]]
- 7 edges to [[_COMMUNITY_Community 143]]
- 5 edges to [[_COMMUNITY_Community 132]]
- 4 edges to [[_COMMUNITY_Community 134]]
- 3 edges to [[_COMMUNITY_Community 44]]
- 3 edges to [[_COMMUNITY_Byte Sources]]
- 3 edges to [[_COMMUNITY_Community 88]]
- 3 edges to [[_COMMUNITY_Community 144]]
- 2 edges to [[_COMMUNITY_Community 145]]
- 2 edges to [[_COMMUNITY_Community 67]]
- 2 edges to [[_COMMUNITY_Community 151]]
- 2 edges to [[_COMMUNITY_Community 23]]
- 2 edges to [[_COMMUNITY_Community 68]]
- 2 edges to [[_COMMUNITY_Community 133]]
- 2 edges to [[_COMMUNITY_Community 33]]
- 2 edges to [[_COMMUNITY_Community 64]]
- 2 edges to [[_COMMUNITY_Fixture Shell Emission]]
- 2 edges to [[_COMMUNITY_Community 5]]
- 1 edge to [[_COMMUNITY_Community 115]]
- 1 edge to [[_COMMUNITY_Community 150]]
- 1 edge to [[_COMMUNITY_B-rep Topology Types]]
- 1 edge to [[_COMMUNITY_Community 173]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Assembly Representation Mapping]]
- 1 edge to [[_COMMUNITY_Community 95]]
- 1 edge to [[_COMMUNITY_Community 19]]
- 1 edge to [[_COMMUNITY_Brief, Phases and Plan]]
- 1 edge to [[_COMMUNITY_Community 84]]
- 1 edge to [[_COMMUNITY_Community 10]]
- 1 edge to [[_COMMUNITY_Community 165]]
- 1 edge to [[_COMMUNITY_Community 27]]
- 1 edge to [[_COMMUNITY_Community 21]]
- 1 edge to [[_COMMUNITY_Community 85]]
- 1 edge to [[_COMMUNITY_Community 46]]
- 1 edge to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Community 17]]
- 1 edge to [[_COMMUNITY_Community 2]]
- 1 edge to [[_COMMUNITY_Community 43]]

## Top bridge nodes
- [[harness.cpp]] - degree 30, connects to 9 communities
- [[real_files_test.cpp]] - degree 35, connects to 8 communities
- [[view_slices.cpp]] - degree 18, connects to 7 communities
- [[cstdio]] - degree 13, connects to 7 communities
- [[map_5]] - degree 11, connects to 7 communities
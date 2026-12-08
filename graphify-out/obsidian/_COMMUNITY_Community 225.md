---
type: community
members: 29
---

# Community 225

**Members:** 29 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - rationale - docs/specs/M0.md
- [[CMakeLists.txt]] - document - CMakeLists.txt
- [[M0 pass criteria a clean build and passing tests on both presets, an empty benchmark document, the format check]] - concept - docs/specs/M0.md
- [[Project version 0.0.1, passed to the library as definitions]] - concept - CMakeLists.txt
- [[Smoke]] - code
- [[T5 benchmarks use an in-house harness with JSON output]] - rationale - docs/DECISIONS.md
- [[TEST()_10]] - code - tests/smoke_test.cpp
- [[Test bench.empty_harness with a filter that matches nothing the harness still writes a valid document]] - concept - bench/CMakeLists.txt
- [[The bench folder comes before the tests, because the harness has unit tests of its own]] - concept - CMakeLists.txt
- [[The benchmark harness is a library so that it can be unit tested]] - rationale - bench/CMakeLists.txt
- [[The executable fg, from main.cpp, linked to the command library]] - concept - apps/CMakeLists.txt
- [[The harness records the compiler and the build type with every run]] - concept - bench/CMakeLists.txt
- [[Version]] - code - include/fieldgeom/version.h
- [[VersionMatchesBuild]] - code
- [[appsCMakeLists.txt]] - document - apps/CMakeLists.txt
- [[benchCMakeLists.txt]] - document - bench/CMakeLists.txt
- [[bench_harness_test.cpp]] - code - tests/bench_harness_test.cpp
- [[fcntl]] - concept
- [[fgmain.cpp]] - code - apps/fg/main.cpp
- [[io]] - concept
- [[main()_2]] - code - apps/fg/main.cpp
- [[major_version]] - code - include/fieldgeom/version.h
- [[minor_version]] - code - include/fieldgeom/version.h
- [[patch_version]] - code - include/fieldgeom/version.h
- [[smoke_test.cpp]] - code - tests/smoke_test.cpp
- [[version()]] - code - src/version.cpp
- [[version.cpp]] - code - src/version.cpp
- [[version.h]] - code - include/fieldgeom/version.h
- [[version_string()]] - code - src/version.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_225
SORT file.name ASC
```

## Connections to other communities
- 8 edges to [[_COMMUNITY_Community 26]]
- 7 edges to [[_COMMUNITY_Community 251]]
- 4 edges to [[_COMMUNITY_Community 87]]
- 4 edges to [[_COMMUNITY_Community 40]]
- 3 edges to [[_COMMUNITY_Community 47]]
- 2 edges to [[_COMMUNITY_Community 144]]
- 2 edges to [[_COMMUNITY_Community 168]]
- 2 edges to [[_COMMUNITY_Community 36]]
- 1 edge to [[_COMMUNITY_Community 174]]
- 1 edge to [[_COMMUNITY_Community 3]]

## Top bridge nodes
- [[fgmain.cpp]] - degree 11, connects to 5 communities
- [[bench_harness_test.cpp]] - degree 8, connects to 4 communities
- [[CMakeLists.txt]] - degree 7, connects to 3 communities
- [[smoke_test.cpp]] - degree 6, connects to 3 communities
- [[version.h]] - degree 6, connects to 2 communities
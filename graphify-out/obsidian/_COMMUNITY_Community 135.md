---
type: community
members: 11
---

# Community 135

**Members:** 11 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - rationale - docs/specs/M0.md
- [[CMakeLists.txt]] - document - CMakeLists.txt
- [[Project version 0.0.1, passed to the library as definitions]] - concept - CMakeLists.txt
- [[T5 benchmarks use an in-house harness with JSON output]] - rationale - docs/DECISIONS.md
- [[The bench folder comes before the tests, because the harness has unit tests of its own]] - concept - CMakeLists.txt
- [[The benchmark harness is a library so that it can be unit tested]] - rationale - bench/CMakeLists.txt
- [[The harness records the compiler and the build type with every run]] - concept - bench/CMakeLists.txt
- [[benchCMakeLists.txt]] - document - bench/CMakeLists.txt
- [[version()]] - code - src/version.cpp
- [[version.cpp]] - code - src/version.cpp
- [[version_string()]] - code - src/version.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_135
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 77]]
- 3 edges to [[_COMMUNITY_Community 121]]
- 2 edges to [[_COMMUNITY_Community 161]]
- 2 edges to [[_COMMUNITY_Community 162]]
- 1 edge to [[_COMMUNITY_Expected Models Include]]
- 1 edge to [[_COMMUNITY_Community 107]]
- 1 edge to [[_COMMUNITY_Community 23]]
- 1 edge to [[_COMMUNITY_Fuzz Test]]
- 1 edge to [[_COMMUNITY_Assembly Representation Mapping]]
- 1 edge to [[_COMMUNITY_Exchange-File Records]]

## Top bridge nodes
- [[CMakeLists.txt]] - degree 7, connects to 4 communities
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - degree 6, connects to 3 communities
- [[The benchmark harness is a library so that it can be unit tested]] - degree 6, connects to 2 communities
- [[version.cpp]] - degree 5, connects to 2 communities
- [[T5 benchmarks use an in-house harness with JSON output]] - degree 4, connects to 2 communities
---
type: community
members: 13
---

# Community 280

**Members:** 13 nodes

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
- [[The executable fg, from main.cpp, linked to the command library]] - concept - apps/CMakeLists.txt
- [[The harness records the compiler and the build type with every run]] - concept - bench/CMakeLists.txt
- [[appsCMakeLists.txt]] - document - apps/CMakeLists.txt
- [[benchCMakeLists.txt]] - document - bench/CMakeLists.txt
- [[version()]] - code - src/version.cpp
- [[version.cpp]] - code - src/version.cpp
- [[version_string()]] - code - src/version.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_280
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Community 270]]
- 3 edges to [[_COMMUNITY_Community 289]]
- 3 edges to [[_COMMUNITY_Community 36]]
- 2 edges to [[_COMMUNITY_Community 9]]
- 2 edges to [[_COMMUNITY_Community 353]]
- 2 edges to [[_COMMUNITY_Community 40]]
- 1 edge to [[_COMMUNITY_Community 251]]
- 1 edge to [[_COMMUNITY_Community 87]]
- 1 edge to [[_COMMUNITY_Community 225]]
- 1 edge to [[_COMMUNITY_Community 47]]

## Top bridge nodes
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - degree 6, connects to 3 communities
- [[CMakeLists.txt]] - degree 7, connects to 2 communities
- [[The benchmark harness is a library so that it can be unit tested]] - degree 6, connects to 2 communities
- [[version.cpp]] - degree 5, connects to 2 communities
- [[appsCMakeLists.txt]] - degree 4, connects to 2 communities
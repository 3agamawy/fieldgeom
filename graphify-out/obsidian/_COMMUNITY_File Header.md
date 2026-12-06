---
type: community
members: 23
---

# File Header

**Members:** 23 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[source.h|include/fieldgeom/io/source.h]]: 13
- names from outside the repository: 5
- [[source.cpp|src/io/source.cpp]]: 2
<!-- context:end -->

## Members
- [[Determinism]] - code
- [[F14 determinism is checked against stored digests, written by one compiler and checked by both]] - rationale - docs/DECISIONS.md
- [[M0 pass criteria a clean build and passing tests on both presets, an empty benchmark document, the format check]] - concept - docs/specs/M0.md
- [[TEST()_21]] - code - tests/determinism_test.cpp
- [[Test bench.empty_harness with a filter that matches nothing the harness still writes a valid document]] - concept - bench/CMakeLists.txt
- [[TheFieldIsTheSameBitsOnEveryRunWithAnyThreadsAndFromBothCompilers]] - code
- [[api_test.cpp]] - code - tests/api_test.cpp
- [[benchmain.cpp]] - code - bench/main.cpp
- [[bench_harness_test.cpp]] - code - tests/bench_harness_test.cpp
- [[chrono]] - concept
- [[determinism_test.cpp]] - code - tests/determinism_test.cpp
- [[engine.h]] - code - include/fieldgeom/api/engine.h
- [[evaluator.h]] - code - include/fieldgeom/eval/evaluator.h
- [[fgmodel.h]] - code - apps/fg/model.h
- [[future]] - concept
- [[memory]] - concept
- [[query.h]] - code - include/fieldgeom/query/query.h
- [[scene.cpp]] - code - src/api/scene.cpp
- [[scene.h]] - code - include/fieldgeom/api/scene.h
- [[span_15]] - concept
- [[stdexcept]] - concept
- [[update_wanted()_1]] - code - tests/determinism_test.cpp
- [[view.h]] - code - apps/fg/view.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/File_Header
SORT file.name ASC
```

## Connections to other communities
- 35 edges to [[_COMMUNITY_Expected Face Loops]]
- 35 edges to [[_COMMUNITY_Community 41]]
- 18 edges to [[_COMMUNITY_Community 40]]
- 12 edges to [[_COMMUNITY_Assembly Reader]]
- 11 edges to [[_COMMUNITY_Community 133]]
- 8 edges to [[_COMMUNITY_Community 79]]
- 6 edges to [[_COMMUNITY_Expected Shell Data]]
- 5 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 5 edges to [[_COMMUNITY_Community 33]]
- 4 edges to [[_COMMUNITY_Community 36]]
- 4 edges to [[_COMMUNITY_B-spline Forms]]
- 4 edges to [[_COMMUNITY_Community 61]]
- 3 edges to [[_COMMUNITY_Byte Sources]]
- 2 edges to [[_COMMUNITY_Community 142]]
- 2 edges to [[_COMMUNITY_Community 157]]
- 2 edges to [[_COMMUNITY_Community 46]]
- 2 edges to [[_COMMUNITY_Community 45]]
- 2 edges to [[_COMMUNITY_Community 13]]
- 2 edges to [[_COMMUNITY_Community 139]]
- 2 edges to [[_COMMUNITY_Community 116]]
- 2 edges to [[_COMMUNITY_Community 68]]
- 2 edges to [[_COMMUNITY_Community 154]]
- 2 edges to [[_COMMUNITY_JSON Writer]]
- 2 edges to [[_COMMUNITY_Community 144]]
- 1 edge to [[_COMMUNITY_Census State]]
- 1 edge to [[_COMMUNITY_Community 164]]
- 1 edge to [[_COMMUNITY_Community 117]]
- 1 edge to [[_COMMUNITY_Community 110]]
- 1 edge to [[_COMMUNITY_Community 59]]
- 1 edge to [[_COMMUNITY_Community 171]]
- 1 edge to [[_COMMUNITY_Community 135]]
- 1 edge to [[_COMMUNITY_Community 6]]
- 1 edge to [[_COMMUNITY_Community 17]]

## Top bridge nodes
- [[engine.h]] - degree 34, connects to 13 communities
- [[evaluator.h]] - degree 28, connects to 10 communities
- [[scene.h]] - degree 29, connects to 8 communities
- [[api_test.cpp]] - degree 29, connects to 7 communities
- [[view.h]] - degree 17, connects to 7 communities
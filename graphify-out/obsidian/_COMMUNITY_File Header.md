---
type: community
members: 26
---

# File Header

**Members:** 26 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 8
- [[determinism_test.cpp|tests/determinism_test.cpp]]: 3
- [[fgmodel.h|apps/fg/model.h]]: 1
- [[view.h|apps/fg/view.h]]: 1
- [[benchCMakeLists.txt|bench/CMakeLists.txt]]: 1
- [[harness.h|bench/harness.h]]: 1
- [[benchmain.cpp|bench/main.cpp]]: 1
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[specsM0|docs/specs/M0.md]]: 1
- [[engine.h|include/fieldgeom/api/engine.h]]: 1
- [[scene.h|include/fieldgeom/api/scene.h]]: 1
- [[evaluator.h|include/fieldgeom/eval/evaluator.h]]: 1
- [[query.h|include/fieldgeom/query/query.h]]: 1
- [[scene.cpp|src/api/scene.cpp]]: 1
- [[query.cpp|src/query/query.cpp]]: 1
- [[api_test.cpp|tests/api_test.cpp]]: 1
- [[bench_harness_test.cpp|tests/bench_harness_test.cpp]]: 1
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
- [[harness.h]] - code - bench/harness.h
- [[memory]] - concept
- [[query.cpp]] - code - src/query/query.cpp
- [[query.h]] - code - include/fieldgeom/query/query.h
- [[scene.cpp]] - code - src/api/scene.cpp
- [[scene.h]] - code - include/fieldgeom/api/scene.h
- [[span_15]] - concept
- [[stdexcept]] - concept
- [[string_64]] - concept
- [[update_wanted()_1]] - code - tests/determinism_test.cpp
- [[view.h]] - code - apps/fg/view.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/File_Header
SORT file.name ASC
```

## Connections to other communities
- 50 edges to [[_COMMUNITY_Expected Face Loops]]
- 43 edges to [[_COMMUNITY_Community 41]]
- 25 edges to [[_COMMUNITY_Community 40]]
- 18 edges to [[_COMMUNITY_Assembly Reader]]
- 11 edges to [[_COMMUNITY_Community 133]]
- 6 edges to [[_COMMUNITY_Community 117]]
- 6 edges to [[_COMMUNITY_Expected Shell Data]]
- 6 edges to [[_COMMUNITY_Community 149]]
- 5 edges to [[_COMMUNITY_Community 33]]
- 4 edges to [[_COMMUNITY_Community 61]]
- 3 edges to [[_COMMUNITY_Community 86]]
- 3 edges to [[_COMMUNITY_B-spline Forms]]
- 3 edges to [[_COMMUNITY_Byte Sources]]
- 3 edges to [[_COMMUNITY_Community 13]]
- 3 edges to [[_COMMUNITY_Community 85]]
- 2 edges to [[_COMMUNITY_Community 127]]
- 2 edges to [[_COMMUNITY_Community 150]]
- 2 edges to [[_COMMUNITY_Community 142]]
- 2 edges to [[_COMMUNITY_Community 134]]
- 2 edges to [[_COMMUNITY_Community 135]]
- 2 edges to [[_COMMUNITY_Community 46]]
- 2 edges to [[_COMMUNITY_Community 79]]
- 2 edges to [[_COMMUNITY_Community 45]]
- 2 edges to [[_COMMUNITY_Community 139]]
- 2 edges to [[_COMMUNITY_Community 116]]
- 2 edges to [[_COMMUNITY_Community 158]]
- 2 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 2 edges to [[_COMMUNITY_Community 144]]
- 1 edge to [[_COMMUNITY_Community 185]]
- 1 edge to [[_COMMUNITY_Census State]]
- 1 edge to [[_COMMUNITY_Community 145]]
- 1 edge to [[_COMMUNITY_Community 36]]
- 1 edge to [[_COMMUNITY_Community 166]]
- 1 edge to [[_COMMUNITY_Community 164]]
- 1 edge to [[_COMMUNITY_Community 157]]
- 1 edge to [[_COMMUNITY_Community 194]]
- 1 edge to [[_COMMUNITY_Community 110]]
- 1 edge to [[_COMMUNITY_Community 59]]
- 1 edge to [[_COMMUNITY_Community 169]]
- 1 edge to [[_COMMUNITY_B-rep Topology Types]]
- 1 edge to [[_COMMUNITY_Community 171]]
- 1 edge to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Community 83]]
- 1 edge to [[_COMMUNITY_Community 84]]
- 1 edge to [[_COMMUNITY_Community 64]]
- 1 edge to [[_COMMUNITY_Community 154]]
- 1 edge to [[_COMMUNITY_Community 17]]

## Top bridge nodes
- [[engine.h]] - degree 34, connects to 14 communities
- [[evaluator.h]] - degree 28, connects to 10 communities
- [[string_64]] - degree 53, connects to 9 communities
- [[scene.h]] - degree 29, connects to 9 communities
- [[harness.h]] - degree 17, connects to 9 communities
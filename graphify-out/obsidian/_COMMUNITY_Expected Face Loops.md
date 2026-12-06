---
type: community
members: 27
---

# Expected Face Loops

**Members:** 27 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 9
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[program.h|include/fieldgeom/compile/program.h]]: 1
- [[featurecheck.h|include/fieldgeom/feature/check.h]]: 1
- [[vec.cpp|src/core/vec.cpp]]: 1
- [[featurecheck.cpp|src/feature/check.cpp]]: 1
- [[feature.cpp|src/graph/feature.cpp]]: 1
- [[assembly_test.cpp|tests/assembly_test.cpp]]: 1
- [[brep_support.h|tests/brep_support.h]]: 1
- [[compile_test.cpp|tests/compile_test.cpp]]: 1
- [[eval_test.cpp|tests/eval_test.cpp]]: 1
- [[face_set_test.cpp|tests/face_set_test.cpp]]: 1
- [[feature_test.cpp|tests/feature_test.cpp]]: 1
- [[graph_test.cpp|tests/graph_test.cpp]]: 1
- [[kernel_test.cpp|tests/kernel_test.cpp]]: 1
- [[prim_support.h|tests/prim_support.h]]: 1
- [[prim_test.cpp|tests/prim_test.cpp]]: 1
- [[scene_support.h|tests/scene_support.h]]: 1
- [[solid_leaf_test.cpp|tests/solid_leaf_test.cpp]]: 1
<!-- context:end -->

## Members
- [[L5 not checked is a state of its own and is never reported as ok]] - rationale - docs/DECISIONS.md
- [[Numbers]] - code
- [[algorithm]] - concept
- [[assembly_test.cpp]] - code - tests/assembly_test.cpp
- [[brep_support.h]] - code - tests/brep_support.h
- [[cmath]] - concept
- [[compile_test.cpp]] - code - tests/compile_test.cpp
- [[eval_test.cpp]] - code - tests/eval_test.cpp
- [[face_set_test.cpp]] - code - tests/face_set_test.cpp
- [[feature.cpp]] - code - src/graph/feature.cpp
- [[featurecheck.cpp]] - code - src/feature/check.cpp
- [[featurecheck.h]] - code - include/fieldgeom/feature/check.h
- [[feature_test.cpp]] - code - tests/feature_test.cpp
- [[functional]] - concept
- [[graph_test.cpp]] - code - tests/graph_test.cpp
- [[gtest]] - concept
- [[iostream]] - concept
- [[kernel_test.cpp]] - code - tests/kernel_test.cpp
- [[prim_support.h]] - code - tests/prim_support.h
- [[prim_test.cpp]] - code - tests/prim_test.cpp
- [[program.h]] - code - include/fieldgeom/compile/program.h
- [[random]] - concept
- [[scene_support.h]] - code - tests/scene_support.h
- [[set_4]] - concept
- [[solid_leaf_test.cpp]] - code - tests/solid_leaf_test.cpp
- [[vec.cpp]] - code - src/core/vec.cpp
- [[vector_66]] - concept

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Face_Loops
SORT file.name ASC
```

## Connections to other communities
- 50 edges to [[_COMMUNITY_File Header]]
- 49 edges to [[_COMMUNITY_Community 41]]
- 41 edges to [[_COMMUNITY_Community 40]]
- 22 edges to [[_COMMUNITY_Assembly Reader]]
- 18 edges to [[_COMMUNITY_Community 125]]
- 17 edges to [[_COMMUNITY_Community 24]]
- 14 edges to [[_COMMUNITY_Exchange-File Records]]
- 13 edges to [[_COMMUNITY_Community 133]]
- 12 edges to [[_COMMUNITY_Community 30]]
- 12 edges to [[_COMMUNITY_Community 53]]
- 10 edges to [[_COMMUNITY_Community 54]]
- 10 edges to [[_COMMUNITY_Community 100]]
- 10 edges to [[_COMMUNITY_Community 28]]
- 10 edges to [[_COMMUNITY_JSON Writer]]
- 9 edges to [[_COMMUNITY_Fixture Solid Builders]]
- 9 edges to [[_COMMUNITY_Community 57]]
- 8 edges to [[_COMMUNITY_Community 7]]
- 8 edges to [[_COMMUNITY_Community 31]]
- 8 edges to [[_COMMUNITY_Community 13]]
- 7 edges to [[_COMMUNITY_Community 90]]
- 6 edges to [[_COMMUNITY_Community 85]]
- 5 edges to [[_COMMUNITY_Community 122]]
- 5 edges to [[_COMMUNITY_Community 118]]
- 5 edges to [[_COMMUNITY_Community 95]]
- 4 edges to [[_COMMUNITY_Community 59]]
- 4 edges to [[_COMMUNITY_Community 84]]
- 4 edges to [[_COMMUNITY_B-rep Topology Types]]
- 4 edges to [[_COMMUNITY_Community 60]]
- 3 edges to [[_COMMUNITY_Community 147]]
- 3 edges to [[_COMMUNITY_Damage Records]]
- 3 edges to [[_COMMUNITY_Community 102]]
- 3 edges to [[_COMMUNITY_Community 94]]
- 3 edges to [[_COMMUNITY_Community 83]]
- 3 edges to [[_COMMUNITY_Diagnostic Severity]]
- 3 edges to [[_COMMUNITY_Community 46]]
- 2 edges to [[_COMMUNITY_Community 123]]
- 2 edges to [[_COMMUNITY_Community 93]]
- 2 edges to [[_COMMUNITY_Byte Sources]]
- 2 edges to [[_COMMUNITY_Community 77]]
- 2 edges to [[_COMMUNITY_Community 88]]
- 2 edges to [[_COMMUNITY_Community 27]]
- 2 edges to [[_COMMUNITY_Community 21]]
- 2 edges to [[_COMMUNITY_Community 64]]
- 1 edge to [[_COMMUNITY_Community 161]]
- 1 edge to [[_COMMUNITY_Community 137]]
- 1 edge to [[_COMMUNITY_Community 168]]
- 1 edge to [[_COMMUNITY_Community 195]]
- 1 edge to [[_COMMUNITY_Community 177]]
- 1 edge to [[_COMMUNITY_Community 167]]
- 1 edge to [[_COMMUNITY_Community 112]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_Community 56]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Assembly Representation Mapping]]
- 1 edge to [[_COMMUNITY_Community 154]]
- 1 edge to [[_COMMUNITY_Community 23]]
- 1 edge to [[_COMMUNITY_Community 19]]
- 1 edge to [[_COMMUNITY_Community 33]]
- 1 edge to [[_COMMUNITY_Expected Part Data]]
- 1 edge to [[_COMMUNITY_Community 75]]
- 1 edge to [[_COMMUNITY_Fixture Part Writers]]
- 1 edge to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Community 146]]

## Top bridge nodes
- [[cmath]] - degree 48, connects to 24 communities
- [[algorithm]] - degree 48, connects to 22 communities
- [[program.h]] - degree 35, connects to 12 communities
- [[feature.cpp]] - degree 24, connects to 9 communities
- [[featurecheck.h]] - degree 18, connects to 9 communities
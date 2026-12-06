---
type: community
members: 17
---

# Expected Edge Data

**Members:** 17 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 5
- [[reader_fuzz_test.cpp|tests/reader_fuzz_test.cpp]]: 4
- [[diagnostic.h|include/fieldgeom/core/diagnostic.h]]: 1
<!-- context:end -->

## Members
- [[F3 a solid names itself by a content id, the SHA-256 of a canonical dump of everything its answers depend on]] - rationale - docs/DECISIONS.md
- [[array_6]] - concept
- [[bezier.h]] - code - include/fieldgeom/brep/bezier.h
- [[brepmodel.h]] - code - include/fieldgeom/brep/model.h
- [[core_test.cpp]] - code - tests/core_test.cpp
- [[face_set.h]] - code - include/fieldgeom/brep/face_set.h
- [[face_set_data.h]] - code - src/brep/face_set_data.h
- [[interval.h]] - code - include/fieldgeom/core/interval.h
- [[ivec.h]] - code - include/fieldgeom/core/ivec.h
- [[kernel.h]] - code - include/fieldgeom/brep/kernel.h
- [[limits]] - concept
- [[primitive.h]] - code - include/fieldgeom/prim/primitive.h
- [[query.cpp]] - code - src/query/query.cpp
- [[sha256.h]] - code - include/fieldgeom/core/sha256.h
- [[tessellate.h]] - code - include/fieldgeom/brep/tessellate.h
- [[vec.h]] - code - include/fieldgeom/core/vec.h
- [[view.cpp]] - code - apps/fg/view.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Edge_Data
SORT file.name ASC
```

## Connections to other communities
- 33 edges to [[_COMMUNITY_Community 86]]
- 25 edges to [[_COMMUNITY_Community 82]]
- 17 edges to [[_COMMUNITY_Community 40]]
- 12 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 12 edges to [[_COMMUNITY_Community 56]]
- 11 edges to [[_COMMUNITY_View Page Builder]]
- 8 edges to [[_COMMUNITY_Community 21]]
- 8 edges to [[_COMMUNITY_Fixture Shell Emission]]
- 7 edges to [[_COMMUNITY_Assembly Reader]]
- 7 edges to [[_COMMUNITY_JSON Writer]]
- 7 edges to [[_COMMUNITY_Community 25]]
- 6 edges to [[_COMMUNITY_Community 22]]
- 5 edges to [[_COMMUNITY_Community 6]]
- 5 edges to [[_COMMUNITY_Community 87]]
- 4 edges to [[_COMMUNITY_Community 123]]
- 4 edges to [[_COMMUNITY_Community 17]]
- 4 edges to [[_COMMUNITY_Community 94]]
- 4 edges to [[_COMMUNITY_Community 71]]
- 4 edges to [[_COMMUNITY_Community 76]]
- 4 edges to [[_COMMUNITY_Community 116]]
- 3 edges to [[_COMMUNITY_Community 119]]
- 2 edges to [[_COMMUNITY_Community 55]]
- 2 edges to [[_COMMUNITY_Community 30]]
- 2 edges to [[_COMMUNITY_Community 97]]
- 2 edges to [[_COMMUNITY_Web Stack Licences]]
- 2 edges to [[_COMMUNITY_Community 122]]
- 2 edges to [[_COMMUNITY_Community 72]]
- 2 edges to [[_COMMUNITY_Community 27]]
- 2 edges to [[_COMMUNITY_Community 155]]
- 2 edges to [[_COMMUNITY_B-spline Forms]]
- 2 edges to [[_COMMUNITY_Fixture Solid Builders]]
- 2 edges to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Community 176]]
- 1 edge to [[_COMMUNITY_Community 154]]
- 1 edge to [[_COMMUNITY_Community 177]]
- 1 edge to [[_COMMUNITY_Community 41]]
- 1 edge to [[_COMMUNITY_Community 182]]
- 1 edge to [[_COMMUNITY_Community 183]]
- 1 edge to [[_COMMUNITY_Community 164]]
- 1 edge to [[_COMMUNITY_Community 67]]
- 1 edge to [[_COMMUNITY_Community 85]]
- 1 edge to [[_COMMUNITY_Community 66]]
- 1 edge to [[_COMMUNITY_Community 7]]
- 1 edge to [[_COMMUNITY_Census State]]
- 1 edge to [[_COMMUNITY_Community 152]]
- 1 edge to [[_COMMUNITY_Community 33]]
- 1 edge to [[_COMMUNITY_Community 18]]
- 1 edge to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Community 106]]

## Top bridge nodes
- [[brepmodel.h]] - degree 39, connects to 13 communities
- [[kernel.h]] - degree 20, connects to 11 communities
- [[limits]] - degree 16, connects to 10 communities
- [[vec.h]] - degree 36, connects to 9 communities
- [[ivec.h]] - degree 31, connects to 9 communities
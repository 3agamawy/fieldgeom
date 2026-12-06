---
type: community
members: 31
---

# Edge Tessellation

**Members:** 31 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[report.cpp|src/io/report.cpp]]: 25
- names from outside the repository: 3
- [[importer.cpp|src/io/importer.cpp]]: 1
- [[source.cpp|src/io/source.cpp]]: 1
- [[report_test.cpp|tests/report_test.cpp]]: 1
<!-- context:end -->

## Members
- [[F3 a solid names itself by a content id, the SHA-256 of a canonical dump of everything its answers depend on]] - rationale - docs/DECISIONS.md
- [[array_6]] - concept
- [[brepcheck.h]] - code - include/fieldgeom/brep/check.h
- [[brepmodel.h]] - code - include/fieldgeom/brep/model.h
- [[core_test.cpp]] - code - tests/core_test.cpp
- [[cstddef]] - concept
- [[face_set.h]] - code - include/fieldgeom/brep/face_set.h
- [[face_set_data.h]] - code - src/brep/face_set_data.h
- [[importer.h]] - code - include/fieldgeom/io/importer.h
- [[ivec.h]] - code - include/fieldgeom/core/ivec.h
- [[job.h]] - code - include/fieldgeom/core/job.h
- [[json_value.h]] - code - include/fieldgeom/core/json_value.h
- [[kernel.h]] - code - include/fieldgeom/brep/kernel.h
- [[limits]] - concept
- [[part21.h]] - code - include/fieldgeom/step/part21.h
- [[part21_test.cpp]] - code - tests/part21_test.cpp
- [[primitive.h]] - code - include/fieldgeom/prim/primitive.h
- [[query.cpp]] - code - src/query/query.cpp
- [[reader.h]] - code - include/fieldgeom/step/reader.h
- [[reader_impl.h]] - code - src/step/reader_impl.h
- [[schema.h]] - code - src/step/schema.h
- [[sha256.h]] - code - include/fieldgeom/core/sha256.h
- [[shape.cpp]] - code - src/graph/shape.cpp
- [[source.h]] - code - include/fieldgeom/io/source.h
- [[span_15]] - concept
- [[spline_test.cpp]] - code - tests/spline_test.cpp
- [[string_view_32]] - concept
- [[unordered_map_3]] - concept
- [[unordered_set_1]] - concept
- [[utility]] - concept
- [[vec.h]] - code - include/fieldgeom/core/vec.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Edge_Tessellation
SORT file.name ASC
```

## Connections to other communities
- 60 edges to [[_COMMUNITY_Community 43]]
- 38 edges to [[_COMMUNITY_Community 111]]
- 32 edges to [[_COMMUNITY_Damage Records]]
- 14 edges to [[_COMMUNITY_Community 10]]
- 13 edges to [[_COMMUNITY_Community 61]]
- 12 edges to [[_COMMUNITY_Community 41]]
- 11 edges to [[_COMMUNITY_Community 21]]
- 10 edges to [[_COMMUNITY_Community 69]]
- 9 edges to [[_COMMUNITY_STEP Attribute Names]]
- 9 edges to [[_COMMUNITY_Expected Face Loops]]
- 9 edges to [[_COMMUNITY_Community 128]]
- 8 edges to [[_COMMUNITY_Community 27]]
- 7 edges to [[_COMMUNITY_Community 33]]
- 7 edges to [[_COMMUNITY_Community 8]]
- 6 edges to [[_COMMUNITY_Community 24]]
- 6 edges to [[_COMMUNITY_Assembly Reader]]
- 6 edges to [[_COMMUNITY_Community 36]]
- 6 edges to [[_COMMUNITY_Community 26]]
- 5 edges to [[_COMMUNITY_Community 56]]
- 5 edges to [[_COMMUNITY_Diagnostics Test Helpers]]
- 5 edges to [[_COMMUNITY_Community 11]]
- 5 edges to [[_COMMUNITY_Community 75]]
- 5 edges to [[_COMMUNITY_Community 16]]
- 5 edges to [[_COMMUNITY_Community 143]]
- 4 edges to [[_COMMUNITY_Community 57]]
- 4 edges to [[_COMMUNITY_Community 19]]
- 4 edges to [[_COMMUNITY_Community 124]]
- 4 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 4 edges to [[_COMMUNITY_Community 100]]
- 4 edges to [[_COMMUNITY_B-spline Forms]]
- 3 edges to [[_COMMUNITY_Community 68]]
- 3 edges to [[_COMMUNITY_Community 55]]
- 3 edges to [[_COMMUNITY_Community 107]]
- 3 edges to [[_COMMUNITY_API Tests]]
- 3 edges to [[_COMMUNITY_Community 77]]
- 3 edges to [[_COMMUNITY_Community 122]]
- 3 edges to [[_COMMUNITY_CLI Tests]]
- 3 edges to [[_COMMUNITY_JSON Writer]]
- 3 edges to [[_COMMUNITY_Community 13]]
- 3 edges to [[_COMMUNITY_Community 141]]
- 2 edges to [[_COMMUNITY_Community 85]]
- 2 edges to [[_COMMUNITY_Diagnostic Record]]
- 2 edges to [[_COMMUNITY_Community 154]]
- 2 edges to [[_COMMUNITY_Community 88]]
- 2 edges to [[_COMMUNITY_Community 138]]
- 2 edges to [[_COMMUNITY_Community 52]]
- 2 edges to [[_COMMUNITY_Diagnostic Severity]]
- 2 edges to [[_COMMUNITY_Community 91]]
- 2 edges to [[_COMMUNITY_B-rep Topology Types]]
- 2 edges to [[_COMMUNITY_Explainer Pages]]
- 1 edge to [[_COMMUNITY_Community 6]]
- 1 edge to [[_COMMUNITY_Community 166]]
- 1 edge to [[_COMMUNITY_Community 134]]
- 1 edge to [[_COMMUNITY_Community 2]]
- 1 edge to [[_COMMUNITY_Fixture Solid Builders]]
- 1 edge to [[_COMMUNITY_Community 167]]
- 1 edge to [[_COMMUNITY_Community 174]]
- 1 edge to [[_COMMUNITY_Community 161]]
- 1 edge to [[_COMMUNITY_Community 155]]
- 1 edge to [[_COMMUNITY_Community 175]]
- 1 edge to [[_COMMUNITY_Community 156]]
- 1 edge to [[_COMMUNITY_Community 145]]
- 1 edge to [[_COMMUNITY_Community 133]]
- 1 edge to [[_COMMUNITY_Community 54]]
- 1 edge to [[_COMMUNITY_Community 117]]
- 1 edge to [[_COMMUNITY_Community 62]]
- 1 edge to [[_COMMUNITY_Community 71]]
- 1 edge to [[_COMMUNITY_Community 46]]
- 1 edge to [[_COMMUNITY_Community 129]]
- 1 edge to [[_COMMUNITY_Community 159]]
- 1 edge to [[_COMMUNITY_Fixture Part Writers]]

## Top bridge nodes
- [[spline_test.cpp]] - degree 41, connects to 11 communities
- [[importer.h]] - degree 39, connects to 11 communities
- [[brepmodel.h]] - degree 37, connects to 11 communities
- [[part21_test.cpp]] - degree 27, connects to 11 communities
- [[vec.h]] - degree 35, connects to 10 communities
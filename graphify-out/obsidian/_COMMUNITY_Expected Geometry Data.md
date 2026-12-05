---
type: community
members: 13
---

# Expected Geometry Data

**Members:** 13 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_test.cpp|tests/reader_test.cpp]]: 12
- names from outside the repository: 1
<!-- context:end -->

## Members
- [[XGeo]] - code - tests/reader_test.cpp
- [[XOcc]] - code - tests/reader_test.cpp
- [[array_2]] - code
- [[frame_3]] - code - tests/reader_test.cpp
- [[id_6]] - code - tests/reader_test.cpp
- [[kind_4]] - code - tests/reader_test.cpp
- [[o]] - code - tests/reader_test.cpp
- [[params_2]] - code - tests/reader_test.cpp
- [[part_3]] - code - tests/reader_test.cpp
- [[path_4]] - code - tests/reader_test.cpp
- [[x_3]] - code - tests/reader_test.cpp
- [[y_3]] - code - tests/reader_test.cpp
- [[z_3]] - code - tests/reader_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Geometry_Data
SORT file.name ASC
```

## Connections to other communities
- 2 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 2 edges to [[_COMMUNITY_Expected Geometry Checks]]
- 1 edge to [[_COMMUNITY_Expected Part Data]]
- 1 edge to [[_COMMUNITY_Generated-File Test Cases]]
- 1 edge to [[_COMMUNITY_Expected Face Loops]]

## Top bridge nodes
- [[XGeo]] - degree 13, connects to 4 communities
- [[XOcc]] - degree 6, connects to 2 communities
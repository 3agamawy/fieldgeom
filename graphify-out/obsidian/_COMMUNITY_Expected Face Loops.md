---
type: community
members: 13
---

# Expected Face Loops

**Members:** 13 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_test.cpp|tests/reader_test.cpp]]: 12
- names from outside the repository: 1
<!-- context:end -->

## Members
- [[XCoEdge]] - code - tests/reader_test.cpp
- [[XFace]] - code - tests/reader_test.cpp
- [[XLoop]] - code - tests/reader_test.cpp
- [[coedges_1]] - code - tests/reader_test.cpp
- [[edge_4]] - code - tests/reader_test.cpp
- [[id_9]] - code - tests/reader_test.cpp
- [[loops_2]] - code - tests/reader_test.cpp
- [[reversed_1]] - code - tests/reader_test.cpp
- [[same_1]] - code - tests/reader_test.cpp
- [[same_cycle()]] - code - tests/reader_test.cpp
- [[surface_6]] - code - tests/reader_test.cpp
- [[uint64_t_20]] - code
- [[vertex_3]] - code - tests/reader_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Face_Loops
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Expected Geometry Checks]]
- 4 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 2 edges to [[_COMMUNITY_Expected Part Data]]
- 1 edge to [[_COMMUNITY_B-rep Topology Types]]
- 1 edge to [[_COMMUNITY_Community 30]]
- 1 edge to [[_COMMUNITY_Expected Shell Data]]
- 1 edge to [[_COMMUNITY_Expected Solid Data]]
- 1 edge to [[_COMMUNITY_Community 107]]
- 1 edge to [[_COMMUNITY_Expected Edge Data]]
- 1 edge to [[_COMMUNITY_Community 55]]
- 1 edge to [[_COMMUNITY_Expected Geometry Data]]

## Top bridge nodes
- [[uint64_t_20]] - degree 11, connects to 8 communities
- [[same_cycle()]] - degree 5, connects to 4 communities
- [[XFace]] - degree 9, connects to 3 communities
- [[XLoop]] - degree 8, connects to 2 communities
- [[XCoEdge]] - degree 5, connects to 1 community
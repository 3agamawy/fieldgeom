---
type: community
members: 7
---

# Expected Solid Data

**Members:** 7 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_test.cpp|tests/reader_test.cpp]]: 7
<!-- context:end -->

## Members
- [[XSolid]] - code - tests/reader_test.cpp
- [[box_max]] - code - tests/reader_test.cpp
- [[box_min]] - code - tests/reader_test.cpp
- [[has_box]] - code - tests/reader_test.cpp
- [[id_1]] - code - tests/reader_test.cpp
- [[name_1]] - code - tests/reader_test.cpp
- [[shells]] - code - tests/reader_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Solid_Data
SORT file.name ASC
```

## Connections to other communities
- 2 edges to [[_COMMUNITY_Expected Face Loops]]
- 1 edge to [[_COMMUNITY_Expected Part Data]]
- 1 edge to [[_COMMUNITY_Expected Shell Data]]
- 1 edge to [[_COMMUNITY_Expected Geometry Checks]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]

## Top bridge nodes
- [[XSolid]] - degree 12, connects to 5 communities
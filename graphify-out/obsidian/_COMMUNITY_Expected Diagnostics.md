---
type: community
members: 6
---

# Expected Diagnostics

**Members:** 6 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_test.cpp|tests/reader_test.cpp]]: 5
- names from outside the repository: 1
<!-- context:end -->

## Members
- [[XDiag]] - code - tests/reader_test.cpp
- [[code]] - code - tests/reader_test.cpp
- [[id_2]] - code - tests/reader_test.cpp
- [[line]] - code - tests/reader_test.cpp
- [[n]] - code - tests/reader_test.cpp
- [[uint32_t_1]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Diagnostics
SORT file.name ASC
```

## Connections to other communities
- 1 edge to [[_COMMUNITY_Expected Shell Data]]
- 1 edge to [[_COMMUNITY_Expected Face Loops]]
- 1 edge to [[_COMMUNITY_Generated-File Test Cases]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Expected Geometry Checks]]

## Top bridge nodes
- [[XDiag]] - degree 8, connects to 3 communities
- [[uint32_t_1]] - degree 3, connects to 2 communities
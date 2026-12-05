---
type: community
members: 8
---

# Expected Edge Data

**Members:** 8 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_test.cpp|tests/reader_test.cpp]]: 8
<!-- context:end -->

## Members
- [[XEdge]] - code - tests/reader_test.cpp
- [[curve_2]] - code - tests/reader_test.cpp
- [[id]] - code - tests/reader_test.cpp
- [[same]] - code - tests/reader_test.cpp
- [[t0_1]] - code - tests/reader_test.cpp
- [[t1_1]] - code - tests/reader_test.cpp
- [[v0_1]] - code - tests/reader_test.cpp
- [[v1_1]] - code - tests/reader_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Edge_Data
SORT file.name ASC
```

## Connections to other communities
- 1 edge to [[_COMMUNITY_Expected Part Data]]
- 1 edge to [[_COMMUNITY_Expected Face Loops]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]

## Top bridge nodes
- [[XEdge]] - degree 10, connects to 3 communities
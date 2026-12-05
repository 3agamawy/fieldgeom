---
type: community
members: 15
---

# Expected Part Data

**Members:** 15 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_test.cpp|tests/reader_test.cpp]]: 15
<!-- context:end -->

## Members
- [[XPart]] - code - tests/reader_test.cpp
- [[XVertex]] - code - tests/reader_test.cpp
- [[angle]] - code - tests/reader_test.cpp
- [[curves_1]] - code - tests/reader_test.cpp
- [[edges_5]] - code - tests/reader_test.cpp
- [[faces_5]] - code - tests/reader_test.cpp
- [[id_4]] - code - tests/reader_test.cpp
- [[length]] - code - tests/reader_test.cpp
- [[measured]] - code - tests/reader_test.cpp
- [[name_15]] - code - tests/reader_test.cpp
- [[p]] - code - tests/reader_test.cpp
- [[solids_5]] - code - tests/reader_test.cpp
- [[stated_1]] - code - tests/reader_test.cpp
- [[surfaces_1]] - code - tests/reader_test.cpp
- [[vertices_3]] - code - tests/reader_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Part_Data
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Expected Geometry Checks]]
- 2 edges to [[_COMMUNITY_Expected Face Loops]]
- 2 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Generated-File Test Cases]]
- 1 edge to [[_COMMUNITY_Expected Geometry Data]]
- 1 edge to [[_COMMUNITY_Expected Edge Data]]
- 1 edge to [[_COMMUNITY_Expected Solid Data]]

## Top bridge nodes
- [[XPart]] - degree 20, connects to 7 communities
- [[XVertex]] - degree 6, connects to 3 communities
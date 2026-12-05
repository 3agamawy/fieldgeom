---
type: community
members: 13
---

# Expected Geometry Checks

**Members:** 13 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_test.cpp|tests/reader_test.cpp]]: 11
- names from outside the repository: 2
<!-- context:end -->

## Members
- [[XV3]] - code - tests/reader_test.cpp
- [[by_entity()]] - code - tests/reader_test.cpp
- [[expect_geometry()]] - code - tests/reader_test.cpp
- [[expect_part()]] - code - tests/reader_test.cpp
- [[expect_vec()]] - code - tests/reader_test.cpp
- [[is_zero()]] - code - tests/reader_test.cpp
- [[map_1]] - code
- [[scale_of()]] - code - tests/reader_test.cpp
- [[vector_23]] - code
- [[within_ulp()]] - code - tests/reader_test.cpp
- [[x_2]] - code - tests/reader_test.cpp
- [[y_2]] - code - tests/reader_test.cpp
- [[z_2]] - code - tests/reader_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Geometry_Checks
SORT file.name ASC
```

## Connections to other communities
- 8 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 4 edges to [[_COMMUNITY_Expected Face Loops]]
- 3 edges to [[_COMMUNITY_Expected Part Data]]
- 3 edges to [[_COMMUNITY_Generated-File Test Cases]]
- 2 edges to [[_COMMUNITY_Expected Solid Data]]
- 2 edges to [[_COMMUNITY_Expected Geometry Data]]
- 2 edges to [[_COMMUNITY_Importer Tests]]
- 1 edge to [[_COMMUNITY_Part Record]]
- 1 edge to [[_COMMUNITY_Vectors and Frames]]
- 1 edge to [[_COMMUNITY_Expected Shell Data]]
- 1 edge to [[_COMMUNITY_Expected Diagnostics]]

## Top bridge nodes
- [[expect_part()]] - degree 10, connects to 6 communities
- [[vector_23]] - degree 9, connects to 5 communities
- [[XV3]] - degree 10, connects to 4 communities
- [[expect_vec()]] - degree 8, connects to 3 communities
- [[by_entity()]] - degree 7, connects to 3 communities
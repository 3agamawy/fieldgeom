---
type: community
members: 20
---

# Community 169

**Members:** 20 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Criterion 23 passes the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused]] - concept - docs/reports/P2.md
- [[Determinism]] - code
- [[F14 determinism is checked against stored digests, written by one compiler and checked by both]] - rationale - docs/DECISIONS.md
- [[H2 a number is written in the shortest form that reads back to the same float64, and minus zero as -0]] - rationale - docs/DECISIONS.md
- [[H8 the shape file has no checksum; a changed digit gives another valid shape]] - rationale - docs/DECISIONS.md
- [[Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one]] - concept - docs/reports/P2.md
- [[P2 criterion 23 a saved shape reads back as the same shape]] - concept - docs/specs/P2.md
- [[Status_5]] - code
- [[TEST()_8]] - code - tests/determinism_test.cpp
- [[TheFieldIsTheSameBitsOnEveryRunWithAnyThreadsAndFromBothCompilers]] - code
- [[bit]] - concept
- [[determinism_test.cpp]] - code - tests/determinism_test.cpp
- [[digest_of()]] - code - tests/determinism_test.cpp
- [[points_around()]] - code - tests/determinism_test.cpp
- [[put()_1]] - code - tests/determinism_test.cpp
- [[shape_test.cpp]] - code - tests/shape_test.cpp
- [[string_27]] - code
- [[uint64_t_14]] - code
- [[update_wanted()]] - code - tests/determinism_test.cpp
- [[vector_30]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_169
SORT file.name ASC
```

## Connections to other communities
- 11 edges to [[_COMMUNITY_Community 110]]
- 8 edges to [[_COMMUNITY_Community 58]]
- 8 edges to [[_COMMUNITY_Community 48]]
- 6 edges to [[_COMMUNITY_Community 40]]
- 6 edges to [[_COMMUNITY_Community 87]]
- 3 edges to [[_COMMUNITY_Community 151]]
- 2 edges to [[_COMMUNITY_Community 6]]
- 2 edges to [[_COMMUNITY_Community 17]]
- 1 edge to [[_COMMUNITY_Community 116]]
- 1 edge to [[_COMMUNITY_Community 25]]
- 1 edge to [[_COMMUNITY_Community 167]]
- 1 edge to [[_COMMUNITY_Community 31]]

## Top bridge nodes
- [[shape_test.cpp]] - degree 27, connects to 5 communities
- [[determinism_test.cpp]] - degree 24, connects to 5 communities
- [[put()_1]] - degree 9, connects to 3 communities
- [[digest_of()]] - degree 7, connects to 2 communities
- [[points_around()]] - degree 6, connects to 2 communities
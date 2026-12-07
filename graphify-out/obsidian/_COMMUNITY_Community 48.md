---
type: community
members: 10
---

# Community 48

**Members:** 10 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Criterion 23 passes the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused]] - concept - docs/reports/P2.md
- [[H2 a number is written in the shortest form that reads back to the same float64, and minus zero as -0]] - rationale - docs/DECISIONS.md
- [[H8 the shape file has no checksum; a changed digit gives another valid shape]] - rationale - docs/DECISIONS.md
- [[Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one]] - concept - docs/reports/P2.md
- [[P2 criterion 23 a saved shape reads back as the same shape]] - concept - docs/specs/P2.md
- [[Sha256Sha256()]] - code - src/core/sha256.cpp
- [[bit]] - concept
- [[sha256.cpp]] - code - src/core/sha256.cpp
- [[shape_test.cpp]] - code - tests/shape_test.cpp
- [[sstream]] - concept

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_48
SORT file.name ASC
```

## Connections to other communities
- 9 edges to [[_COMMUNITY_Community 87]]
- 8 edges to [[_COMMUNITY_Community 58]]
- 8 edges to [[_COMMUNITY_Community 40]]
- 5 edges to [[_COMMUNITY_Community 110]]
- 4 edges to [[_COMMUNITY_Community 151]]
- 2 edges to [[_COMMUNITY_Community 137]]
- 2 edges to [[_COMMUNITY_Community 31]]
- 1 edge to [[_COMMUNITY_Community 41]]
- 1 edge to [[_COMMUNITY_Community 145]]
- 1 edge to [[_COMMUNITY_Community 91]]
- 1 edge to [[_COMMUNITY_Community 82]]
- 1 edge to [[_COMMUNITY_Community 156]]

## Top bridge nodes
- [[sstream]] - degree 12, connects to 6 communities
- [[shape_test.cpp]] - degree 27, connects to 5 communities
- [[sha256.cpp]] - degree 9, connects to 4 communities
- [[bit]] - degree 4, connects to 2 communities
- [[P2 criterion 23 a saved shape reads back as the same shape]] - degree 4, connects to 1 community
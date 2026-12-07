---
type: community
members: 7
---

# Community 116

**Members:** 7 nodes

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
- [[bit]] - concept
- [[shape_test.cpp]] - code - tests/shape_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_116
SORT file.name ASC
```

## Connections to other communities
- 8 edges to [[_COMMUNITY_Community 58]]
- 5 edges to [[_COMMUNITY_Community 86]]
- 5 edges to [[_COMMUNITY_Community 40]]
- 3 edges to [[_COMMUNITY_Community 48]]
- 2 edges to [[_COMMUNITY_Community 87]]
- 1 edge to [[_COMMUNITY_Community 107]]
- 1 edge to [[_COMMUNITY_Community 25]]
- 1 edge to [[_COMMUNITY_Community 104]]
- 1 edge to [[_COMMUNITY_Community 31]]

## Top bridge nodes
- [[shape_test.cpp]] - degree 27, connects to 6 communities
- [[bit]] - degree 4, connects to 3 communities
- [[P2 criterion 23 a saved shape reads back as the same shape]] - degree 4, connects to 1 community
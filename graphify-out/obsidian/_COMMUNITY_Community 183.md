---
type: community
members: 3
---

# Community 183

**Members:** 3 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[As built in step 2 the volume of a bound-only face is one box]] - concept - docs/ARCHITECTURE.md
- [[F1 a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5]] - rationale - docs/DECISIONS.md
- [[F2 a face on a surface of revolution or extrusion gets no box; its solid has no answer and face_set.unbounded says so]] - rationale - docs/DECISIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_183
SORT file.name ASC
```

## Connections to other communities
- 1 edge to [[_COMMUNITY_Community 116]]

## Top bridge nodes
- [[F1 a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5]] - degree 3, connects to 1 community
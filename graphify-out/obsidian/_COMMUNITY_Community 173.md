---
type: community
members: 6
---

# Community 173

**Members:** 6 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A slice has four layers distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown)]] - concept - apps/fg/view_page.html
- [[F12 what fg probe prints value, side, error bound, status, gradient, the name of the surface, the closest point]] - rationale - docs/DECISIONS.md
- [[F13 slices in fg view 5 planes per axis by default, 81 samples on the longer side, reaching 15% beyond the model]] - rationale - docs/DECISIONS.md
- [[Slices cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them]] - concept - apps/fg/view_page.html
- [[The read-out under the pointer point, distance, error bound, status, and the part and face or the graph node that is nearest]] - concept - apps/fg/view_page.html
- [[plan_slices()]] - code - apps/fg/view_slices.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_173
SORT file.name ASC
```

## Connections to other communities
- 1 edge to [[_COMMUNITY_Community 142]]
- 1 edge to [[_COMMUNITY_Community 132]]
- 1 edge to [[_COMMUNITY_Community 143]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Community 33]]
- 1 edge to [[_COMMUNITY_JSON Writer]]

## Top bridge nodes
- [[plan_slices()]] - degree 6, connects to 4 communities
- [[Slices cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them]] - degree 5, connects to 1 community
- [[F12 what fg probe prints value, side, error bound, status, gradient, the name of the surface, the closest point]] - degree 2, connects to 1 community
---
type: community
members: 4
---

# Placement Result

**Members:** 4 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_impl.h|src/step/reader_impl.h]]: 4
<!-- context:end -->

## Members
- [[Failed]] - code - src/step/reader_impl.h
- [[Ok]] - code - src/step/reader_impl.h
- [[Placement_1]] - code - src/step/reader_impl.h
- [[Unsupported]] - code - src/step/reader_impl.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Placement_Result
SORT file.name ASC
```

## Connections to other communities
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Geometry Reader]]

## Top bridge nodes
- [[Placement_1]] - degree 5, connects to 2 communities
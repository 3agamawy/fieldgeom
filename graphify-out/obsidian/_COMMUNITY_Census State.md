---
type: community
members: 5
---

# Census State

**Members:** 5 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_impl.h|src/step/reader_impl.h]]: 5
<!-- context:end -->

## Members
- [[Ignored]] - code - src/step/reader_impl.h
- [[Reported]] - code - src/step/reader_impl.h
- [[State]] - code - src/step/reader_impl.h
- [[Unseen]] - code - src/step/reader_impl.h
- [[Used]] - code - src/step/reader_impl.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Census_State
SORT file.name ASC
```

## Connections to other communities
- 1 edge to [[_COMMUNITY_Reader Core]]

## Top bridge nodes
- [[State]] - degree 5, connects to 1 community
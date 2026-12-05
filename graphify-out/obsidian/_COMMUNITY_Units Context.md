---
type: community
members: 4
---

# Units Context

**Members:** 4 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_impl.h|src/step/reader_impl.h]]: 3
- names from outside the repository: 1
<!-- context:end -->

## Members
- [[Context_2]] - code - src/step/reader_impl.h
- [[Units_4]] - code
- [[stated]] - code - src/step/reader_impl.h
- [[units_3]] - code - src/step/reader_impl.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Units_Context
SORT file.name ASC
```

## Connections to other communities
- 1 edge to [[_COMMUNITY_Reader Core]]

## Top bridge nodes
- [[Context_2]] - degree 4, connects to 1 community
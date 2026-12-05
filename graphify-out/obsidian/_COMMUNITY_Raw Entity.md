---
type: community
members: 4
---

# Raw Entity

**Members:** 4 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[schema.cpp|src/step/schema.cpp]]: 4
<!-- context:end -->

## Members
- [[RawEntity]] - code - src/step/schema.cpp
- [[attrs_1]] - code - src/step/schema.cpp
- [[name_4]] - code - src/step/schema.cpp
- [[supers]] - code - src/step/schema.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Raw_Entity
SORT file.name ASC
```

## Connections to other communities
- 1 edge to [[_COMMUNITY_Schema Classification]]

## Top bridge nodes
- [[RawEntity]] - degree 4, connects to 1 community
---
type: community
members: 8
---

# Entity Lookup

**Members:** 8 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[schema.h|src/step/schema.h]]: 6
- [[reader.cpp|src/step/reader.cpp]]: 1
- [[reader_impl.h|src/step/reader_impl.h]]: 1
<!-- context:end -->

## Members
- [[dot-info()_3]] - code - src/step/schema.h
- [[dot-is_a()]] - code - src/step/schema.h
- [[dot-offset()]] - code - src/step/schema.h
- [[dot-principal()]] - code - src/step/reader_impl.h
- [[Ent]] - code - src/step/schema.h
- [[None]] - code - src/step/schema.h
- [[Readeris()]] - code - src/step/reader.cpp
- [[role_1]] - code - src/step/schema.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Entity_Lookup
SORT file.name ASC
```

## Connections to other communities
- 6 edges to [[_COMMUNITY_Entity Schema Table]]
- 4 edges to [[_COMMUNITY_Exchange-File Records]]
- 3 edges to [[_COMMUNITY_Reader Core]]
- 3 edges to [[_COMMUNITY_Reader Main Pass]]
- 3 edges to [[_COMMUNITY_Schema Classification]]
- 2 edges to [[_COMMUNITY_Geometry Reader]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]

## Top bridge nodes
- [[Ent]] - degree 14, connects to 6 communities
- [[Readeris()]] - degree 7, connects to 4 communities
- [[dot-offset()]] - degree 4, connects to 3 communities
- [[dot-info()_3]] - degree 4, connects to 2 communities
- [[dot-principal()]] - degree 3, connects to 2 communities
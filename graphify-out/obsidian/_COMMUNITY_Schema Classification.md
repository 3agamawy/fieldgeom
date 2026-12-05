---
type: community
members: 10
---

# Schema Classification

**Members:** 10 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[schema.cpp|src/step/schema.cpp]]: 5
- [[schema.h|src/step/schema.h]]: 3
- names from outside the repository: 2
<!-- context:end -->

## Members
- [[dot-attr()]] - code - src/step/schema.h
- [[dot-classify()]] - code - src/step/schema.h
- [[dot-find()_2]] - code - src/step/schema.h
- [[SchemaSchema()]] - code - src/step/schema.cpp
- [[matches()]] - code - src/step/schema.cpp
- [[schema.cpp]] - code - src/step/schema.cpp
- [[string_view_17]] - code
- [[table_error()]] - code - src/step/schema.cpp
- [[vector_26]] - code
- [[words()]] - code - src/step/schema.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Schema_Classification
SORT file.name ASC
```

## Connections to other communities
- 5 edges to [[_COMMUNITY_Entity Schema Table]]
- 3 edges to [[_COMMUNITY_Entity Roles]]
- 3 edges to [[_COMMUNITY_Entity Lookup]]
- 2 edges to [[_COMMUNITY_Reader Main Pass]]
- 2 edges to [[_COMMUNITY_Exchange-File Records]]
- 1 edge to [[_COMMUNITY_Raw Entity]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_fg Tool Build]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Library Sources and Version]]

## Top bridge nodes
- [[schema.cpp]] - degree 16, connects to 9 communities
- [[dot-classify()]] - degree 9, connects to 4 communities
- [[dot-attr()]] - degree 7, connects to 3 communities
- [[dot-find()_2]] - degree 5, connects to 2 communities
- [[string_view_17]] - degree 7, connects to 1 community
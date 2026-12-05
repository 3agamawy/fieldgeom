---
type: community
members: 21
---

# Entity Schema Table

**Members:** 21 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[schema.h|src/step/schema.h]]: 12
- names from outside the repository: 7
- [[reader.cpp|src/step/reader.cpp]]: 1
- [[schema.cpp|src/step/schema.cpp]]: 1
<!-- context:end -->

## Members
- [[dot-get()_1]] - code - src/step/schema.h
- [[AttrsAttrs()]] - code - src/step/reader.cpp
- [[EntityInfo]] - code - src/step/schema.h
- [[Schema]] - code - src/step/schema.h
- [[Schemaget()]] - code - src/step/schema.cpp
- [[ancestors]] - code - src/step/schema.h
- [[array_1]] - code
- [[attrs_2]] - code - src/step/schema.h
- [[by_name_]] - code - src/step/schema.h
- [[entities_]] - code - src/step/schema.h
- [[label]] - code - src/step/schema.h
- [[layout]] - code - src/step/schema.h
- [[name_11]] - code - src/step/schema.h
- [[pair_1]] - code
- [[role_2]] - code - src/step/schema.h
- [[string_view_10]] - code
- [[supers_1]] - code - src/step/schema.h
- [[uint16_t_1]] - code
- [[uint64_t_6]] - code
- [[unordered_map_1]] - code
- [[vector_16]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Entity_Schema_Table
SORT file.name ASC
```

## Connections to other communities
- 6 edges to [[_COMMUNITY_Entity Lookup]]
- 5 edges to [[_COMMUNITY_Schema Classification]]
- 4 edges to [[_COMMUNITY_Reader Main Pass]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Entity Roles]]
- 1 edge to [[_COMMUNITY_Format Sources and Process]]

## Top bridge nodes
- [[Schema]] - degree 19, connects to 6 communities
- [[EntityInfo]] - degree 18, connects to 3 communities
- [[AttrsAttrs()]] - degree 3, connects to 2 communities
- [[string_view_10]] - degree 3, connects to 1 community
- [[Schemaget()]] - degree 2, connects to 1 community
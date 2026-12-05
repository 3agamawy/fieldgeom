---
type: community
members: 10
---

# Entity Roles

**Members:** 10 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[schema.h|src/step/schema.h]]: 6
- [[schema.cpp|src/step/schema.cpp]]: 4
<!-- context:end -->

## Members
- [[Deferred_1]] - code - src/step/schema.h
- [[Ignored_4]] - code - src/step/schema.h
- [[Known]] - code - src/step/schema.h
- [[RawClass]] - code - src/step/schema.cpp
- [[Role]] - code - src/step/schema.h
- [[Unknown_1]] - code - src/step/schema.h
- [[Unsupported_4]] - code - src/step/schema.h
- [[label_1]] - code - src/step/schema.cpp
- [[pattern]] - code - src/step/schema.cpp
- [[role_3]] - code - src/step/schema.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Entity_Roles
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Schema Classification]]
- 1 edge to [[_COMMUNITY_Entity Schema Table]]
- 1 edge to [[_COMMUNITY_Exchange-File Records]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]

## Top bridge nodes
- [[Role]] - degree 10, connects to 4 communities
- [[RawClass]] - degree 6, connects to 1 community
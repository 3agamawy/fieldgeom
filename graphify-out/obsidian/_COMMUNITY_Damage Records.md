---
type: community
members: 11
---

# Damage Records

**Members:** 11 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[source.h|include/fieldgeom/io/source.h]]: 5
- names from outside the repository: 4
- [[source.cpp|src/io/source.cpp]]: 2
<!-- context:end -->

## Members
- [[dot-name()_1]] - code - include/fieldgeom/io/source.h
- [[dot-name()_2]] - code - include/fieldgeom/io/source.h
- [[dot-read_at()_2]] - code - include/fieldgeom/io/source.h
- [[FileSourceread_at()]] - code - src/io/source.cpp
- [[MemorySource]] - code - include/fieldgeom/io/source.h
- [[MemorySourceread_at()]] - code - src/io/source.cpp
- [[bytes__2]] - code - include/fieldgeom/io/source.h
- [[size_t_17]] - code
- [[span_12]] - code
- [[string_64]] - code
- [[uint64_t_34]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Damage_Records
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 121]]
- 2 edges to [[_COMMUNITY_Community 68]]
- 2 edges to [[_COMMUNITY_Community 87]]
- 1 edge to [[_COMMUNITY_Community 71]]
- 1 edge to [[_COMMUNITY_Community 48]]

## Top bridge nodes
- [[MemorySource]] - degree 9, connects to 4 communities
- [[FileSourceread_at()]] - degree 5, connects to 2 communities
- [[MemorySourceread_at()]] - degree 5, connects to 1 community
- [[string_64]] - degree 4, connects to 1 community
- [[uint64_t_34]] - degree 3, connects to 1 community
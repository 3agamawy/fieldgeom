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
- [[size_t_32]] - code
- [[span_24]] - code
- [[string_88]] - code
- [[uint64_t_40]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Damage_Records
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 238]]
- 3 edges to [[_COMMUNITY_Community 137]]
- 2 edges to [[_COMMUNITY_Community 150]]
- 1 edge to [[_COMMUNITY_Community 71]]

## Top bridge nodes
- [[MemorySource]] - degree 9, connects to 4 communities
- [[FileSourceread_at()]] - degree 5, connects to 2 communities
- [[MemorySourceread_at()]] - degree 5, connects to 1 community
- [[string_88]] - degree 4, connects to 1 community
- [[uint64_t_40]] - degree 3, connects to 1 community
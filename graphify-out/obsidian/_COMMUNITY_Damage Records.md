---
type: community
members: 20
---

# Damage Records

**Members:** 20 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_test.cpp|tests/reader_test.cpp]]: 15
- names from outside the repository: 4
<!-- context:end -->

## Members
- [[dot-FileSource()]] - code - include/fieldgeom/io/source.h
- [[dot-name()_1]] - code - include/fieldgeom/io/source.h
- [[dot-name()_2]] - code - include/fieldgeom/io/source.h
- [[dot-ok()]] - code - include/fieldgeom/io/source.h
- [[dot-operator=()_2]] - code - include/fieldgeom/io/source.h
- [[dot-read_at()_1]] - code - include/fieldgeom/io/source.h
- [[dot-read_at()_2]] - code - include/fieldgeom/io/source.h
- [[dot-size()_2]] - code - include/fieldgeom/io/source.h
- [[dot-size()_3]] - code - include/fieldgeom/io/source.h
- [[FileSource]] - code - include/fieldgeom/io/source.h
- [[FileSourceread_at()]] - code - src/io/source.cpp
- [[MemorySource]] - code - include/fieldgeom/io/source.h
- [[MemorySourceread_at()]] - code - src/io/source.cpp
- [[bytes__2]] - code - include/fieldgeom/io/source.h
- [[file_]] - code - include/fieldgeom/io/source.h
- [[size_t_17]] - code
- [[span_13]] - code
- [[string_64]] - code
- [[uint64_t_33]] - code
- [[uint64_t_34]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Damage_Records
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 82]]
- 3 edges to [[_COMMUNITY_Community 68]]
- 2 edges to [[_COMMUNITY_Community 71]]

## Top bridge nodes
- [[FileSource]] - degree 13, connects to 3 communities
- [[MemorySource]] - degree 9, connects to 3 communities
- [[FileSourceread_at()]] - degree 5, connects to 1 community
- [[MemorySourceread_at()]] - degree 5, connects to 1 community
- [[uint64_t_34]] - degree 3, connects to 1 community
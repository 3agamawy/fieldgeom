---
type: community
members: 20
---

# Byte Sources

**Members:** 20 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[source.h|include/fieldgeom/io/source.h]]: 13
- names from outside the repository: 5
- [[source.cpp|src/io/source.cpp]]: 2
<!-- context:end -->

## Members
- [[dot-FileSource()]] - code - include/fieldgeom/io/source.h
- [[dot-name()_1]] - code - include/fieldgeom/io/source.h
- [[dot-name()_2]] - code - include/fieldgeom/io/source.h
- [[dot-ok()]] - code - include/fieldgeom/io/source.h
- [[dot-operator=()_1]] - code - include/fieldgeom/io/source.h
- [[dot-read_at()_1]] - code - include/fieldgeom/io/source.h
- [[dot-read_at()_2]] - code - include/fieldgeom/io/source.h
- [[dot-size()_1]] - code - include/fieldgeom/io/source.h
- [[dot-size()_2]] - code - include/fieldgeom/io/source.h
- [[FileSource]] - code - include/fieldgeom/io/source.h
- [[FileSourceread_at()]] - code - src/io/source.cpp
- [[MemorySource]] - code - include/fieldgeom/io/source.h
- [[MemorySourceread_at()]] - code - src/io/source.cpp
- [[bytes_]] - code - include/fieldgeom/io/source.h
- [[file_]] - code - include/fieldgeom/io/source.h
- [[size_t_3]] - code
- [[span_2]] - code
- [[string_13]] - code
- [[uint64_t_8]] - code
- [[uint64_t_9]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Byte_Sources
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Importer Interface]]
- 2 edges to [[_COMMUNITY_Core Unit Tests]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_Library Sources and Version]]

## Top bridge nodes
- [[FileSource]] - degree 13, connects to 3 communities
- [[MemorySource]] - degree 9, connects to 3 communities
- [[FileSourceread_at()]] - degree 5, connects to 1 community
- [[MemorySourceread_at()]] - degree 5, connects to 1 community
- [[uint64_t_9]] - degree 3, connects to 1 community
---
type: community
members: 20
---

# Diagnostic Record

**Members:** 20 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_test.cpp|tests/reader_test.cpp]]: 13
- names from outside the repository: 3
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
- [[size_t_15]] - code
- [[span_13]] - code
- [[string_61]] - code
- [[uint64_t_32]] - code
- [[uint64_t_33]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Diagnostic_Record
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Community 77]]
- 2 edges to [[_COMMUNITY_B-spline Forms]]
- 2 edges to [[_COMMUNITY_Edge Tessellation]]
- 2 edges to [[_COMMUNITY_Community 128]]

## Top bridge nodes
- [[FileSource]] - degree 13, connects to 3 communities
- [[MemorySource]] - degree 9, connects to 3 communities
- [[FileSourceread_at()]] - degree 5, connects to 1 community
- [[MemorySourceread_at()]] - degree 5, connects to 1 community
- [[uint64_t_33]] - degree 3, connects to 1 community
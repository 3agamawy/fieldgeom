---
type: community
members: 10
---

# Fuzz Test

**Members:** 10 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 5
- [[reader_fuzz_test.cpp|tests/reader_fuzz_test.cpp]]: 4
- [[diagnostic.h|include/fieldgeom/core/diagnostic.h]]: 1
<!-- context:end -->

## Members
- [[dot-has_errors()]] - code - include/fieldgeom/core/diagnostic.h
- [[ReaderFuzz]] - code
- [[TEST()_21]] - code - tests/reader_fuzz_test.cpp
- [[TenThousandCorruptedCopiesNeitherCrashNorHang]] - code
- [[below()]] - code - tests/reader_fuzz_test.cpp
- [[corrupt()]] - code - tests/reader_fuzz_test.cpp
- [[mt19937_64_7]] - code
- [[read_file()_4]] - code - tests/reader_fuzz_test.cpp
- [[size_t_13]] - code
- [[string_50]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Fuzz_Test
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 94]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_Community 68]]
- 1 edge to [[_COMMUNITY_Community 123]]
- 1 edge to [[_COMMUNITY_Community 112]]
- 1 edge to [[_COMMUNITY_Community 50]]

## Top bridge nodes
- [[dot-has_errors()]] - degree 7, connects to 6 communities
- [[TEST()_21]] - degree 6, connects to 1 community
- [[corrupt()]] - degree 5, connects to 1 community
- [[below()]] - degree 4, connects to 1 community
- [[read_file()_4]] - degree 3, connects to 1 community
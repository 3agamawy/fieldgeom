---
type: community
members: 13
---

# Fuzz Test

**Members:** 13 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 6
- [[reader_fuzz_test.cpp|tests/reader_fuzz_test.cpp]]: 5
- [[reportsP1|docs/reports/P1.md]]: 1
- [[specsP1|docs/specs/P1.md]]: 1
<!-- context:end -->

## Members
- [[10,000 corrupted copies no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s]] - concept - docs/reports/P1.md
- [[P1 criterion 2 damaged input (10,000 randomly corrupted copies, no crash and no hang)]] - concept - docs/specs/P1.md
- [[ReaderFuzz]] - code
- [[TEST()_15]] - code - tests/reader_fuzz_test.cpp
- [[TenThousandCorruptedCopiesNeitherCrashNorHang]] - code
- [[below()]] - code - tests/reader_fuzz_test.cpp
- [[corrupt()]] - code - tests/reader_fuzz_test.cpp
- [[cstdlib]] - concept
- [[mt19937_64_4]] - code
- [[read_file()_4]] - code - tests/reader_fuzz_test.cpp
- [[reader_fuzz_test.cpp]] - code - tests/reader_fuzz_test.cpp
- [[size_t_9]] - code
- [[string_34]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Fuzz_Test
SORT file.name ASC
```

## Connections to other communities
- 7 edges to [[_COMMUNITY_Core Headers and Tests]]
- 6 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 4 edges to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Community 45]]
- 1 edge to [[_COMMUNITY_Community 18]]
- 1 edge to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Step 1 Commands and Report]]

## Top bridge nodes
- [[reader_fuzz_test.cpp]] - degree 23, connects to 5 communities
- [[P1 criterion 2 damaged input (10,000 randomly corrupted copies, no crash and no hang)]] - degree 4, connects to 2 communities
- [[cstdlib]] - degree 3, connects to 2 communities
- [[TEST()_15]] - degree 6, connects to 1 community
- [[10,000 corrupted copies no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s]] - degree 3, connects to 1 community
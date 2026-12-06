---
type: community
members: 16
---

# Expected Edge Data

**Members:** 16 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[importer.h|include/fieldgeom/io/importer.h]]: 9
- [[report_test.cpp|tests/report_test.cpp]]: 5
- names from outside the repository: 2
- [[vec.h|include/fieldgeom/core/vec.h]]: 1
<!-- context:end -->

## Members
- [[dot-has_errors()]] - code - include/fieldgeom/core/diagnostic.h
- [[10,000 corrupted copies no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s]] - concept - docs/reports/P1.md
- [[Measured in December 2026 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings]] - concept - README.md
- [[P1 criterion 2 damaged input (10,000 randomly corrupted copies, no crash and no hang)]] - concept - docs/specs/P1.md
- [[P1 pass criteria results all twelve pass (184 of 184 tests on each compiler)]] - concept - docs/reports/P1.md
- [[ReaderFuzz]] - code
- [[TEST()]] - code - tests/reader_fuzz_test.cpp
- [[TenThousandCorruptedCopiesNeitherCrashNorHang]] - code
- [[below()]] - code - tests/reader_fuzz_test.cpp
- [[corrupt()]] - code - tests/reader_fuzz_test.cpp
- [[cstdlib]] - concept
- [[mt19937_64_1]] - code
- [[read_file()]] - code - tests/reader_fuzz_test.cpp
- [[reader_fuzz_test.cpp]] - code - tests/reader_fuzz_test.cpp
- [[size_t_4]] - code
- [[string_5]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Edge_Data
SORT file.name ASC
```

## Connections to other communities
- 8 edges to [[_COMMUNITY_Community 43]]
- 6 edges to [[_COMMUNITY_Community 33]]
- 4 edges to [[_COMMUNITY_Community 72]]
- 4 edges to [[_COMMUNITY_Community 55]]
- 3 edges to [[_COMMUNITY_Community 46]]
- 3 edges to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_File Header]]
- 1 edge to [[_COMMUNITY_Community 23]]
- 1 edge to [[_COMMUNITY_Community 52]]
- 1 edge to [[_COMMUNITY_Community 114]]
- 1 edge to [[_COMMUNITY_Diagnostic Severity]]
- 1 edge to [[_COMMUNITY_Community 13]]
- 1 edge to [[_COMMUNITY_Assembly Representation Mapping]]
- 1 edge to [[_COMMUNITY_Community 40]]

## Top bridge nodes
- [[reader_fuzz_test.cpp]] - degree 23, connects to 7 communities
- [[dot-has_errors()]] - degree 8, connects to 7 communities
- [[cstdlib]] - degree 9, connects to 5 communities
- [[P1 pass criteria results all twelve pass (184 of 184 tests on each compiler)]] - degree 4, connects to 2 communities
- [[P1 criterion 2 damaged input (10,000 randomly corrupted copies, no crash and no hang)]] - degree 4, connects to 1 community
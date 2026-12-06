---
type: community
members: 7
---

# Real Files Tests

**Members:** 7 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 5
- [[real_files_test.cpp|tests/real_files_test.cpp]]: 2
<!-- context:end -->

## Members
- [[ExchangeFileLayer]] - code
- [[RealFiles]] - code
- [[TEST()_1]] - code - tests/real_files_test.cpp
- [[WholeImport]] - code
- [[path_1]] - code
- [[sample_files()]] - code - tests/real_files_test.cpp
- [[vector_5]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Real_Files_Tests
SORT file.name ASC
```

## Connections to other communities
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]

## Top bridge nodes
- [[TEST()_1]] - degree 6, connects to 2 communities
- [[sample_files()]] - degree 4, connects to 1 community
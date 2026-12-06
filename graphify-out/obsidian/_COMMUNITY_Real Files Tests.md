---
type: community
members: 10
---

# Real Files Tests

**Members:** 10 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 6
- [[real_files_test.cpp|tests/real_files_test.cpp]]: 2
- [[interval.h|include/fieldgeom/core/interval.h]]: 1
- [[ivec.h|include/fieldgeom/core/ivec.h]]: 1
<!-- context:end -->

## Members
- [[dot-contains()_1]] - code - include/fieldgeom/core/ivec.h
- [[dot-contains()_2]] - code - include/fieldgeom/core/interval.h
- [[ExchangeFileLayer]] - code
- [[RealFiles]] - code
- [[TEST()_1]] - code - tests/real_files_test.cpp
- [[TheSignAgreesWithRaysAndTheStatusesAreMeasured]] - code
- [[WholeImport]] - code
- [[path_2]] - code
- [[sample_files()]] - code - tests/real_files_test.cpp
- [[vector_4]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Real_Files_Tests
SORT file.name ASC
```

## Connections to other communities
- 2 edges to [[_COMMUNITY_Community 90]]
- 2 edges to [[_COMMUNITY_Community 141]]
- 1 edge to [[_COMMUNITY_Community 83]]
- 1 edge to [[_COMMUNITY_Community 99]]

## Top bridge nodes
- [[TEST()_1]] - degree 8, connects to 2 communities
- [[dot-contains()_1]] - degree 3, connects to 2 communities
- [[sample_files()]] - degree 4, connects to 1 community
- [[dot-contains()_2]] - degree 3, connects to 1 community
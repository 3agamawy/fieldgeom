---
type: community
members: 12
---

# Importer Registry Tests

**Members:** 12 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[api_test.cpp|tests/api_test.cpp]]: 8
- names from outside the repository: 4
<!-- context:end -->

## Members
- [[dot-TestImporter()]] - code - tests/api_test.cpp
- [[dot-info()_2]] - code - tests/api_test.cpp
- [[Seen]] - code - tests/api_test.cpp
- [[TestImporter]] - code - tests/api_test.cpp
- [[atomic]] - code
- [[cancelled_2]] - code - tests/api_test.cpp
- [[finished]] - code - tests/api_test.cpp
- [[ioImporter]] - code
- [[promise]] - code
- [[seen_]] - code - tests/api_test.cpp
- [[shared_ptr_5]] - code
- [[started]] - code - tests/api_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Importer_Registry_Tests
SORT file.name ASC
```

## Connections to other communities
- 2 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Assembly Data Model]]
- 1 edge to [[_COMMUNITY_Community 40]]
- 1 edge to [[_COMMUNITY_Job Context]]

## Top bridge nodes
- [[TestImporter]] - degree 9, connects to 3 communities
- [[Seen]] - degree 8, connects to 1 community
- [[dot-info()_2]] - degree 2, connects to 1 community
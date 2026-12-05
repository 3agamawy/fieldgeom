---
type: community
members: 18
---

# Importer Registry Tests

**Members:** 18 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[api_test.cpp|tests/api_test.cpp]]: 8
- names from outside the repository: 5
- [[importer.h|include/fieldgeom/io/importer.h]]: 4
- [[engine.cpp|src/api/engine.cpp]]: 1
<!-- context:end -->

## Members
- [[dot-TestImporter()]] - code - tests/api_test.cpp
- [[dot-info()_1]] - code - tests/api_test.cpp
- [[ImporterInfo]] - code - include/fieldgeom/io/importer.h
- [[ImporterRegistrylist()]] - code - src/api/engine.cpp
- [[Seen]] - code - tests/api_test.cpp
- [[TestImporter]] - code - tests/api_test.cpp
- [[atomic]] - code
- [[cancelled_2]] - code - tests/api_test.cpp
- [[extensions]] - code - include/fieldgeom/io/importer.h
- [[finished]] - code - tests/api_test.cpp
- [[ioImporter]] - code
- [[name_12]] - code - include/fieldgeom/io/importer.h
- [[promise]] - code
- [[seen_]] - code - tests/api_test.cpp
- [[shared_ptr]] - code
- [[started]] - code - tests/api_test.cpp
- [[vector_17]] - code
- [[version_1]] - code - include/fieldgeom/io/importer.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Importer_Registry_Tests
SORT file.name ASC
```

## Connections to other communities
- 2 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Part Record]]
- 1 edge to [[_COMMUNITY_Assembly Data Model]]
- 1 edge to [[_COMMUNITY_Reader Main Pass]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Engine Facade]]
- 1 edge to [[_COMMUNITY_Importer Interface]]
- 1 edge to [[_COMMUNITY_Job Context]]
- 1 edge to [[_COMMUNITY_Engine Import Jobs]]

## Top bridge nodes
- [[ImporterInfo]] - degree 9, connects to 4 communities
- [[TestImporter]] - degree 9, connects to 3 communities
- [[ImporterRegistrylist()]] - degree 4, connects to 2 communities
- [[Seen]] - degree 8, connects to 1 community
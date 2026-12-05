---
type: community
members: 14
---

# Import Job Internals

**Members:** 14 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[engine.cpp|src/api/engine.cpp]]: 9
- names from outside the repository: 4
- [[importer.h|include/fieldgeom/io/importer.h]]: 1
<!-- context:end -->

## Members
- [[dot-cancelled()_3]] - code - src/api/engine.cpp
- [[dot-finish()]] - code - src/api/engine.cpp
- [[dot-import()_1]] - code - include/fieldgeom/io/importer.h
- [[dot-report()_3]] - code - src/api/engine.cpp
- [[dot-run()_2]] - code - src/api/engine.cpp
- [[ImportJobImpl]] - code - src/api/engine.cpp
- [[atomic_1]] - code
- [[failure]] - code - src/api/engine.cpp
- [[mutex]] - code
- [[mutex_1]] - code - src/api/engine.cpp
- [[result_1]] - code - src/api/engine.cpp
- [[source_11]] - code - src/api/engine.cpp
- [[string_view_18]] - code
- [[thread]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Import_Job_Internals
SORT file.name ASC
```

## Connections to other communities
- 5 edges to [[_COMMUNITY_Engine Facade]]
- 4 edges to [[_COMMUNITY_Importer Interface]]
- 3 edges to [[_COMMUNITY_Job Progress]]
- 2 edges to [[_COMMUNITY_Engine Import Jobs]]
- 1 edge to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_Job Context]]
- 1 edge to [[_COMMUNITY_Community 120]]

## Top bridge nodes
- [[ImportJobImpl]] - degree 21, connects to 7 communities
- [[dot-run()_2]] - degree 8, connects to 2 communities
- [[dot-finish()]] - degree 5, connects to 2 communities
- [[dot-import()_1]] - degree 2, connects to 1 community
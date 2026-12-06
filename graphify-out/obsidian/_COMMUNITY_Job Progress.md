---
type: community
members: 13
---

# Job Progress

**Members:** 13 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[engine.h|include/fieldgeom/api/engine.h]]: 10
- [[engine.cpp|src/api/engine.cpp]]: 2
- names from outside the repository: 1
<!-- context:end -->

## Members
- [[Cancelled_3]] - code - include/fieldgeom/api/engine.h
- [[Failed_1]] - code - include/fieldgeom/api/engine.h
- [[ImportJobprogress()]] - code - src/api/engine.cpp
- [[JobProgress]] - code - include/fieldgeom/api/engine.h
- [[JobState]] - code - include/fieldgeom/api/engine.h
- [[Queued]] - code - include/fieldgeom/api/engine.h
- [[Running]] - code - include/fieldgeom/api/engine.h
- [[Succeeded]] - code - include/fieldgeom/api/engine.h
- [[fraction]] - code - include/fieldgeom/api/engine.h
- [[stage]] - code - include/fieldgeom/api/engine.h
- [[state_1]] - code - include/fieldgeom/api/engine.h
- [[string_25]] - code
- [[to_string()_3]] - code - src/api/engine.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Job_Progress
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Engine Import Jobs]]
- 2 edges to [[_COMMUNITY_Import Job Internals]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]

## Top bridge nodes
- [[JobState]] - degree 10, connects to 3 communities
- [[JobProgress]] - degree 9, connects to 3 communities
- [[ImportJobprogress()]] - degree 3, connects to 1 community
- [[to_string()_3]] - degree 2, connects to 1 community
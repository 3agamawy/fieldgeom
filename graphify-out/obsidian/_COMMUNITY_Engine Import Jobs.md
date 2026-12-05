---
type: community
members: 16
---

# Engine Import Jobs

**Members:** 16 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[engine.h|include/fieldgeom/api/engine.h]]: 9
- [[engine.cpp|src/api/engine.cpp]]: 5
- names from outside the repository: 2
<!-- context:end -->

## Members
- [[dot-ImportJob()]] - code - include/fieldgeom/api/engine.h
- [[dot-cancel()]] - code - include/fieldgeom/api/engine.h
- [[dot-failure()]] - code - include/fieldgeom/api/engine.h
- [[dot-operator=()]] - code - include/fieldgeom/api/engine.h
- [[dot-progress()]] - code - include/fieldgeom/api/engine.h
- [[dot-result()]] - code - include/fieldgeom/api/engine.h
- [[dot-wait()]] - code - include/fieldgeom/api/engine.h
- [[Impl]] - code
- [[ImportJob]] - code - include/fieldgeom/api/engine.h
- [[ImportJobImportJob()]] - code - src/api/engine.cpp
- [[ImportJobcancel()]] - code - src/api/engine.cpp
- [[ImportJobfailure()]] - code - src/api/engine.cpp
- [[ImportJobresult()]] - code - src/api/engine.cpp
- [[cancel]] - code - src/api/engine.cpp
- [[impl_]] - code - include/fieldgeom/api/engine.h
- [[string_8]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Engine_Import_Jobs
SORT file.name ASC
```

## Connections to other communities
- 6 edges to [[_COMMUNITY_Engine Facade]]
- 4 edges to [[_COMMUNITY_Community 120]]
- 2 edges to [[_COMMUNITY_Job Progress]]
- 2 edges to [[_COMMUNITY_Import Job Internals]]
- 1 edge to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Community 61]]

## Top bridge nodes
- [[ImportJob]] - degree 21, connects to 5 communities
- [[ImportJobImportJob()]] - degree 4, connects to 2 communities
- [[ImportJobresult()]] - degree 3, connects to 2 communities
- [[string_8]] - degree 3, connects to 2 communities
- [[ImportJobfailure()]] - degree 3, connects to 1 community
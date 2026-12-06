---
type: community
members: 29
---

# Engine Import Jobs

**Members:** 29 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[engine.cpp|src/api/engine.cpp]]: 12
- [[engine.h|include/fieldgeom/api/engine.h]]: 10
- names from outside the repository: 7
<!-- context:end -->

## Members
- [[dot-ImportJob()]] - code - include/fieldgeom/api/engine.h
- [[dot-cancel()]] - code - include/fieldgeom/api/engine.h
- [[dot-failure()]] - code - include/fieldgeom/api/engine.h
- [[dot-import()]] - code - include/fieldgeom/api/engine.h
- [[dot-operator=()]] - code - include/fieldgeom/api/engine.h
- [[dot-progress()]] - code - include/fieldgeom/api/engine.h
- [[dot-result()]] - code - include/fieldgeom/api/engine.h
- [[dot-wait()]] - code - include/fieldgeom/api/engine.h
- [[Engineimport()]] - code - src/api/engine.cpp
- [[Engineimport_file()]] - code - src/api/engine.cpp
- [[Impl]] - code
- [[ImportJob]] - code - include/fieldgeom/api/engine.h
- [[ImportJobImportJob()]] - code - src/api/engine.cpp
- [[ImportJobcancel()]] - code - src/api/engine.cpp
- [[ImportJobfailure()]] - code - src/api/engine.cpp
- [[ImportJobresult()]] - code - src/api/engine.cpp
- [[ImportJobwait()]] - code - src/api/engine.cpp
- [[ImporterRegistryadd()]] - code - src/api/engine.cpp
- [[atomic_2]] - concept
- [[cancel]] - code - src/api/engine.cpp
- [[engine.cpp]] - code - src/api/engine.cpp
- [[exception]] - concept
- [[impl_]] - code - include/fieldgeom/api/engine.h
- [[mutex_2]] - concept
- [[progress]] - code - src/api/engine.cpp
- [[string_13]] - code
- [[thread_1]] - code - src/api/engine.cpp
- [[thread_2]] - concept
- [[unique_ptr_1]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Engine_Import_Jobs
SORT file.name ASC
```

## Connections to other communities
- 9 edges to [[_COMMUNITY_Engine Facade]]
- 7 edges to [[_COMMUNITY_Import Job Internals]]
- 6 edges to [[_COMMUNITY_Core Headers and Tests]]
- 4 edges to [[_COMMUNITY_Job Progress]]
- 2 edges to [[_COMMUNITY_Job Context]]
- 2 edges to [[_COMMUNITY_Community 40]]
- 1 edge to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_Community 150]]
- 1 edge to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Python Tools and Fixtures]]
- 1 edge to [[_COMMUNITY_Community 88]]
- 1 edge to [[_COMMUNITY_Community 75]]

## Top bridge nodes
- [[engine.cpp]] - degree 24, connects to 8 communities
- [[ImportJob]] - degree 21, connects to 5 communities
- [[Engineimport_file()]] - degree 8, connects to 3 communities
- [[Engineimport()]] - degree 7, connects to 3 communities
- [[unique_ptr_1]] - degree 6, connects to 2 communities
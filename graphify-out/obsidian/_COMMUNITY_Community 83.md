---
type: community
members: 26
---

# Community 83

**Members:** 26 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[dot-Job()_1]] - code - include/fieldgeom/api/engine.h
- [[dot-cancel()]] - code - include/fieldgeom/api/engine.h
- [[dot-failure()]] - code - include/fieldgeom/api/engine.h
- [[dot-job()]] - code - apps/service/service.cpp
- [[dot-operator=()_1]] - code - include/fieldgeom/api/engine.h
- [[dot-progress()]] - code - include/fieldgeom/api/engine.h
- [[dot-result()]] - code - include/fieldgeom/api/engine.h
- [[dot-result()_1]] - code - include/fieldgeom/api/engine.h
- [[dot-scene()]] - code - include/fieldgeom/api/engine.h
- [[dot-wait()]] - code - include/fieldgeom/api/engine.h
- [[As built in step 2 the facade is interface 0.2.0 and there is no Project yet]] - concept - docs/ARCHITECTURE.md
- [[Core_1]] - code
- [[F9 jobs are typed (ImportJob, LoadJob, EvalJob) and give their result only after success; interface 0.2.0]] - rationale - docs/DECISIONS.md
- [[ImportJob]] - code - include/fieldgeom/api/engine.h
- [[ImportJobresult()]] - code - src/api/engine.cpp
- [[Job]] - code - include/fieldgeom/api/engine.h
- [[Jobcancel()]] - code - src/api/engine.cpp
- [[Jobfailure()]] - code - src/api/engine.cpp
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - concept - docs/ARCHITECTURE.md
- [[LoadJob]] - code - include/fieldgeom/api/engine.h
- [[P1.10 engine facade, importer registry, import as a job]] - concept - docs/TASKS.md
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - rationale - docs/DECISIONS.md
- [[Results of a job do not depend on scheduling or on the number of threads]] - rationale - docs/ARCHITECTURE.md
- [[SimulateJob]] - code - include/fieldgeom/api/engine.h
- [[SimulateJobresult()]] - code - src/api/engine.cpp
- [[core_]] - code - include/fieldgeom/api/engine.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_83
SORT file.name ASC
```

## Connections to other communities
- 10 edges to [[_COMMUNITY_Community 109]]
- 4 edges to [[_COMMUNITY_Community 40]]
- 4 edges to [[_COMMUNITY_Community 88]]
- 3 edges to [[_COMMUNITY_Community 266]]
- 3 edges to [[_COMMUNITY_Community 54]]
- 3 edges to [[_COMMUNITY_Community 3]]
- 2 edges to [[_COMMUNITY_Community 32]]
- 2 edges to [[_COMMUNITY_Community 67]]
- 1 edge to [[_COMMUNITY_Community 50]]
- 1 edge to [[_COMMUNITY_Community 194]]
- 1 edge to [[_COMMUNITY_Community 85]]
- 1 edge to [[_COMMUNITY_Community 122]]
- 1 edge to [[_COMMUNITY_Community 296]]
- 1 edge to [[_COMMUNITY_Community 311]]

## Top bridge nodes
- [[Job]] - degree 22, connects to 6 communities
- [[LoadJob]] - degree 9, connects to 6 communities
- [[ImportJob]] - degree 9, connects to 3 communities
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - degree 8, connects to 3 communities
- [[P1.10 engine facade, importer registry, import as a job]] - degree 4, connects to 3 communities
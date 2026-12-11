---
type: community
members: 12
---

# Community 275

**Members:** 12 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[dot-result()]] - code - include/fieldgeom/api/engine.h
- [[ImportJob]] - code - include/fieldgeom/api/engine.h
- [[ImportJobresult()]] - code - src/api/engine.cpp
- [[Jobprogress()]] - code - src/api/engine.cpp
- [[JobProgress]] - code - include/fieldgeom/api/engine.h
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - concept - docs/ARCHITECTURE.md
- [[P1.10 engine facade, importer registry, import as a job]] - concept - docs/TASKS.md
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - rationale - docs/DECISIONS.md
- [[Results of a job do not depend on scheduling or on the number of threads]] - rationale - docs/ARCHITECTURE.md
- [[fraction]] - code - include/fieldgeom/api/engine.h
- [[stage]] - code - include/fieldgeom/api/engine.h
- [[state_7]] - code - include/fieldgeom/api/engine.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_275
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 90]]
- 3 edges to [[_COMMUNITY_Community 3]]
- 2 edges to [[_COMMUNITY_Community 167]]
- 2 edges to [[_COMMUNITY_Community 54]]
- 2 edges to [[_COMMUNITY_Community 92]]
- 2 edges to [[_COMMUNITY_Community 88]]
- 1 edge to [[_COMMUNITY_Community 259]]
- 1 edge to [[_COMMUNITY_Community 189]]
- 1 edge to [[_COMMUNITY_Community 241]]
- 1 edge to [[_COMMUNITY_Community 204]]
- 1 edge to [[_COMMUNITY_Community 78]]

## Top bridge nodes
- [[JobProgress]] - degree 9, connects to 3 communities
- [[ImportJob]] - degree 9, connects to 3 communities
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - degree 8, connects to 2 communities
- [[P1.10 engine facade, importer registry, import as a job]] - degree 4, connects to 2 communities
- [[ImportJobresult()]] - degree 3, connects to 2 communities
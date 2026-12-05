---
type: community
members: 16
---

# Job Progress

**Members:** 16 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[engine.h|include/fieldgeom/api/engine.h]]: 10
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 2
- [[engine.cpp|src/api/engine.cpp]]: 2
- names from outside the repository: 1
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
<!-- context:end -->

## Members
- [[Cancelled_3]] - code - include/fieldgeom/api/engine.h
- [[Failed_1]] - code - include/fieldgeom/api/engine.h
- [[ImportJobprogress()]] - code - src/api/engine.cpp
- [[JobProgress]] - code - include/fieldgeom/api/engine.h
- [[JobState]] - code - include/fieldgeom/api/engine.h
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - concept - docs/ARCHITECTURE.md
- [[Queued]] - code - include/fieldgeom/api/engine.h
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - rationale - docs/DECISIONS.md
- [[Results of a job do not depend on scheduling or on the number of threads]] - rationale - docs/ARCHITECTURE.md
- [[Running]] - code - include/fieldgeom/api/engine.h
- [[Succeeded]] - code - include/fieldgeom/api/engine.h
- [[fraction]] - code - include/fieldgeom/api/engine.h
- [[stage]] - code - include/fieldgeom/api/engine.h
- [[state_1]] - code - include/fieldgeom/api/engine.h
- [[string_16]] - code
- [[to_string()_2]] - code - src/api/engine.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Job_Progress
SORT file.name ASC
```

## Connections to other communities
- 6 edges to [[_COMMUNITY_Engine Import Jobs]]
- 3 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 2 edges to [[_COMMUNITY_Import Job Internals]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Job Context]]
- 1 edge to [[_COMMUNITY_View Page and Decisions]]

## Top bridge nodes
- [[JobState]] - degree 10, connects to 3 communities
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - degree 8, connects to 3 communities
- [[JobProgress]] - degree 9, connects to 2 communities
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - degree 3, connects to 2 communities
- [[ImportJobprogress()]] - degree 3, connects to 1 community
---
type: community
members: 5
---

# Community 169

**Members:** 5 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[dot-result()]] - code - include/fieldgeom/api/engine.h
- [[ImportJob]] - code - include/fieldgeom/api/engine.h
- [[ImportJobresult()]] - code - src/api/engine.cpp
- [[P1.10 engine facade, importer registry, import as a job]] - concept - docs/TASKS.md
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - rationale - docs/DECISIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_169
SORT file.name ASC
```

## Connections to other communities
- 2 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 2 edges to [[_COMMUNITY_B-spline Forms]]
- 2 edges to [[_COMMUNITY_Community 6]]
- 1 edge to [[_COMMUNITY_Geometry Reader]]
- 1 edge to [[_COMMUNITY_Community 86]]
- 1 edge to [[_COMMUNITY_Community 110]]
- 1 edge to [[_COMMUNITY_File Header]]
- 1 edge to [[_COMMUNITY_Community 64]]
- 1 edge to [[_COMMUNITY_Community 43]]

## Top bridge nodes
- [[ImportJob]] - degree 9, connects to 5 communities
- [[P1.10 engine facade, importer registry, import as a job]] - degree 4, connects to 3 communities
- [[ImportJobresult()]] - degree 3, connects to 2 communities
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - degree 3, connects to 2 communities
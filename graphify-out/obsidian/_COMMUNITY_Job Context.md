---
type: community
members: 17
---

# Job Context

**Members:** 17 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[engine.cpp|src/api/engine.cpp]]: 5
- [[job.cpp|src/core/job.cpp]]: 5
- [[job.h|include/fieldgeom/core/job.h]]: 4
- names from outside the repository: 1
- [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]]: 1
- [[api_test.cpp|tests/api_test.cpp]]: 1
<!-- context:end -->

## Members
- [[dot-Share()]] - code - src/api/engine.cpp
- [[dot-cancelled()]] - code - include/fieldgeom/core/job.h
- [[dot-cancelled()_1]] - code - src/api/engine.cpp
- [[dot-cancelled()_3]] - code - src/core/job.cpp
- [[dot-import()_2]] - code - tests/api_test.cpp
- [[dot-report()]] - code - include/fieldgeom/core/job.h
- [[dot-report()_3]] - code - src/core/job.cpp
- [[dot-~JobContext()]] - code - include/fieldgeom/core/job.h
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - concept - docs/PRODUCT_ROADMAP.md
- [[JobContext]] - code - include/fieldgeom/core/job.h
- [[NullJobContext]] - code - src/core/job.cpp
- [[Share]] - code - src/api/engine.cpp
- [[from_]] - code - src/api/engine.cpp
- [[job.cpp]] - code - src/core/job.cpp
- [[null_job_context()]] - code - src/core/job.cpp
- [[string_view_20]] - code
- [[to_]] - code - src/api/engine.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Job_Context
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 40]]
- 3 edges to [[_COMMUNITY_Community 19]]
- 3 edges to [[_COMMUNITY_Community 18]]
- 2 edges to [[_COMMUNITY_Community 23]]
- 2 edges to [[_COMMUNITY_Community 145]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_Community 62]]
- 2 edges to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Core Unit Tests]]
- 1 edge to [[_COMMUNITY_Diagnostics Test Helpers]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Community 5]]
- 1 edge to [[_COMMUNITY_Community 141]]
- 1 edge to [[_COMMUNITY_Importer Registry Tests]]
- 1 edge to [[_COMMUNITY_Geometry Reader]]
- 1 edge to [[_COMMUNITY_API Tests]]
- 1 edge to [[_COMMUNITY_Community 88]]
- 1 edge to [[_COMMUNITY_Community 79]]

## Top bridge nodes
- [[JobContext]] - degree 26, connects to 12 communities
- [[dot-import()_2]] - degree 9, connects to 5 communities
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - degree 5, connects to 3 communities
- [[Share]] - degree 7, connects to 2 communities
- [[job.cpp]] - degree 4, connects to 2 communities
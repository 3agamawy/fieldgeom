---
type: community
members: 11
---

# Job Context

**Members:** 11 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[job.cpp|src/core/job.cpp]]: 5
- [[job.h|include/fieldgeom/core/job.h]]: 4
- names from outside the repository: 1
- [[api_test.cpp|tests/api_test.cpp]]: 1
<!-- context:end -->

## Members
- [[dot-cancelled()]] - code - include/fieldgeom/core/job.h
- [[dot-cancelled()_2]] - code - src/core/job.cpp
- [[dot-import()_2]] - code - tests/api_test.cpp
- [[dot-report()]] - code - include/fieldgeom/core/job.h
- [[dot-report()_2]] - code - src/core/job.cpp
- [[dot-~JobContext()]] - code - include/fieldgeom/core/job.h
- [[JobContext]] - code - include/fieldgeom/core/job.h
- [[NullJobContext]] - code - src/core/job.cpp
- [[job.cpp]] - code - src/core/job.cpp
- [[null_job_context()]] - code - src/core/job.cpp
- [[string_view_17]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Job_Context
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Importer Interface]]
- 2 edges to [[_COMMUNITY_Engine Facade]]
- 2 edges to [[_COMMUNITY_Community 127]]
- 2 edges to [[_COMMUNITY_Community 16]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_Topology Reader]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Community 45]]
- 1 edge to [[_COMMUNITY_Core Unit Tests]]
- 1 edge to [[_COMMUNITY_Import Job Internals]]
- 1 edge to [[_COMMUNITY_Diagnostics Test Helpers]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 1 edge to [[_COMMUNITY_Importer Registry Tests]]
- 1 edge to [[_COMMUNITY_API Tests]]

## Top bridge nodes
- [[JobContext]] - degree 20, connects to 13 communities
- [[dot-import()_2]] - degree 9, connects to 5 communities
- [[job.cpp]] - degree 4, connects to 2 communities
- [[dot-cancelled()]] - degree 3, connects to 1 community
- [[dot-report()]] - degree 3, connects to 1 community
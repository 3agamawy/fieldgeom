---
type: community
members: 14
---

# Job Context

**Members:** 14 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[job.cpp|src/core/job.cpp]]: 5
- [[job.h|include/fieldgeom/core/job.h]]: 4
- names from outside the repository: 2
- [[importer.h|include/fieldgeom/io/importer.h]]: 2
- [[api_test.cpp|tests/api_test.cpp]]: 1
<!-- context:end -->

## Members
- [[dot-cancelled()]] - code - include/fieldgeom/core/job.h
- [[dot-cancelled()_2]] - code - src/core/job.cpp
- [[dot-import()_2]] - code - tests/api_test.cpp
- [[dot-report()]] - code - include/fieldgeom/core/job.h
- [[dot-report()_2]] - code - src/core/job.cpp
- [[dot-~JobContext()]] - code - include/fieldgeom/core/job.h
- [[ImportOptions]] - code - include/fieldgeom/io/importer.h
- [[JobContext]] - code - include/fieldgeom/core/job.h
- [[NullJobContext]] - code - src/core/job.cpp
- [[job.cpp]] - code - src/core/job.cpp
- [[max_bytes]] - code - include/fieldgeom/io/importer.h
- [[null_job_context()]] - code - src/core/job.cpp
- [[string_view_18]] - code
- [[uint64_t_20]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Job_Context
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 40]]
- 3 edges to [[_COMMUNITY_Core Headers and Tests]]
- 3 edges to [[_COMMUNITY_Community 18]]
- 2 edges to [[_COMMUNITY_Community 127]]
- 2 edges to [[_COMMUNITY_Engine Import Jobs]]
- 2 edges to [[_COMMUNITY_Import Job Internals]]
- 2 edges to [[_COMMUNITY_Community 0]]
- 2 edges to [[_COMMUNITY_Community 145]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_Community 123]]
- 1 edge to [[_COMMUNITY_Core Unit Tests]]
- 1 edge to [[_COMMUNITY_Diagnostics Test Helpers]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Engine Facade]]
- 1 edge to [[_COMMUNITY_Reading List Papers]]
- 1 edge to [[_COMMUNITY_Importer Registry Tests]]
- 1 edge to [[_COMMUNITY_Geometry Reader]]
- 1 edge to [[_COMMUNITY_API Tests]]
- 1 edge to [[_COMMUNITY_Community 88]]

## Top bridge nodes
- [[JobContext]] - degree 20, connects to 12 communities
- [[ImportOptions]] - degree 9, connects to 5 communities
- [[dot-import()_2]] - degree 9, connects to 4 communities
- [[job.cpp]] - degree 4, connects to 2 communities
- [[uint64_t_20]] - degree 4, connects to 2 communities
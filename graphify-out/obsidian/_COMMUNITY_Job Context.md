---
type: community
members: 13
---

# Job Context

**Members:** 13 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[job.h|include/fieldgeom/core/job.h]]: 4
- [[job.cpp|src/core/job.cpp]]: 4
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
- [[max_bytes]] - code - include/fieldgeom/io/importer.h
- [[null_job_context()]] - code - src/core/job.cpp
- [[string_view_13]] - code
- [[uint64_t_14]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Job_Context
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Importer Interface]]
- 4 edges to [[_COMMUNITY_Exchange-File Parser]]
- 2 edges to [[_COMMUNITY_Engine Import Jobs]]
- 2 edges to [[_COMMUNITY_Import Job Internals]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_Reader Main Pass]]
- 2 edges to [[_COMMUNITY_Library Sources and Version]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_Assembly Data Model]]
- 1 edge to [[_COMMUNITY_Entity Census Entries]]
- 1 edge to [[_COMMUNITY_No Silent Skips]]
- 1 edge to [[_COMMUNITY_Exchange-File Records]]
- 1 edge to [[_COMMUNITY_Core Unit Tests]]
- 1 edge to [[_COMMUNITY_Diagnostics Test Helpers]]
- 1 edge to [[_COMMUNITY_Job Progress]]
- 1 edge to [[_COMMUNITY_Engine Facade]]
- 1 edge to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 1 edge to [[_COMMUNITY_Importer Registry Tests]]
- 1 edge to [[_COMMUNITY_Topology Reader]]
- 1 edge to [[_COMMUNITY_API Tests]]

## Top bridge nodes
- [[JobContext]] - degree 20, connects to 12 communities
- [[ImportOptions]] - degree 9, connects to 5 communities
- [[dot-import()_2]] - degree 9, connects to 4 communities
- [[uint64_t_14]] - degree 4, connects to 3 communities
- [[NullJobContext]] - degree 4, connects to 1 community
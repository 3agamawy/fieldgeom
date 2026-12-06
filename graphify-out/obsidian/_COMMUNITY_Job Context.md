---
type: community
members: 20
---

# Job Context

**Members:** 20 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[job.cpp|src/core/job.cpp]]: 5
- [[job.h|include/fieldgeom/core/job.h]]: 4
- [[reader_units.cpp|src/step/reader_units.cpp]]: 4
- names from outside the repository: 3
- [[reader_impl.h|src/step/reader_impl.h]]: 2
- [[CMakeLists.txt|CMakeLists.txt]]: 1
- [[api_test.cpp|tests/api_test.cpp]]: 1
<!-- context:end -->

## Members
- [[dot-cancelled()]] - code - include/fieldgeom/core/job.h
- [[dot-cancelled()_2]] - code - src/core/job.cpp
- [[dot-enum_text()]] - code - src/step/reader_impl.h
- [[dot-import()_2]] - code - tests/api_test.cpp
- [[dot-report()]] - code - include/fieldgeom/core/job.h
- [[dot-report()_2]] - code - src/core/job.cpp
- [[dot-unit_factor()]] - code - src/step/reader_impl.h
- [[dot-~JobContext()]] - code - include/fieldgeom/core/job.h
- [[JobContext]] - code - include/fieldgeom/core/job.h
- [[NullJobContext]] - code - src/core/job.cpp
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - rationale - CMakeLists.txt
- [[Readerunit_factor()]] - code - src/step/reader_units.cpp
- [[job.cpp]] - code - src/core/job.cpp
- [[lower()]] - code - src/step/reader_units.cpp
- [[null_job_context()]] - code - src/core/job.cpp
- [[reader_units.cpp]] - code - src/step/reader_units.cpp
- [[si_exponent()]] - code - src/step/reader_units.cpp
- [[string_31]] - code
- [[string_view_17]] - code
- [[string_view_18]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Job_Context
SORT file.name ASC
```

## Connections to other communities
- 17 edges to [[_COMMUNITY_Geometry Reader]]
- 6 edges to [[_COMMUNITY_Exchange-File Records]]
- 4 edges to [[_COMMUNITY_Reader Core]]
- 4 edges to [[_COMMUNITY_Community 0]]
- 3 edges to [[_COMMUNITY_Core Headers and Tests]]
- 3 edges to [[_COMMUNITY_Community 40]]
- 2 edges to [[_COMMUNITY_Assembly Data Model]]
- 2 edges to [[_COMMUNITY_Community 99]]
- 2 edges to [[_COMMUNITY_Community 147]]
- 1 edge to [[_COMMUNITY_Engine Facade]]
- 1 edge to [[_COMMUNITY_Core Unit Tests]]
- 1 edge to [[_COMMUNITY_Import Job Internals]]
- 1 edge to [[_COMMUNITY_Diagnostics Test Helpers]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_CAM, CMM and Queries]]
- 1 edge to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 1 edge to [[_COMMUNITY_Importer Registry Tests]]
- 1 edge to [[_COMMUNITY_API Tests]]
- 1 edge to [[_COMMUNITY_Engine Import Jobs]]
- 1 edge to [[_COMMUNITY_Surface and Curve Kinds]]
- 1 edge to [[_COMMUNITY_Edge Tessellation]]
- 1 edge to [[_COMMUNITY_Diagnostic Severity]]
- 1 edge to [[_COMMUNITY_JSON Writer]]
- 1 edge to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_Community 136]]
- 1 edge to [[_COMMUNITY_Community 45]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Community 88]]
- 1 edge to [[_COMMUNITY_Community 143]]
- 1 edge to [[_COMMUNITY_Community 18]]

## Top bridge nodes
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - degree 23, connects to 18 communities
- [[JobContext]] - degree 20, connects to 10 communities
- [[dot-import()_2]] - degree 9, connects to 5 communities
- [[reader_units.cpp]] - degree 8, connects to 4 communities
- [[Readerunit_factor()]] - degree 19, connects to 2 communities
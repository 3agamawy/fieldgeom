---
type: community
members: 23
---

# View Page Builder

**Members:** 23 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[importer.h|include/fieldgeom/io/importer.h]]: 8
- [[view.h|apps/fg/view.h]]: 7
- [[view.cpp|apps/fg/view.cpp]]: 4
- names from outside the repository: 3
- [[fgview_page.html|apps/fg/view_page.html]]: 1
<!-- context:end -->

## Members
- [[ImportResult]] - code - include/fieldgeom/io/importer.h
- [[Placeholders for the title, the report and the model that fg view fills in]] - concept - apps/fg/view_page.html
- [[ViewStats]] - code - apps/fg/view.h
- [[accounting_1]] - code - include/fieldgeom/io/importer.h
- [[assembly_1]] - code - include/fieldgeom/io/importer.h
- [[cancelled]] - code - include/fieldgeom/io/importer.h
- [[census]] - code - include/fieldgeom/io/importer.h
- [[chord_tolerance]] - code - apps/fg/view.h
- [[diagnostics_1]] - code - include/fieldgeom/io/importer.h
- [[edges_2]] - code - apps/fg/view.h
- [[edges_not_drawn]] - code - apps/fg/view.h
- [[file_1]] - code - include/fieldgeom/io/importer.h
- [[html_text()]] - code - apps/fg/view.cpp
- [[instances]] - code - apps/fg/view.h
- [[instances_complete]] - code - apps/fg/view.h
- [[matrix()]] - code - apps/fg/view.cpp
- [[parts]] - code - include/fieldgeom/io/importer.h
- [[segments]] - code - apps/fg/view.h
- [[string_10]] - code
- [[string_view_8]] - code
- [[uint64_t_3]] - code
- [[view_model_json()]] - code - apps/fg/view.cpp
- [[view_page()]] - code - apps/fg/view.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/View_Page_Builder
SORT file.name ASC
```

## Connections to other communities
- 6 edges to [[_COMMUNITY_Inspect Report Writer]]
- 6 edges to [[_COMMUNITY_Core Headers and Tests]]
- 3 edges to [[_COMMUNITY_Assembly Data Model]]
- 3 edges to [[_COMMUNITY_Model Extent]]
- 3 edges to [[_COMMUNITY_Reader Test Helpers]]
- 3 edges to [[_COMMUNITY_View Page and Decisions]]
- 2 edges to [[_COMMUNITY_Importer Tests]]
- 2 edges to [[_COMMUNITY_Generated-File Test Cases]]
- 2 edges to [[_COMMUNITY_Python Tools and Fixtures]]
- 2 edges to [[_COMMUNITY_Importer Interface]]
- 2 edges to [[_COMMUNITY_JSON Writer]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_No Silent Skips]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Import Job Internals]]
- 1 edge to [[_COMMUNITY_Part Record]]
- 1 edge to [[_COMMUNITY_Entity Census Entries]]
- 1 edge to [[_COMMUNITY_Exchange-File Records]]
- 1 edge to [[_COMMUNITY_API Tests]]
- 1 edge to [[_COMMUNITY_Diagnostics Test Helpers]]
- 1 edge to [[_COMMUNITY_Engine Import Jobs]]
- 1 edge to [[_COMMUNITY_Reader Main Pass]]
- 1 edge to [[_COMMUNITY_Job Context]]
- 1 edge to [[_COMMUNITY_Open Questions and Later Items]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Topology Checks]]
- 1 edge to [[_COMMUNITY_Step 1 Commands and Report]]
- 1 edge to [[_COMMUNITY_Cost Plan and README]]

## Top bridge nodes
- [[ImportResult]] - degree 44, connects to 22 communities
- [[view_page()]] - degree 11, connects to 5 communities
- [[view_model_json()]] - degree 10, connects to 4 communities
- [[matrix()]] - degree 4, connects to 3 communities
- [[ViewStats]] - degree 11, connects to 2 communities
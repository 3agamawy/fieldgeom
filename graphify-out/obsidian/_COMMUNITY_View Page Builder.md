---
type: community
members: 16
---

# View Page Builder

**Members:** 16 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[view.h|apps/fg/view.h]]: 7
- [[view.cpp|apps/fg/view.cpp]]: 4
- names from outside the repository: 3
- [[fgview_page.html|apps/fg/view_page.html]]: 2
<!-- context:end -->

## Members
- [[Placeholders for the title, the report and the model that fg view fills in]] - concept - apps/fg/view_page.html
- [[The page writes its counts and status into data attributes of the body for checks from outside]] - concept - apps/fg/view_page.html
- [[ViewStats]] - code - apps/fg/view.h
- [[chord_tolerance]] - code - apps/fg/view.h
- [[edges_2]] - code - apps/fg/view.h
- [[edges_not_drawn]] - code - apps/fg/view.h
- [[html_text()]] - code - apps/fg/view.cpp
- [[instances_2]] - code - apps/fg/view.h
- [[instances_complete]] - code - apps/fg/view.h
- [[matrix()]] - code - apps/fg/view.cpp
- [[segments]] - code - apps/fg/view.h
- [[string_19]] - code
- [[string_view_10]] - code
- [[uint64_t_5]] - code
- [[view_model_json()]] - code - apps/fg/view.cpp
- [[view_page()]] - code - apps/fg/view.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/View_Page_Builder
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 60]]
- 4 edges to [[_COMMUNITY_Community 124]]
- 2 edges to [[_COMMUNITY_Assembly Data Model]]
- 2 edges to [[_COMMUNITY_JSON Writer]]
- 2 edges to [[_COMMUNITY_Model Extent]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Community 99]]
- 1 edge to [[_COMMUNITY_Step 1 Commands and Report]]

## Top bridge nodes
- [[view_page()]] - degree 11, connects to 5 communities
- [[view_model_json()]] - degree 10, connects to 5 communities
- [[matrix()]] - degree 4, connects to 3 communities
- [[ViewStats]] - degree 11, connects to 1 community
- [[html_text()]] - degree 4, connects to 1 community
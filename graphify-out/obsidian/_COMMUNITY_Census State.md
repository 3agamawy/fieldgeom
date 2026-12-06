---
type: community
members: 16
---

# Census State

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
- [[edges]] - code - apps/fg/view.h
- [[edges_not_drawn]] - code - apps/fg/view.h
- [[html_text()]] - code - apps/fg/view.cpp
- [[instances_1]] - code - apps/fg/view.h
- [[instances_complete]] - code - apps/fg/view.h
- [[matrix()]] - code - apps/fg/view.cpp
- [[segments]] - code - apps/fg/view.h
- [[string_2]] - code
- [[string_view]] - code
- [[uint64_t_1]] - code
- [[view_model_json()]] - code - apps/fg/view.cpp
- [[view_page()]] - code - apps/fg/view.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Census_State
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 40]]
- 4 edges to [[_COMMUNITY_Community 10]]
- 2 edges to [[_COMMUNITY_Geometry Reader]]
- 2 edges to [[_COMMUNITY_Assembly Representation Mapping]]
- 2 edges to [[_COMMUNITY_Community 23]]
- 1 edge to [[_COMMUNITY_File Header]]
- 1 edge to [[_COMMUNITY_Expected Part Data]]
- 1 edge to [[_COMMUNITY_Community 132]]

## Top bridge nodes
- [[view_page()]] - degree 11, connects to 5 communities
- [[view_model_json()]] - degree 9, connects to 4 communities
- [[matrix()]] - degree 4, connects to 3 communities
- [[ViewStats]] - degree 11, connects to 1 community
- [[html_text()]] - degree 4, connects to 1 community
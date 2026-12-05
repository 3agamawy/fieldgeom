---
type: community
members: 26
---

# View Page Builder

**Members:** 26 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[fgview_page.html|apps/fg/view_page.html]]: 8
- [[view.h|apps/fg/view.h]]: 7
- [[view.cpp|apps/fg/view.cpp]]: 4
- names from outside the repository: 3
- [[appsCMakeLists.txt|apps/CMakeLists.txt]]: 3
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
<!-- context:end -->

## Members
- [[A link can open the page on one colouring and one picked edge]] - concept - apps/fg/view_page.html
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - concept - apps/fg/view_page.html
- [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]] - concept - apps/fg/view_page.html
- [[Placeholders for the title, the report and the model that fg view fills in]] - concept - apps/fg/view_page.html
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - rationale - docs/DECISIONS.md
- [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]] - rationale - apps/fg/view_page.html
- [[The executable fg, from main.cpp, linked to the command library]] - concept - apps/CMakeLists.txt
- [[The page of fg view is embedded in the tool as bytes at build time]] - concept - apps/CMakeLists.txt
- [[The page writes its counts and status into data attributes of the body for checks from outside]] - concept - apps/fg/view_page.html
- [[ViewStats]] - code - apps/fg/view.h
- [[WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection]] - concept - apps/fg/view_page.html
- [[appsCMakeLists.txt]] - document - apps/CMakeLists.txt
- [[chord_tolerance]] - code - apps/fg/view.h
- [[edges_1]] - code - apps/fg/view.h
- [[edges_not_drawn]] - code - apps/fg/view.h
- [[fgview_page.html]] - document - apps/fg/view_page.html
- [[html_text()]] - code - apps/fg/view.cpp
- [[instances_3]] - code - apps/fg/view.h
- [[instances_complete]] - code - apps/fg/view.h
- [[matrix()]] - code - apps/fg/view.cpp
- [[segments]] - code - apps/fg/view.h
- [[string_16]] - code
- [[string_view_11]] - code
- [[uint64_t_5]] - code
- [[view_model_json()]] - code - apps/fg/view.cpp
- [[view_page()]] - code - apps/fg/view.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/View_Page_Builder
SORT file.name ASC
```

## Connections to other communities
- 5 edges to [[_COMMUNITY_Core Headers and Tests]]
- 4 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 3 edges to [[_COMMUNITY_Community 61]]
- 2 edges to [[_COMMUNITY_Inspect Report Writer]]
- 2 edges to [[_COMMUNITY_JSON Writer]]
- 2 edges to [[_COMMUNITY_Model Extent]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Community 99]]
- 1 edge to [[_COMMUNITY_Community 132]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Community 18]]
- 1 edge to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 1 edge to [[_COMMUNITY_Community 30]]
- 1 edge to [[_COMMUNITY_Community 94]]
- 1 edge to [[_COMMUNITY_Inspect Report Contract]]

## Top bridge nodes
- [[fgview_page.html]] - degree 14, connects to 5 communities
- [[view_model_json()]] - degree 10, connects to 5 communities
- [[view_page()]] - degree 11, connects to 4 communities
- [[matrix()]] - degree 4, connects to 3 communities
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - degree 4, connects to 2 communities
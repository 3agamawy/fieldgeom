---
type: community
members: 32
---

# Community 35

**Members:** 32 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A link can open the page on one colouring and one picked edge]] - concept - apps/fg/view_page.html
- [[A link can open the page on one slice, one layer and one probed sample]] - concept - apps/fg/view_page.html
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - concept - apps/fg/view_page.html
- [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]] - concept - apps/fg/view_page.html
- [[Placeholders for the title, the report and the model that fg view fills in]] - concept - apps/fg/view_page.html
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - rationale - docs/DECISIONS.md
- [[R2 a part is one group of representations that describe the same shape]] - rationale - docs/DECISIONS.md
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - rationale - docs/DECISIONS.md
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - rationale - docs/DECISIONS.md
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - rationale - docs/DECISIONS.md
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - concept - docs/DECISIONS.md
- [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]] - rationale - apps/fg/view_page.html
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - rationale - docs/ARCHITECTURE.md
- [[The page of fg view is embedded in the tool as bytes at build time]] - concept - apps/CMakeLists.txt
- [[The page writes its counts and status into data attributes of the body for checks from outside]] - concept - apps/fg/view_page.html
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - concept - apps/fg/view_page.html
- [[ViewStats]] - code - apps/fg/view.h
- [[WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection]] - concept - apps/fg/view_page.html
- [[chord_tolerance_1]] - code - apps/fg/view.h
- [[edges_4]] - code - apps/fg/view.h
- [[edges_not_drawn]] - code - apps/fg/view.h
- [[fgview_page.html]] - document - apps/fg/view_page.html
- [[html_text()_1]] - code - apps/fg/view.cpp
- [[instances_2]] - code - apps/fg/view.h
- [[instances_complete]] - code - apps/fg/view.h
- [[matrix()]] - code - apps/fg/view.cpp
- [[segments]] - code - apps/fg/view.h
- [[string_32]] - code
- [[string_view_21]] - code
- [[uint64_t_16]] - code
- [[view_model_json()]] - code - apps/fg/view.cpp
- [[view_page()]] - code - apps/fg/view.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_35
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_B-rep Topology Types]]
- 3 edges to [[_COMMUNITY_Geometry Reader]]
- 3 edges to [[_COMMUNITY_Exchange-File Records]]
- 2 edges to [[_COMMUNITY_Community 85]]
- 2 edges to [[_COMMUNITY_Fixture Solid Builders]]
- 2 edges to [[_COMMUNITY_Community 25]]
- 2 edges to [[_COMMUNITY_Community 27]]
- 2 edges to [[_COMMUNITY_Community 175]]
- 2 edges to [[_COMMUNITY_Diagnostic Severity]]
- 2 edges to [[_COMMUNITY_Fixture Part Writers]]
- 2 edges to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Community 102]]
- 1 edge to [[_COMMUNITY_Community 69]]
- 1 edge to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Community 79]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_Community 166]]
- 1 edge to [[_COMMUNITY_Community 176]]
- 1 edge to [[_COMMUNITY_Assembly Representation Mapping]]
- 1 edge to [[_COMMUNITY_Community 26]]
- 1 edge to [[_COMMUNITY_Explainer Pages]]
- 1 edge to [[_COMMUNITY_Community 32]]
- 1 edge to [[_COMMUNITY_Community 64]]
- 1 edge to [[_COMMUNITY_Community 96]]

## Top bridge nodes
- [[view_page()]] - degree 12, connects to 6 communities
- [[fgview_page.html]] - degree 14, connects to 5 communities
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - degree 10, connects to 5 communities
- [[view_model_json()]] - degree 9, connects to 4 communities
- [[matrix()]] - degree 4, connects to 3 communities
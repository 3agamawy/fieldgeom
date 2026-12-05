---
type: community
members: 16
---

# View Page and Decisions

**Members:** 16 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[fgview_page.html|apps/fg/view_page.html]]: 8
- [[docsDECISIONS|docs/DECISIONS.md]]: 6
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 1
- [[reportsP1|docs/reports/P1.md]]: 1
<!-- context:end -->

## Members
- [[A link can open the page on one colouring and one picked edge]] - concept - apps/fg/view_page.html
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - concept - apps/fg/view_page.html
- [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]] - concept - apps/fg/view_page.html
- [[One reader fault was found on the real files and fixed a saved view was read as an assembly placement]] - concept - docs/reports/P1.md
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - rationale - docs/DECISIONS.md
- [[R2 a part is one group of representations that describe the same shape]] - rationale - docs/DECISIONS.md
- [[R3 a saved view (draughting model) places nothing]] - rationale - docs/DECISIONS.md
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - rationale - docs/DECISIONS.md
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - rationale - docs/DECISIONS.md
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - concept - docs/DECISIONS.md
- [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]] - rationale - apps/fg/view_page.html
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - rationale - docs/ARCHITECTURE.md
- [[The page writes its counts and status into data attributes of the body for checks from outside]] - concept - apps/fg/view_page.html
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - concept - apps/fg/view_page.html
- [[WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection]] - concept - apps/fg/view_page.html
- [[fgview_page.html]] - document - apps/fg/view_page.html

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/View_Page_and_Decisions
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_View Page Builder]]
- 2 edges to [[_COMMUNITY_Open Questions and Later Items]]
- 2 edges to [[_COMMUNITY_Bounding Box Reach]]
- 2 edges to [[_COMMUNITY_fg Tool Build]]
- 2 edges to [[_COMMUNITY_No Silent Skips]]
- 2 edges to [[_COMMUNITY_Inspect Report Contract]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Edge Tessellation]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Exchange-File Parser]]
- 1 edge to [[_COMMUNITY_Tooling Decisions]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_B-rep Topology Types]]
- 1 edge to [[_COMMUNITY_Modules and Layering]]
- 1 edge to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 1 edge to [[_COMMUNITY_CAM, CMM and Queries]]
- 1 edge to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_Job Progress]]
- 1 edge to [[_COMMUNITY_Cost Plan and README]]

## Top bridge nodes
- [[fgview_page.html]] - degree 14, connects to 7 communities
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - degree 10, connects to 5 communities
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - degree 4, connects to 3 communities
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - degree 4, connects to 2 communities
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - degree 4, connects to 2 communities
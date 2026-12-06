---
type: community
members: 28
---

# Community 10

**Members:** 28 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A link can open the page on one colouring and one picked edge]] - concept - apps/fg/view_page.html
- [[A link can open the page on one slice, one layer and one probed sample]] - concept - apps/fg/view_page.html
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - concept - apps/fg/view_page.html
- [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]] - concept - apps/fg/view_page.html
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - rationale - docs/ARCHITECTURE.md
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - concept - docs/specs/P1.md
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - concept - docs/ARCHITECTURE.md
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - rationale - docs/ARCHITECTURE.md
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - rationale - docs/PROJECT_BRIEF.md
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - concept - apps/fg/view_page.html
- [[Not in P1 distance, sign, B-spline evaluation, display, face matching, writing STEP]] - concept - docs/specs/P1.md
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - concept - docs/specs/P1.md
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - concept - docs/specs/P1.md
- [[P1.13 fg view, a 3D edge outline beside the inspect report]] - concept - docs/TASKS.md
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - rationale - docs/DECISIONS.md
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - rationale - docs/DECISIONS.md
- [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]] - rationale - apps/fg/view_page.html
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - rationale - docs/DECISIONS.md
- [[Step 3 finish the view]] - concept - docs/COST_PLAN.md
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - rationale - docs/ARCHITECTURE.md
- [[The executable fg, from main.cpp, linked to the command library]] - concept - apps/CMakeLists.txt
- [[The page of fg view is embedded in the tool as bytes at build time]] - concept - apps/CMakeLists.txt
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - concept - docs/COST_PLAN.md
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - concept - apps/fg/view_page.html
- [[WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection]] - concept - apps/fg/view_page.html
- [[appsCMakeLists.txt]] - document - apps/CMakeLists.txt
- [[fgview_page.html]] - document - apps/fg/view_page.html
- [[specsP1]] - document - docs/specs/P1.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_10
SORT file.name ASC
```

## Connections to other communities
- 8 edges to [[_COMMUNITY_Community 6]]
- 5 edges to [[_COMMUNITY_Community 5]]
- 4 edges to [[_COMMUNITY_Census State]]
- 4 edges to [[_COMMUNITY_Community 40]]
- 3 edges to [[_COMMUNITY_Community 64]]
- 2 edges to [[_COMMUNITY_Community 87]]
- 2 edges to [[_COMMUNITY_Community 132]]
- 2 edges to [[_COMMUNITY_Community 2]]
- 2 edges to [[_COMMUNITY_Community 165]]
- 2 edges to [[_COMMUNITY_Fixture Shell Emission]]
- 2 edges to [[_COMMUNITY_Community 18]]
- 2 edges to [[_COMMUNITY_Community 43]]
- 1 edge to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Exchange-File Records]]
- 1 edge to [[_COMMUNITY_Community 77]]
- 1 edge to [[_COMMUNITY_Community 69]]
- 1 edge to [[_COMMUNITY_B-spline Forms]]
- 1 edge to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Community 144]]
- 1 edge to [[_COMMUNITY_Community 193]]
- 1 edge to [[_COMMUNITY_Community 155]]
- 1 edge to [[_COMMUNITY_Community 17]]
- 1 edge to [[_COMMUNITY_Community 34]]
- 1 edge to [[_COMMUNITY_Community 32]]
- 1 edge to [[_COMMUNITY_Community 25]]

## Top bridge nodes
- [[specsP1]] - degree 13, connects to 9 communities
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - degree 9, connects to 5 communities
- [[fgview_page.html]] - degree 14, connects to 4 communities
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - degree 4, connects to 3 communities
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - degree 4, connects to 3 communities
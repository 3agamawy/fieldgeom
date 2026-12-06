---
type: community
members: 18
---

# Community 86

**Members:** 18 nodes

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
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - concept - docs/ARCHITECTURE.md
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - rationale - docs/ARCHITECTURE.md
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - rationale - docs/PROJECT_BRIEF.md
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - concept - apps/fg/view_page.html
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - concept - docs/specs/P1.md
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - concept - docs/specs/P1.md
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - rationale - docs/DECISIONS.md
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - rationale - docs/DECISIONS.md
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - rationale - docs/ARCHITECTURE.md
- [[The page writes its counts and status into data attributes of the body for checks from outside]] - concept - apps/fg/view_page.html
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - concept - apps/fg/view_page.html
- [[WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection]] - concept - apps/fg/view_page.html
- [[fgview_page.html]] - document - apps/fg/view_page.html

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_86
SORT file.name ASC
```

## Connections to other communities
- 5 edges to [[_COMMUNITY_JSON Writer]]
- 4 edges to [[_COMMUNITY_Explainer Pages]]
- 4 edges to [[_COMMUNITY_Fuzz Test]]
- 3 edges to [[_COMMUNITY_Exchange-File Records]]
- 2 edges to [[_COMMUNITY_Community 56]]
- 2 edges to [[_COMMUNITY_Community 72]]
- 2 edges to [[_COMMUNITY_Community 30]]
- 2 edges to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Expected Shell Data]]
- 1 edge to [[_COMMUNITY_Community 27]]
- 1 edge to [[_COMMUNITY_Community 33]]
- 1 edge to [[_COMMUNITY_Community 13]]
- 1 edge to [[_COMMUNITY_Community 166]]

## Top bridge nodes
- [[fgview_page.html]] - degree 14, connects to 5 communities
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - degree 4, connects to 3 communities
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - degree 4, connects to 3 communities
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - degree 7, connects to 2 communities
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - degree 6, connects to 2 communities
---
type: community
members: 36
---

# Community 78

**Members:** 36 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[1,478 faces (18.5%) are not exact yet on a B-spline surface or bounded by a B-spline edge]] - concept - docs/reports/P1.md
- [[A link can open the page on one colouring and one picked edge]] - concept - apps/fg/view_page.html
- [[A link can open the page on one slice, one layer and one probed sample]] - concept - apps/fg/view_page.html
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - concept - apps/fg/view_page.html
- [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]] - concept - apps/fg/view_page.html
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - rationale - docs/ARCHITECTURE.md
- [[Faces 46.8% cylinder, 30.3% plane, 11.6% cone, 4.6% torus, 3.9% sphere, 2.9% B-spline. Edges 50.9% line, 38.7% circle, 9.2% B-spline]] - concept - docs/reports/P1.md
- [[Measured on the 37 public files 9.2% of the edges are B-splines and 1,478 of 7,987 faces (18.5%) are not exact yet]] - concept - docs/OPEN_QUESTIONS.md
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - concept - docs/ARCHITECTURE.md
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - rationale - docs/ARCHITECTURE.md
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - rationale - docs/PROJECT_BRIEF.md
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - concept - apps/fg/view_page.html
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - concept - docs/reports/P1.md
- [[One reader fault was found on the real files and fixed a saved view was read as an assembly placement]] - concept - docs/reports/P1.md
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - concept - docs/specs/P1.md
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - concept - docs/specs/P1.md
- [[P1.13 fg view, a 3D edge outline beside the inspect report]] - concept - docs/TASKS.md
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - rationale - docs/DECISIONS.md
- [[R2 a part is one group of representations that describe the same shape]] - rationale - docs/DECISIONS.md
- [[R3 a saved view (draughting model) places nothing]] - rationale - docs/DECISIONS.md
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - rationale - docs/DECISIONS.md
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - rationale - docs/DECISIONS.md
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - rationale - docs/DECISIONS.md
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - rationale - docs/DECISIONS.md
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - concept - docs/DECISIONS.md
- [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]] - rationale - apps/fg/view_page.html
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - rationale - docs/DECISIONS.md
- [[The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges]] - concept - apps/fg/view_page.html
- [[The page of fg view is embedded in the tool as bytes at build time]] - concept - apps/CMakeLists.txt
- [[The public files (33 NIST, 4 STEPcode) 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn]] - concept - docs/reports/P1.md
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - concept - docs/COST_PLAN.md
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - concept - apps/fg/view_page.html
- [[Unverified the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves]] - concept - docs/OPEN_QUESTIONS.md
- [[Views of the public files 6 loaded fully, 30 partly, 1 has no solid (tessellated geometry only)]] - concept - docs/reports/P1.md
- [[WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection]] - concept - apps/fg/view_page.html
- [[fgview_page.html]] - document - apps/fg/view_page.html

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_78
SORT file.name ASC
```

## Connections to other communities
- 7 edges to [[_COMMUNITY_Community 3]]
- 6 edges to [[_COMMUNITY_Community 9]]
- 5 edges to [[_COMMUNITY_Community 173]]
- 4 edges to [[_COMMUNITY_Community 76]]
- 4 edges to [[_COMMUNITY_Community 84]]
- 3 edges to [[_COMMUNITY_Community 38]]
- 3 edges to [[_COMMUNITY_Community 204]]
- 2 edges to [[_COMMUNITY_Community 62]]
- 2 edges to [[_COMMUNITY_Community 21]]
- 2 edges to [[_COMMUNITY_Community 70]]
- 2 edges to [[_COMMUNITY_Community 88]]
- 2 edges to [[_COMMUNITY_Community 314]]
- 1 edge to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Community 32]]
- 1 edge to [[_COMMUNITY_Community 55]]
- 1 edge to [[_COMMUNITY_Community 109]]
- 1 edge to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Community 168]]
- 1 edge to [[_COMMUNITY_Community 169]]
- 1 edge to [[_COMMUNITY_Community 33]]

## Top bridge nodes
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - degree 9, connects to 5 communities
- [[fgview_page.html]] - degree 14, connects to 3 communities
- [[The public files (33 NIST, 4 STEPcode) 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn]] - degree 7, connects to 3 communities
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - degree 10, connects to 2 communities
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - degree 7, connects to 2 communities
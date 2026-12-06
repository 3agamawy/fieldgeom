---
type: community
members: 27
---

# Community 57

**Members:** 27 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A link can open the page on one colouring and one picked edge]] - concept - apps/fg/view_page.html
- [[A link can open the page on one slice, one layer and one probed sample]] - concept - apps/fg/view_page.html
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - concept - apps/fg/view_page.html
- [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]] - concept - apps/fg/view_page.html
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - rationale - docs/ARCHITECTURE.md
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - rationale - docs/PROJECT_BRIEF.md
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - concept - apps/fg/view_page.html
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - concept - docs/reports/P1.md
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - concept - docs/specs/P1.md
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - rationale - docs/DECISIONS.md
- [[R2 a part is one group of representations that describe the same shape]] - rationale - docs/DECISIONS.md
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - rationale - docs/DECISIONS.md
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - rationale - docs/DECISIONS.md
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - rationale - docs/DECISIONS.md
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - rationale - docs/DECISIONS.md
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - concept - docs/DECISIONS.md
- [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]] - rationale - apps/fg/view_page.html
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - rationale - docs/DECISIONS.md
- [[The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges]] - concept - apps/fg/view_page.html
- [[The executable fg, from main.cpp, linked to the command library]] - concept - apps/CMakeLists.txt
- [[The page of fg view is embedded in the tool as bytes at build time]] - concept - apps/CMakeLists.txt
- [[The page writes its counts and status into data attributes of the body for checks from outside]] - concept - apps/fg/view_page.html
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - concept - apps/fg/view_page.html
- [[Unverified the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves]] - concept - docs/OPEN_QUESTIONS.md
- [[WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection]] - concept - apps/fg/view_page.html
- [[appsCMakeLists.txt]] - document - apps/CMakeLists.txt
- [[fgview_page.html]] - document - apps/fg/view_page.html

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_57
SORT file.name ASC
```

## Connections to other communities
- 5 edges to [[_COMMUNITY_JSON Writer]]
- 4 edges to [[_COMMUNITY_Exchange-File Records]]
- 3 edges to [[_COMMUNITY_Community 74]]
- 2 edges to [[_COMMUNITY_Community 45]]
- 2 edges to [[_COMMUNITY_Web Stack Licences]]
- 2 edges to [[_COMMUNITY_Community 27]]
- 2 edges to [[_COMMUNITY_Community 28]]
- 2 edges to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Geometry Reader]]
- 1 edge to [[_COMMUNITY_Expected Face Loops]]
- 1 edge to [[_COMMUNITY_Community 75]]
- 1 edge to [[_COMMUNITY_Community 152]]
- 1 edge to [[_COMMUNITY_File Header]]
- 1 edge to [[_COMMUNITY_STEP Attribute Names]]
- 1 edge to [[_COMMUNITY_Community 125]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Community 146]]
- 1 edge to [[_COMMUNITY_Community 164]]
- 1 edge to [[_COMMUNITY_CLI Tests]]
- 1 edge to [[_COMMUNITY_Community 34]]
- 1 edge to [[_COMMUNITY_Community 72]]
- 1 edge to [[_COMMUNITY_Community 7]]
- 1 edge to [[_COMMUNITY_Community 91]]

## Top bridge nodes
- [[fgview_page.html]] - degree 14, connects to 4 communities
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - degree 10, connects to 4 communities
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - degree 7, connects to 2 communities
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - degree 6, connects to 2 communities
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - degree 4, connects to 2 communities
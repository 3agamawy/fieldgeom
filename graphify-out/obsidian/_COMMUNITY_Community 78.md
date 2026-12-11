---
type: community
members: 40
---

# Community 78

**Members:** 40 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A link can open the page on one colouring and one picked edge]] - concept - apps/fg/view_page.html
- [[A link can open the page on one slice, one layer and one probed sample]] - concept - apps/fg/view_page.html
- [[CMakeLists.txt]] - document - CMakeLists.txt
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - concept - apps/fg/view_page.html
- [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]] - concept - apps/fg/view_page.html
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - rationale - docs/ARCHITECTURE.md
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - concept - docs/ARCHITECTURE.md
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - rationale - docs/ARCHITECTURE.md
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - rationale - docs/PROJECT_BRIEF.md
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - concept - apps/fg/view_page.html
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - concept - docs/specs/P1.md
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - concept - docs/specs/P1.md
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - concept - docs/TASKS.md
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - rationale - docs/DECISIONS.md
- [[R2 a part is one group of representations that describe the same shape]] - rationale - docs/DECISIONS.md
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - rationale - docs/DECISIONS.md
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - rationale - docs/DECISIONS.md
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - rationale - docs/DECISIONS.md
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - rationale - docs/DECISIONS.md
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - concept - docs/DECISIONS.md
- [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]] - rationale - apps/fg/view_page.html
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - rationale - docs/DECISIONS.md
- [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]] - concept - apps/fg/view_page.html
- [[StoredReport]] - code - tests/report_test.cpp
- [[TestWithParamstdstring]] - code
- [[The bench folder comes before the tests, because the harness has unit tests of its own]] - concept - CMakeLists.txt
- [[The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges]] - concept - apps/fg/view_page.html
- [[The executable fg, from main.cpp, linked to the command library]] - concept - apps/CMakeLists.txt
- [[The inspection tool fg inspect file --json]] - concept - docs/specs/P1.md
- [[The page of fg view is embedded in the tool as bytes at build time]] - concept - apps/CMakeLists.txt
- [[Trying it fg inspect and fg view on a generated test model; exit codes 0, 2 and 1]] - concept - README.md
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - concept - apps/fg/view_page.html
- [[WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection]] - concept - apps/fg/view_page.html
- [[appsCMakeLists.txt]] - document - apps/CMakeLists.txt
- [[fcntl]] - concept
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - concept - tests/CMakeLists.txt
- [[fgmain.cpp]] - code - apps/fg/main.cpp
- [[fgview_page.html]] - document - apps/fg/view_page.html
- [[io]] - concept
- [[main()_13]] - code - apps/fg/main.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_78
SORT file.name ASC
```

## Connections to other communities
- 7 edges to [[_COMMUNITY_Community 294]]
- 6 edges to [[_COMMUNITY_Community 84]]
- 6 edges to [[_COMMUNITY_Community 3]]
- 5 edges to [[_COMMUNITY_Community 168]]
- 4 edges to [[_COMMUNITY_Community 50]]
- 4 edges to [[_COMMUNITY_Community 173]]
- 3 edges to [[_COMMUNITY_Community 76]]
- 2 edges to [[_COMMUNITY_Community 62]]
- 2 edges to [[_COMMUNITY_Community 9]]
- 2 edges to [[_COMMUNITY_Community 169]]
- 2 edges to [[_COMMUNITY_Community 204]]
- 2 edges to [[_COMMUNITY_Community 310]]
- 2 edges to [[_COMMUNITY_Community 33]]
- 1 edge to [[_COMMUNITY_Community 70]]
- 1 edge to [[_COMMUNITY_Community 129]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_Community 55]]
- 1 edge to [[_COMMUNITY_Community 201]]
- 1 edge to [[_COMMUNITY_Community 344]]
- 1 edge to [[_COMMUNITY_Community 152]]
- 1 edge to [[_COMMUNITY_Community 81]]
- 1 edge to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Community 275]]
- 1 edge to [[_COMMUNITY_Community 36]]

## Top bridge nodes
- [[fgmain.cpp]] - degree 11, connects to 4 communities
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - degree 10, connects to 4 communities
- [[CMakeLists.txt]] - degree 7, connects to 4 communities
- [[fgview_page.html]] - degree 14, connects to 3 communities
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - degree 6, connects to 3 communities
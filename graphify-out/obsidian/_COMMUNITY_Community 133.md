---
type: community
members: 72
---

# Community 133

**Members:** 72 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A link can open the page on one colouring and one picked edge]] - concept - apps/fg/view_page.html
- [[A link can open the page on one slice, one layer and one probed sample]] - concept - apps/fg/view_page.html
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - concept - apps/fg/view_page.html
- [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]] - concept - apps/fg/view_page.html
- [[Hook C4 a strategy is a function registered by name that returns a toolpath]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M4 motion is expressed as tool poses over time, independent of any machine]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M5 curves traced on fields are a reusable result type with identity]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M6 accessibility is a query with a bound, not a voxel map]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P1 the importer returns diagnostics, census, units, the assembly tree and the source entity of every face]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P2 selections are stored as lists of PatchId, not as screen state]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P3 nothing above the backend interface knows the GPU technology; cache builds are cancellable jobs]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P5 B-spline faces become evaluated faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - rationale - docs/PRODUCT_ROADMAP.md
- [[Largest file (5.83 MB) fg inspect --json takes 129 ms and 24.1 MB of peak memory]] - concept - docs/reports/P1.md
- [[Layer 1 the exchange file (ISO 10303-21) read into a table of instances]] - concept - docs/specs/P1.md
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - concept - docs/specs/P1.md
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - concept - docs/ARCHITECTURE.md
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - rationale - docs/ARCHITECTURE.md
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - rationale - docs/PROJECT_BRIEF.md
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - concept - apps/fg/view_page.html
- [[Not in P1 distance, sign, B-spline evaluation, display, face matching, writing STEP]] - concept - docs/specs/P1.md
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - concept - docs/reports/P1.md
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - concept - docs/specs/P1.md
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - concept - docs/specs/P1.md
- [[P1.0 verify the public format sources and sample terms (entity table 135 entities, no mismatch)]] - concept - docs/TASKS.md
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - concept - docs/TASKS.md
- [[P1.12 real files (37 public files and two of the user's)]] - concept - docs/TASKS.md
- [[P1.2 exchange-file parser, tests first]] - concept - docs/TASKS.md
- [[P1.3 damaged-input and random-corruption tests]] - concept - docs/TASKS.md
- [[P1.4 test-file generator and the 38 generated models]] - concept - docs/TASKS.md
- [[P1.7 validation and measured tolerance]] - concept - docs/TASKS.md
- [[P1.8 assemblies]] - concept - docs/TASKS.md
- [[P1 STEP reader (own, read-only)]] - concept - docs/PROJECT_BRIEF.md
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - rationale - docs/DECISIONS.md
- [[R2 a part is one group of representations that describe the same shape]] - rationale - docs/DECISIONS.md
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - rationale - docs/DECISIONS.md
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - rationale - docs/DECISIONS.md
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - rationale - docs/DECISIONS.md
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - rationale - docs/DECISIONS.md
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - rationale - docs/DECISIONS.md
- [[R9 the reader stops after a fixed amount of work per file and says so]] - rationale - docs/DECISIONS.md
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - concept - docs/DECISIONS.md
- [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]] - rationale - apps/fg/view_page.html
- [[Rule 7 every reader is tested with damaged and randomly corrupted input]] - rationale - docs/specs/TEST_PLAN.md
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - rationale - docs/DECISIONS.md
- [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]] - concept - apps/fg/view_page.html
- [[Step 1 done fg inspect, fg view and the engine API]] - concept - README.md
- [[StoredReport]] - code - tests/report_test.cpp
- [[TestWithParamstdstring]] - code
- [[The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges]] - concept - apps/fg/view_page.html
- [[The executable fg, from main.cpp, linked to the command library]] - concept - apps/CMakeLists.txt
- [[The file is untrusted input diagnostics, never a crash, a hang or unbounded memory]] - rationale - docs/specs/P1.md
- [[The inspection tool fg inspect file --json]] - concept - docs/specs/P1.md
- [[The page of fg view is embedded in the tool as bytes at build time]] - concept - apps/CMakeLists.txt
- [[The page writes its counts and status into data attributes of the body for checks from outside]] - concept - apps/fg/view_page.html
- [[Trying it fg inspect and fg view on a generated test model; exit codes 0, 2 and 1]] - concept - README.md
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - concept - apps/fg/view_page.html
- [[U7 a minimal command-line tool in P1 to inspect a STEP file; Python bindings from P2]] - rationale - docs/DECISIONS.md
- [[Unverified the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves]] - concept - docs/OPEN_QUESTIONS.md
- [[WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection]] - concept - apps/fg/view_page.html
- [[What exists after P1 the reader, fg inspect, fg view, the engine facade]] - concept - docs/reports/P1.md
- [[appsCMakeLists.txt]] - document - apps/CMakeLists.txt
- [[fcntl]] - concept
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - concept - tests/CMakeLists.txt
- [[fgmain.cpp]] - code - apps/fg/main.cpp
- [[fgview_page.html]] - document - apps/fg/view_page.html
- [[inspect()]] - code - apps/fg/cli.cpp
- [[io]] - concept
- [[main()]] - code - apps/fg/main.cpp
- [[reportsP1]] - document - docs/reports/P1.md
- [[specsP1]] - document - docs/specs/P1.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_133
SORT file.name ASC
```

## Connections to other communities
- 14 edges to [[_COMMUNITY_Community 96]]
- 12 edges to [[_COMMUNITY_Community 137]]
- 9 edges to [[_COMMUNITY_Community 3]]
- 8 edges to [[_COMMUNITY_Community 26]]
- 6 edges to [[_COMMUNITY_Community 235]]
- 6 edges to [[_COMMUNITY_Community 16]]
- 5 edges to [[_COMMUNITY_Community 88]]
- 5 edges to [[_COMMUNITY_Community 38]]
- 5 edges to [[_COMMUNITY_Community 2]]
- 4 edges to [[_COMMUNITY_Community 50]]
- 4 edges to [[_COMMUNITY_Community 47]]
- 3 edges to [[_COMMUNITY_Community 76]]
- 3 edges to [[_COMMUNITY_Community 62]]
- 3 edges to [[_COMMUNITY_Community 82]]
- 3 edges to [[_COMMUNITY_Community 97]]
- 3 edges to [[_COMMUNITY_Community 5]]
- 2 edges to [[_COMMUNITY_Community 149]]
- 2 edges to [[_COMMUNITY_Community 60]]
- 2 edges to [[_COMMUNITY_Community 70]]
- 2 edges to [[_COMMUNITY_Community 0]]
- 2 edges to [[_COMMUNITY_Community 84]]
- 2 edges to [[_COMMUNITY_Community 117]]
- 2 edges to [[_COMMUNITY_Community 152]]
- 2 edges to [[_COMMUNITY_Diagnostics Test Helpers]]
- 2 edges to [[_COMMUNITY_Community 43]]
- 1 edge to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Community 190]]
- 1 edge to [[_COMMUNITY_Community 150]]
- 1 edge to [[_COMMUNITY_Community 68]]
- 1 edge to [[_COMMUNITY_Community 92]]
- 1 edge to [[_COMMUNITY_Community 142]]
- 1 edge to [[_COMMUNITY_Community 55]]
- 1 edge to [[_COMMUNITY_Community 87]]
- 1 edge to [[_COMMUNITY_Community 200]]
- 1 edge to [[_COMMUNITY_Community 168]]
- 1 edge to [[_COMMUNITY_Community 7]]
- 1 edge to [[_COMMUNITY_Community 36]]
- 1 edge to [[_COMMUNITY_Community 214]]

## Top bridge nodes
- [[P1 STEP reader (own, read-only)]] - degree 29, connects to 10 communities
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - degree 16, connects to 6 communities
- [[specsP1]] - degree 13, connects to 5 communities
- [[inspect()]] - degree 11, connects to 4 communities
- [[fgmain.cpp]] - degree 11, connects to 4 communities
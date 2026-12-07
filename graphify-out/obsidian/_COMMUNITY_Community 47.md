---
type: community
members: 50
---

# Community 47

**Members:** 50 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[C3 cut playback, 3-axis and 3+2]] - concept - docs/PROJECT_BRIEF.md
- [[C4 simple toolpath generators on the field]] - concept - docs/PROJECT_BRIEF.md
- [[C4 the Mazak machine control options and sample programs are needed for Q3]] - concept - docs/OPEN_QUESTIONS.md
- [[Controller-neutral toolpath format moves with the tool axis as a direction; arcs stay arcs]] - concept - docs/ARCHITECTURE.md
- [[Drawing generation views from patch-id changes, sections as 2D fields, dimensions attached by PatchId]] - concept - docs/ARCHITECTURE.md
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - concept - docs/ARCHITECTURE.md
- [[Every answer names the STEP face that produced it]] - concept - docs/interactives/w03-face-set.html
- [[Face table of an imported solid STEP entity id, name, surface kind and geometric signature]] - concept - docs/ARCHITECTURE.md
- [[First post-processor target Mazak ISO on a VARIAXIS 630-5X with an M640M]] - concept - docs/PROJECT_BRIEF.md
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[Hook C3 the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook C4 a strategy is a function registered by name that returns a toolpath]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M4 motion is expressed as tool poses over time, independent of any machine]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M5 curves traced on fields are a reusable result type with identity]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M6 accessibility is a query with a bound, not a voxel map]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M7 feature history as a view, sketch profiles, blends, mass properties, meshing, names for split faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P1 the importer returns diagnostics, census, units, the assembly tree and the source entity of every face]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P2 selections are stored as lists of PatchId, not as screen state]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P5 B-spline faces become evaluated faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - rationale - docs/PRODUCT_ROADMAP.md
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - rationale - docs/ARCHITECTURE.md
- [[M7 CAD modeling layer]] - concept - docs/PROJECT_BRIEF.md
- [[Machine models a chain of axes with solids that are fields; collision is queryclearance]] - concept - docs/ARCHITECTURE.md
- [[Mass properties as enclosures computed from ranges]] - concept - docs/ARCHITECTURE.md
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - concept - docs/ARCHITECTURE.md
- [[P2 criterion 12 face and instance identity equals the brute-force nearest face]] - concept - docs/specs/P2.md
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - rationale - docs/PROJECT_BRIEF.md
- [[Post-processors one per target controller behind one interface; the G-code reader is the inverse]] - concept - docs/ARCHITECTURE.md
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - concept - docs/ARCHITECTURE.md
- [[Q1.1 Feature tree]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q1.3 Features extrude, revolve, hole, pattern, shell, blends]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q2.2 Tool library]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q2.4 Simulation view]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q2.5 Machine models kinematics, travel limits, collision]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q2 CAM application]] - concept - docs/PROJECT_BRIEF.md
- [[Q3.1 Post-processor framework]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q3.2 Mazak ISO post]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q3.3 Verifying the emitted G-code]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q3.4 Posts for our own controllers]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q3 output, post-processors and G-code for our own controllers]] - concept - docs/PROJECT_BRIEF.md
- [[Q4.1 Views and sections]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.2 Dimensions and annotations]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.3 Drawing output (DXF and PDF)]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4 drawings and 2D import]] - concept - docs/PROJECT_BRIEF.md
- [[Question for the user parametric feature history, API-first, or both]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - concept - docs/ARCHITECTURE.md
- [[U1 the CAD user model is API-first first; feature history comes later as a view over the same graph]] - rationale - docs/DECISIONS.md
- [[What each status promises certified, bound-only, unknown]] - concept - docs/ARCHITECTURE.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_47
SORT file.name ASC
```

## Connections to other communities
- 25 edges to [[_COMMUNITY_Community 2]]
- 16 edges to [[_COMMUNITY_Community 3]]
- 14 edges to [[_COMMUNITY_Community 24]]
- 12 edges to [[_COMMUNITY_Community 16]]
- 11 edges to [[_COMMUNITY_Community 96]]
- 7 edges to [[_COMMUNITY_Community 26]]
- 5 edges to [[_COMMUNITY_Community 5]]
- 1 edge to [[_COMMUNITY_Community 62]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Community 88]]
- 1 edge to [[_COMMUNITY_Community 133]]
- 1 edge to [[_COMMUNITY_Community 36]]

## Top bridge nodes
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - degree 19, connects to 5 communities
- [[M7 CAD modeling layer]] - degree 19, connects to 4 communities
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - degree 16, connects to 4 communities
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - degree 13, connects to 4 communities
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - degree 9, connects to 4 communities
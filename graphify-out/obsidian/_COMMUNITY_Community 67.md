---
type: community
members: 43
---

# Community 67

**Members:** 43 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - rationale - docs/interactives/w11-whole-stack.html
- [[C3 cut playback, 3-axis and 3+2]] - concept - docs/PROJECT_BRIEF.md
- [[C4 the Mazak machine control options and sample programs are needed for Q3]] - concept - docs/OPEN_QUESTIONS.md
- [[Controller-neutral toolpath format moves with the tool axis as a direction; arcs stay arcs]] - concept - docs/ARCHITECTURE.md
- [[Drawing generation views from patch-id changes, sections as 2D fields, dimensions attached by PatchId]] - concept - docs/ARCHITECTURE.md
- [[Every answer names the STEP face that produced it]] - concept - docs/interactives/w03-face-set.html
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - rationale - docs/ARCHITECTURE.md
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[Face table of an imported solid STEP entity id, name, surface kind and geometric signature]] - concept - docs/ARCHITECTURE.md
- [[First post-processor target Mazak ISO on a VARIAXIS 630-5X with an M640M]] - concept - docs/PROJECT_BRIEF.md
- [[Hook C3 the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - concept - docs/PRODUCT_ROADMAP.md
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - rationale - docs/ARCHITECTURE.md
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - concept - docs/ARCHITECTURE.md
- [[Machine models a chain of axes with solids that are fields; collision is queryclearance]] - concept - docs/ARCHITECTURE.md
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - concept - docs/ARCHITECTURE.md
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - concept - docs/ARCHITECTURE.md
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - concept - docs/specs/P1.md
- [[P2 criterion 12 face and instance identity equals the brute-force nearest face]] - concept - docs/specs/P2.md
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - rationale - docs/PROJECT_BRIEF.md
- [[Post-processors one per target controller behind one interface; the G-code reader is the inverse]] - concept - docs/ARCHITECTURE.md
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - concept - docs/ARCHITECTURE.md
- [[Q2.1 Setups (the stock may be the result of the previous setup)]] - concept - docs/PRODUCT_ROADMAP.md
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
- [[Q5.1 Inspection plan]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.2 Probe paths]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.3 Deviation reports]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.4 Output for measuring machines]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5 CMM inspection]] - concept - docs/PROJECT_BRIEF.md
- [[Queries closest point, ray and sphere cast, engagement volume, collision, clearance]] - concept - docs/PROJECT_BRIEF.md
- [[The API is batch-first arrays in, arrays out]] - rationale - docs/ARCHITECTURE.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_67
SORT file.name ASC
```

## Connections to other communities
- 16 edges to [[_COMMUNITY_Community 2]]
- 14 edges to [[_COMMUNITY_Community 3]]
- 13 edges to [[_COMMUNITY_Community 47]]
- 9 edges to [[_COMMUNITY_Community 204]]
- 6 edges to [[_COMMUNITY_Community 133]]
- 5 edges to [[_COMMUNITY_Community 5]]
- 5 edges to [[_COMMUNITY_Community 9]]
- 2 edges to [[_COMMUNITY_Community 36]]
- 1 edge to [[_COMMUNITY_Community 21]]
- 1 edge to [[_COMMUNITY_Community 84]]
- 1 edge to [[_COMMUNITY_Community 232]]

## Top bridge nodes
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - degree 19, connects to 7 communities
- [[C3 cut playback, 3-axis and 3+2]] - degree 15, connects to 4 communities
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - degree 13, connects to 4 communities
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - degree 7, connects to 4 communities
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - degree 11, connects to 3 communities
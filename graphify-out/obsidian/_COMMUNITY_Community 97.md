---
type: community
members: 32
---

# Community 97

**Members:** 32 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - rationale - docs/interactives/w11-whole-stack.html
- [[C3 cut playback, 3-axis and 3+2]] - concept - docs/PROJECT_BRIEF.md
- [[C4 the Mazak machine control options and sample programs are needed for Q3]] - concept - docs/OPEN_QUESTIONS.md
- [[Controller-neutral toolpath format moves with the tool axis as a direction; arcs stay arcs]] - concept - docs/ARCHITECTURE.md
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - rationale - docs/ARCHITECTURE.md
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[First post-processor target Mazak ISO on a VARIAXIS 630-5X with an M640M]] - concept - docs/PROJECT_BRIEF.md
- [[For 1M points the copy over PCIe is a large share of GPU time, so keeping data on the GPU matters as much as the chip]] - rationale - docs/interactives/w09-gpu-generations.html
- [[Hook C3 the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame]] - concept - docs/PRODUCT_ROADMAP.md
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - concept - docs/ARCHITECTURE.md
- [[Machine models a chain of axes with solids that are fields; collision is queryclearance]] - concept - docs/ARCHITECTURE.md
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - concept - docs/ARCHITECTURE.md
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - concept - docs/specs/P1.md
- [[Post-processors one per target controller behind one interface; the G-code reader is the inverse]] - concept - docs/ARCHITECTURE.md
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
- [[Q5.1 Inspection plan]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.2 Probe paths]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.3 Deviation reports]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.4 Output for measuring machines]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5 CMM inspection]] - concept - docs/PROJECT_BRIEF.md
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - concept - docs/ARCHITECTURE.md
- [[Queries closest point, ray and sphere cast, engagement volume, collision, clearance]] - concept - docs/PROJECT_BRIEF.md
- [[The API is batch-first arrays in, arrays out]] - rationale - docs/ARCHITECTURE.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_97
SORT file.name ASC
```

## Connections to other communities
- 11 edges to [[_COMMUNITY_Community 2]]
- 9 edges to [[_COMMUNITY_Community 47]]
- 6 edges to [[_COMMUNITY_Community 16]]
- 5 edges to [[_COMMUNITY_Community 26]]
- 4 edges to [[_COMMUNITY_Community 3]]
- 4 edges to [[_COMMUNITY_Community 5]]
- 2 edges to [[_COMMUNITY_Community 133]]
- 1 edge to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Community 21]]
- 1 edge to [[_COMMUNITY_Community 24]]
- 1 edge to [[_COMMUNITY_Community 96]]

## Top bridge nodes
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - degree 14, connects to 6 communities
- [[C3 cut playback, 3-axis and 3+2]] - degree 15, connects to 3 communities
- [[Q5 CMM inspection]] - degree 9, connects to 2 communities
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - degree 6, connects to 2 communities
- [[Q2 CAM application]] - degree 6, connects to 2 communities
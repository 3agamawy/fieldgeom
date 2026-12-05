---
type: community
members: 28
---

# CAM, CMM and Queries

**Members:** 28 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]]: 10
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 9
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 5
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 1
- [[interactivesw08-brep-vs-field.html|docs/interactives/w08-brep-vs-field.html]]: 1
- [[interactivesw11-whole-stack.html|docs/interactives/w11-whole-stack.html]]: 1
- [[refsREADING_LIST|docs/refs/READING_LIST.md]]: 1
<!-- context:end -->

## Members
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - rationale - docs/interactives/w11-whole-stack.html
- [[ADF  brick cache (sparse adaptive structure, derived)]] - concept - docs/PROJECT_BRIEF.md
- [[C3 cut playback, 3-axis and 3+2]] - concept - docs/PROJECT_BRIEF.md
- [[C4 the Mazak machine control options and sample programs are needed for Q3]] - concept - docs/OPEN_QUESTIONS.md
- [[Controller-neutral toolpath format moves with the tool axis as a direction; arcs stay arcs]] - concept - docs/ARCHITECTURE.md
- [[First post-processor target Mazak ISO on a VARIAXIS 630-5X with an M640M]] - concept - docs/PROJECT_BRIEF.md
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[Hook C3 the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame]] - concept - docs/PRODUCT_ROADMAP.md
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - concept - docs/ARCHITECTURE.md
- [[Liu et al. 2020 Optimal Path Planning for Automated Dimensional Inspection]] - paper - docs/refs/READING_LIST.md
- [[Machine models a chain of axes with solids that are fields; collision is queryclearance]] - concept - docs/ARCHITECTURE.md
- [[Post-processors one per target controller behind one interface; the G-code reader is the inverse]] - concept - docs/ARCHITECTURE.md
- [[Q2.2 Tool library]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q2.4 Simulation view]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q2.5 Machine models kinematics, travel limits, collision]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q2 CAM application]] - concept - docs/PROJECT_BRIEF.md
- [[Q3.1 Post-processor framework]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q3.2 Mazak ISO post]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q3.3 Verifying the emitted G-code]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q3.4 Posts for our own controllers]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q3 output, post-processors and G-code for our own controllers]] - concept - docs/PROJECT_BRIEF.md
- [[Q5.2 Probe paths]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.4 Output for measuring machines]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5 CMM inspection]] - concept - docs/PROJECT_BRIEF.md
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - concept - docs/ARCHITECTURE.md
- [[Queries closest point, ray and sphere cast, engagement volume, collision, clearance]] - concept - docs/PROJECT_BRIEF.md
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - concept - docs/PROJECT_BRIEF.md
- [[Technical requirements (brief section 3)]] - concept - docs/PROJECT_BRIEF.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/CAM_CMM_and_Queries
SORT file.name ASC
```

## Connections to other communities
- 10 edges to [[_COMMUNITY_Reading List Papers]]
- 9 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 9 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 6 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 4 edges to [[_COMMUNITY_Explainer Pages]]
- 3 edges to [[_COMMUNITY_Open Questions and Later Items]]
- 2 edges to [[_COMMUNITY_Reference Rules and Papers]]
- 2 edges to [[_COMMUNITY_Cuts, Culling, User Decisions]]
- 2 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 1 edge to [[_COMMUNITY_B-rep Topology Types]]
- 1 edge to [[_COMMUNITY_Modules and Layering]]
- 1 edge to [[_COMMUNITY_View Page and Decisions]]

## Top bridge nodes
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - degree 14, connects to 7 communities
- [[C3 cut playback, 3-axis and 3+2]] - degree 15, connects to 4 communities
- [[Technical requirements (brief section 3)]] - degree 8, connects to 4 communities
- [[Q2 CAM application]] - degree 6, connects to 3 communities
- [[Q5 CMM inspection]] - degree 9, connects to 2 communities
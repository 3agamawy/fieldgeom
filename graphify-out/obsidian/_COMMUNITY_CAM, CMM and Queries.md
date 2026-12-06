---
type: community
members: 26
---

# CAM, CMM and Queries

**Members:** 26 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]]: 12
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 6
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 5
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 1
- [[interactivesw11-whole-stack.html|docs/interactives/w11-whole-stack.html]]: 1
- [[refsREADING_LIST|docs/refs/READING_LIST.md]]: 1
<!-- context:end -->

## Members
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - rationale - docs/interactives/w11-whole-stack.html
- [[C4 the Mazak machine control options and sample programs are needed for Q3]] - concept - docs/OPEN_QUESTIONS.md
- [[Controller-neutral toolpath format moves with the tool axis as a direction; arcs stay arcs]] - concept - docs/ARCHITECTURE.md
- [[First post-processor target Mazak ISO on a VARIAXIS 630-5X with an M640M]] - concept - docs/PROJECT_BRIEF.md
- [[Hook C3 the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame]] - concept - docs/PRODUCT_ROADMAP.md
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - concept - docs/ARCHITECTURE.md
- [[Liu et al. 2020 Optimal Path Planning for Automated Dimensional Inspection]] - paper - docs/refs/READING_LIST.md
- [[Machine models a chain of axes with solids that are fields; collision is queryclearance]] - concept - docs/ARCHITECTURE.md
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
- [[Q5.2 Probe paths]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.3 Deviation reports]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.4 Output for measuring machines]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5 CMM inspection]] - concept - docs/PROJECT_BRIEF.md
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - concept - docs/ARCHITECTURE.md
- [[Queries closest point, ray and sphere cast, engagement volume, collision, clearance]] - concept - docs/PROJECT_BRIEF.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/CAM_CMM_and_Queries
SORT file.name ASC
```

## Connections to other communities
- 15 edges to [[_COMMUNITY_Reading List Papers]]
- 7 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 7 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 6 edges to [[_COMMUNITY_Community 7]]
- 4 edges to [[_COMMUNITY_Community 2]]
- 2 edges to [[_COMMUNITY_Explainer Pages]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_B-rep Topology Types]]
- 1 edge to [[_COMMUNITY_Community 51]]

## Top bridge nodes
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - degree 14, connects to 6 communities
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - degree 13, connects to 5 communities
- [[Q5 CMM inspection]] - degree 9, connects to 2 communities
- [[Q2 CAM application]] - degree 6, connects to 2 communities
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - degree 4, connects to 2 communities
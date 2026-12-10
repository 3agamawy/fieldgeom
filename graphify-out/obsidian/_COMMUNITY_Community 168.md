---
type: community
members: 48
---

# Community 168

**Members:** 48 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - rationale - docs/interactives/w11-whole-stack.html
- [[Added to step 2 on 2026-12-05 part 2a (slimmed P2 with slices), 2b (fields without STEP), 2c (the feature layer)]] - concept - docs/specs/P2.md
- [[As built in step 2b the canonical JSON document is the shape file; diff and the store for imported data are not built yet]] - concept - docs/ARCHITECTURE.md
- [[C3 cut playback, 3-axis and 3+2]] - concept - docs/PROJECT_BRIEF.md
- [[C4 simple toolpath generators on the field]] - concept - docs/PROJECT_BRIEF.md
- [[C4 the Mazak machine control options and sample programs are needed for Q3]] - concept - docs/OPEN_QUESTIONS.md
- [[Changed on 2026-12-05 GATE S1 is open; step 2 is built in parts 2a, 2b and 2c with a cost line after each, and 2d (B-spline edge curves) follows behind its own gate]] - concept - docs/COST_PLAN.md
- [[Controller-neutral toolpath format moves with the tool axis as a direction; arcs stay arcs]] - concept - docs/ARCHITECTURE.md
- [[First post-processor target Mazak ISO on a VARIAXIS 630-5X with an M640M]] - concept - docs/PROJECT_BRIEF.md
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - rationale - docs/DECISIONS.md
- [[Hook C3 the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook C4 a strategy is a function registered by name that returns a toolpath]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M4 motion is expressed as tool poses over time, independent of any machine]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M5 curves traced on fields are a reusable result type with identity]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M6 accessibility is a query with a bound, not a voxel map]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M7 feature history as a view, sketch profiles, blends, mass properties, meshing, names for split faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P1 the importer returns diagnostics, census, units, the assembly tree and the source entity of every face]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P5 B-spline faces become evaluated faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - rationale - docs/PRODUCT_ROADMAP.md
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - concept - docs/ARCHITECTURE.md
- [[Liu et al. 2020 Optimal Path Planning for Automated Dimensional Inspection]] - paper - docs/refs/READING_LIST.md
- [[Machine models a chain of axes with solids that are fields; collision is queryclearance]] - concept - docs/ARCHITECTURE.md
- [[Part 2b is done a shape can be written as a file without STEP; fg probe and fg view take a shape file]] - concept - docs/TASKS.md
- [[Part 2b, fields without STEP a shape file that fg probe and fg view accept; it is the graph's own canonical JSON]] - concept - docs/specs/P2.md
- [[Part 2b fields without STEP, the shape file; 321 of 321 tests pass on both compilers]] - concept - docs/reports/P2.md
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
- [[Q5.1 Inspection plan]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.2 Probe paths]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.3 Deviation reports]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.4 Output for measuring machines]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5 CMM inspection]] - concept - docs/PROJECT_BRIEF.md
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - concept - docs/ARCHITECTURE.md
- [[Queries closest point, ray and sphere cast, engagement volume, collision, clearance]] - concept - docs/PROJECT_BRIEF.md
- [[Serialization one canonical JSON document that always produces the same bytes]] - concept - docs/ARCHITECTURE.md
- [[Step 2 started on 2026-12-05 (GATE S1 open) parts 2a, 2b, 2c, then 2d B-spline edge curves behind its own gate]] - concept - docs/TASKS.md
- [[U18 step 2 started on 2026-12-05, which opens GATE S1]] - rationale - docs/DECISIONS.md
- [[U19 step 2 also gets fields without STEP and a feature layer]] - rationale - docs/DECISIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_168
SORT file.name ASC
```

## Connections to other communities
- 19 edges to [[_COMMUNITY_Community 2]]
- 10 edges to [[_COMMUNITY_Community 3]]
- 8 edges to [[_COMMUNITY_Community 47]]
- 7 edges to [[_COMMUNITY_Community 33]]
- 6 edges to [[_COMMUNITY_Community 204]]
- 4 edges to [[_COMMUNITY_Community 9]]
- 3 edges to [[_COMMUNITY_Community 35]]
- 3 edges to [[_COMMUNITY_Community 5]]
- 2 edges to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Community 50]]
- 1 edge to [[_COMMUNITY_Community 31]]
- 1 edge to [[_COMMUNITY_Community 92]]
- 1 edge to [[_COMMUNITY_Community 78]]

## Top bridge nodes
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - degree 16, connects to 6 communities
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - degree 14, connects to 4 communities
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - degree 13, connects to 4 communities
- [[C3 cut playback, 3-axis and 3+2]] - degree 15, connects to 2 communities
- [[Serialization one canonical JSON document that always produces the same bytes]] - degree 6, connects to 2 communities
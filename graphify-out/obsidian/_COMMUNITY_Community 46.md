---
type: community
members: 22
---

# Community 46

**Members:** 22 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[C1 proposed pass criteria the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism]] - concept - docs/specs/C1.md
- [[C1 status a proposal, not approved and not due until Phase 2; the old M1 spec kept as written]] - concept - docs/specs/C1.md
- [[C1 cusp test and sweep tests]] - concept - docs/PROJECT_BRIEF.md
- [[Expected cusp height 0.6251 um for R = 2 mm and s = 100 um]] - concept - docs/PROJECT_BRIEF.md
- [[Expected cusp height R - sqrt(R2 - (s2)2) = 0.000625097686779504 mm]] - concept - docs/specs/C1.md
- [[Hook C1 and C2 a sweep is a leaf with the move index as its instance; cells record the first move that cut them]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook C4 a strategy is a function registered by name that returns a toolpath]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M4 motion is expressed as tool poses over time, independent of any machine]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M5 curves traced on fields are a reusable result type with identity]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M6 accessibility is a query with a bound, not a voxel map]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M7 feature history as a view, sketch profiles, blends, mass properties, meshing, names for split faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P2 selections are stored as lists of PatchId, not as screen state]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P3 nothing above the backend interface knows the GPU technology; cache builds are cancellable jobs]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P5 B-spline faces become evaluated faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - rationale - docs/PRODUCT_ROADMAP.md
- [[M1 was the closed-form cusp test, 0.6251 um]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[P2 foundation Interval, primitives, graph, compile, the CPU evaluator with the witness check, probe and closest point]] - concept - docs/specs/P2.md
- [[The revolved 2D profile moves out of P2 and is built with C1 or P5, whichever comes first]] - rationale - docs/specs/P2.md
- [[The witness check moves into P2]] - rationale - docs/specs/P2.md
- [[U14 the C1 pass criteria are explained and confirmed before C1 starts]] - rationale - docs/DECISIONS.md
- [[What C1 builds tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark]] - concept - docs/specs/C1.md
- [[specsC1]] - document - docs/specs/C1.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_46
SORT file.name ASC
```

## Connections to other communities
- 12 edges to [[_COMMUNITY_Community 5]]
- 5 edges to [[_COMMUNITY_Community 33]]
- 4 edges to [[_COMMUNITY_Community 2]]
- 3 edges to [[_COMMUNITY_Community 10]]
- 3 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 2 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Community 7]]
- 1 edge to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Community 79]]
- 1 edge to [[_COMMUNITY_Job Context]]

## Top bridge nodes
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - degree 16, connects to 7 communities
- [[specsC1]] - degree 8, connects to 3 communities
- [[C1 cusp test and sweep tests]] - degree 9, connects to 2 communities
- [[M1 was the closed-form cusp test, 0.6251 um]] - degree 4, connects to 2 communities
- [[Hook C1 and C2 a sweep is a leaf with the move index as its instance; cells record the first move that cut them]] - degree 4, connects to 2 communities
---
type: community
members: 28
---

# Cuts, Culling, User Decisions

**Members:** 28 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsDECISIONS|docs/DECISIONS.md]]: 8
- [[specsC1|docs/specs/C1.md]]: 6
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 4
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 3
- [[specsP2|docs/specs/P2.md]]: 3
- [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]]: 1
- [[archivePROJECT_BRIEF_v1|docs/archive/PROJECT_BRIEF_v1.md]]: 1
- [[interactivesw04-bvh.html|docs/interactives/w04-bvh.html]]: 1
- [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]]: 1
<!-- context:end -->

## Members
- [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]] - rationale - docs/interactives/w04-bvh.html
- [[C1 proposed pass criteria the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism]] - concept - docs/specs/C1.md
- [[C1 status a proposal, not approved and not due until Phase 2; the old M1 spec kept as written]] - concept - docs/specs/C1.md
- [[C1 tests kept from the first plan]] - concept - docs/specs/TEST_PLAN.md
- [[C1 cusp test and sweep tests]] - concept - docs/PROJECT_BRIEF.md
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - concept - docs/PROJECT_BRIEF.md
- [[Decisions made by the user (U1 to U17)]] - concept - docs/DECISIONS.md
- [[Expected cusp height 0.6251 um for R = 2 mm and s = 100 um]] - concept - docs/PROJECT_BRIEF.md
- [[Expected cusp height R - sqrt(R2 - (s2)2) = 0.000625097686779504 mm]] - concept - docs/specs/C1.md
- [[Hook C1 and C2 a sweep is a leaf with the move index as its instance; cells record the first move that cut them]] - concept - docs/PRODUCT_ROADMAP.md
- [[M1 was the closed-form cusp test, 0.6251 um]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - rationale - docs/DECISIONS.md
- [[P2 foundation Interval, primitives, graph, compile, the CPU evaluator with the witness check, probe and closest point]] - concept - docs/specs/P2.md
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - concept - docs/ARCHITECTURE.md
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - rationale - docs/ARCHITECTURE.md
- [[Stock = base minus the union of sweeps exact inside, lower bound outside]] - concept - docs/ARCHITECTURE.md
- [[The cusp test a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart]] - concept - docs/specs/C1.md
- [[The revolved 2D profile moves out of P2 and is built with C1 or P5, whichever comes first]] - rationale - docs/specs/P2.md
- [[The witness check moves into P2]] - rationale - docs/specs/P2.md
- [[Tool sweeps behind an interface stock = base shape minus the union of swept tools]] - concept - docs/PROJECT_BRIEF.md
- [[U13 the project's own code has no licence yet]] - rationale - docs/DECISIONS.md
- [[U14 the C1 pass criteria are explained and confirmed before C1 starts]] - rationale - docs/DECISIONS.md
- [[U2 the names fieldgeom and fg are kept]] - rationale - docs/DECISIONS.md
- [[U4 identical for culling means value, gradient, patch id and status, bit for bit]] - rationale - docs/DECISIONS.md
- [[U5 the 500,000-move workload is a ball-end raster finishing pattern on a 100 mm block, designed for 16 GB of RAM]] - rationale - docs/DECISIONS.md
- [[U8 named parameters only; expressions in M7; angles in radians]] - rationale - docs/DECISIONS.md
- [[What C1 builds tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark]] - concept - docs/specs/C1.md
- [[specsC1]] - document - docs/specs/C1.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Cuts_Culling_User_Decisions
SORT file.name ASC
```

## Connections to other communities
- 12 edges to [[_COMMUNITY_Reading List Papers]]
- 10 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 6 edges to [[_COMMUNITY_Reference Rules and Papers]]
- 5 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 4 edges to [[_COMMUNITY_Open Questions and Later Items]]
- 4 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 2 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 2 edges to [[_COMMUNITY_Test Plan Rules]]
- 2 edges to [[_COMMUNITY_Explainer Pages]]
- 1 edge to [[_COMMUNITY_Tooling Decisions]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Step 1 Commands and Report]]
- 1 edge to [[_COMMUNITY_Python Bindings Plan]]
- 1 edge to [[_COMMUNITY_P1 Work Items]]

## Top bridge nodes
- [[Decisions made by the user (U1 to U17)]] - degree 18, connects to 9 communities
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - degree 12, connects to 5 communities
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - degree 11, connects to 4 communities
- [[C1 cusp test and sweep tests]] - degree 9, connects to 2 communities
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - degree 7, connects to 2 communities
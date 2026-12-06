---
type: community
members: 43
---

# Assembly Representation Mapping

**Members:** 43 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]] - rationale - docs/interactives/w04-bvh.html
- [[Brute-force reference sizes spacing 0.02 mm, 100 scenes of 200 points, 100,000 points per imported model]] - concept - docs/specs/TEST_PLAN.md
- [[Brute-force reference surface samples are kept only where the composite field changes sign]] - concept - docs/specs/C1.md
- [[C1 proposed pass criteria the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism]] - concept - docs/specs/C1.md
- [[C1 status a proposal, not approved and not due until Phase 2; the old M1 spec kept as written]] - concept - docs/specs/C1.md
- [[C1 tests kept from the first plan]] - concept - docs/specs/TEST_PLAN.md
- [[C1 cusp test and sweep tests]] - concept - docs/PROJECT_BRIEF.md
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - concept - docs/PROJECT_BRIEF.md
- [[Decisions made by the user (U1 to U17)]] - concept - docs/DECISIONS.md
- [[Equal accuracy needs a definition before the voxel baseline is built]] - concept - docs/refs/READING_LIST.md
- [[Expected cusp height 0.6251 um for R = 2 mm and s = 100 um]] - concept - docs/PROJECT_BRIEF.md
- [[Expected cusp height R - sqrt(R2 - (s2)2) = 0.000625097686779504 mm]] - concept - docs/specs/C1.md
- [[Hook C1 and C2 a sweep is a leaf with the move index as its instance; cells record the first move that cut them]] - concept - docs/PRODUCT_ROADMAP.md
- [[Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[M1 was the closed-form cusp test, 0.6251 um]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - rationale - docs/DECISIONS.md
- [[P2 foundation Interval, primitives, graph, compile, the CPU evaluator with the witness check, probe and closest point]] - concept - docs/specs/P2.md
- [[P2 tests by module]] - concept - docs/specs/TEST_PLAN.md
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - concept - docs/ARCHITECTURE.md
- [[Property tests on random scenes of two to eight primitives]] - concept - docs/specs/C1.md
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - rationale - docs/ARCHITECTURE.md
- [[Question for the user parametric feature history, API-first, or both]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Stock = base minus the union of sweeps exact inside, lower bound outside]] - concept - docs/ARCHITECTURE.md
- [[Sweep methods LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4]] - concept - docs/ARCHITECTURE.md
- [[Sweeps (section 8, Phase 2) ToolProfile, Motion and SweepMethod behind an interface]] - concept - docs/ARCHITECTURE.md
- [[Technical requirements (brief section 3)]] - concept - docs/PROJECT_BRIEF.md
- [[The cusp test a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart]] - concept - docs/specs/C1.md
- [[The revolved 2D profile moves out of P2 and is built with C1 or P5, whichever comes first]] - rationale - docs/specs/P2.md
- [[The witness check moves into P2]] - rationale - docs/specs/P2.md
- [[Tool sweeps behind an interface stock = base shape minus the union of swept tools]] - concept - docs/PROJECT_BRIEF.md
- [[U11 the three thesis-check definitions are settled before gate G1]] - rationale - docs/DECISIONS.md
- [[U13 the project's own code has no licence yet]] - rationale - docs/DECISIONS.md
- [[U14 the C1 pass criteria are explained and confirmed before C1 starts]] - rationale - docs/DECISIONS.md
- [[U1 the CAD user model is API-first first; feature history comes later as a view over the same graph]] - rationale - docs/DECISIONS.md
- [[U2 the names fieldgeom and fg are kept]] - rationale - docs/DECISIONS.md
- [[U4 identical for culling means value, gradient, patch id and status, bit for bit]] - rationale - docs/DECISIONS.md
- [[U5 the 500,000-move workload is a ball-end raster finishing pattern on a 100 mm block, designed for 16 GB of RAM]] - rationale - docs/DECISIONS.md
- [[U7 a minimal command-line tool in P1 to inspect a STEP file; Python bindings from P2]] - rationale - docs/DECISIONS.md
- [[U8 named parameters only; expressions in M7; angles in radians]] - rationale - docs/DECISIONS.md
- [[U9 the platform is a web application]] - rationale - docs/DECISIONS.md
- [[What C1 builds tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark]] - concept - docs/specs/C1.md
- [[specsC1]] - document - docs/specs/C1.md
- [[specsTEST_PLAN]] - document - docs/specs/TEST_PLAN.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Assembly_Representation_Mapping
SORT file.name ASC
```

## Connections to other communities
- 22 edges to [[_COMMUNITY_Community 0]]
- 9 edges to [[_COMMUNITY_Community 7]]
- 8 edges to [[_COMMUNITY_Community 17]]
- 7 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 7 edges to [[_COMMUNITY_JSON Writer]]
- 4 edges to [[_COMMUNITY_Assembly Reader]]
- 4 edges to [[_COMMUNITY_Exchange-File Records]]
- 3 edges to [[_COMMUNITY_Community 34]]
- 3 edges to [[_COMMUNITY_Community 5]]
- 2 edges to [[_COMMUNITY_Community 91]]
- 2 edges to [[_COMMUNITY_CLI Tests]]
- 1 edge to [[_COMMUNITY_Community 125]]
- 1 edge to [[_COMMUNITY_Community 27]]

## Top bridge nodes
- [[Technical requirements (brief section 3)]] - degree 8, connects to 6 communities
- [[Decisions made by the user (U1 to U17)]] - degree 18, connects to 5 communities
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - degree 12, connects to 4 communities
- [[specsTEST_PLAN]] - degree 9, connects to 4 communities
- [[Sweeps (section 8, Phase 2) ToolProfile, Motion and SweepMethod behind an interface]] - degree 6, connects to 3 communities
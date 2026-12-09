---
type: community
members: 36
---

# Community 16

**Members:** 36 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]] - rationale - docs/interactives/w04-bvh.html
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - paper - docs/refs/READING_LIST.md
- [[Brute-force reference sizes spacing 0.02 mm, 100 scenes of 200 points, 100,000 points per imported model]] - concept - docs/specs/TEST_PLAN.md
- [[Brute-force reference surface samples are kept only where the composite field changes sign]] - concept - docs/specs/C1.md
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
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - rationale - docs/DECISIONS.md
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - rationale - docs/DECISIONS.md
- [[Not adopted for values replacing far-away parts of the tree by a constant]] - rationale - docs/ARCHITECTURE.md
- [[P2 foundation Interval, primitives, graph, compile, the CPU evaluator with the witness check, probe and closest point]] - concept - docs/specs/P2.md
- [[P2 tests by module]] - concept - docs/specs/TEST_PLAN.md
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - concept - docs/ARCHITECTURE.md
- [[Property tests on random scenes of two to eight primitives]] - concept - docs/specs/C1.md
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - rationale - docs/ARCHITECTURE.md
- [[Question for the user parametric feature history, API-first, or both]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[The revolved 2D profile moves out of P2 and is built with C1 or P5, whichever comes first]] - rationale - docs/specs/P2.md
- [[The witness check moves into P2]] - rationale - docs/specs/P2.md
- [[U13 the project's own code has no licence yet]] - rationale - docs/DECISIONS.md
- [[U14 the C1 pass criteria are explained and confirmed before C1 starts]] - rationale - docs/DECISIONS.md
- [[U1 the CAD user model is API-first first; feature history comes later as a view over the same graph]] - rationale - docs/DECISIONS.md
- [[U2 the names fieldgeom and fg are kept]] - rationale - docs/DECISIONS.md
- [[U4 identical for culling means value, gradient, patch id and status, bit for bit]] - rationale - docs/DECISIONS.md
- [[U5 the 500,000-move workload is a ball-end raster finishing pattern on a 100 mm block, designed for 16 GB of RAM]] - rationale - docs/DECISIONS.md
- [[U7 a minimal command-line tool in P1 to inspect a STEP file; Python bindings from P2]] - rationale - docs/DECISIONS.md
- [[U8 named parameters only; expressions in M7; angles in radians]] - rationale - docs/DECISIONS.md
- [[What C1 builds tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark]] - concept - docs/specs/C1.md
- [[specsC1]] - document - docs/specs/C1.md
- [[specsTEST_PLAN]] - document - docs/specs/TEST_PLAN.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_16
SORT file.name ASC
```

## Connections to other communities
- 23 edges to [[_COMMUNITY_Community 2]]
- 10 edges to [[_COMMUNITY_Community 204]]
- 6 edges to [[_COMMUNITY_Community 78]]
- 5 edges to [[_COMMUNITY_Community 47]]
- 4 edges to [[_COMMUNITY_Community 168]]
- 3 edges to [[_COMMUNITY_Community 200]]
- 3 edges to [[_COMMUNITY_Community 36]]
- 2 edges to [[_COMMUNITY_Community 3]]
- 2 edges to [[_COMMUNITY_Community 5]]
- 1 edge to [[_COMMUNITY_Community 133]]
- 1 edge to [[_COMMUNITY_Community 87]]
- 1 edge to [[_COMMUNITY_Community 67]]

## Top bridge nodes
- [[Decisions made by the user (U1 to U17)]] - degree 18, connects to 6 communities
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - degree 12, connects to 4 communities
- [[specsTEST_PLAN]] - degree 9, connects to 4 communities
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - degree 11, connects to 3 communities
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - degree 11, connects to 3 communities
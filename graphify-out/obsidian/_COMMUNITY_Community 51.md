---
type: community
members: 44
---

# Community 51

**Members:** 44 nodes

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
- [[Equal accuracy needs a definition before the voxel baseline is built]] - concept - docs/refs/READING_LIST.md
- [[Expected cusp height 0.6251 um for R = 2 mm and s = 100 um]] - concept - docs/PROJECT_BRIEF.md
- [[Expected cusp height R - sqrt(R2 - (s2)2) = 0.000625097686779504 mm]] - concept - docs/specs/C1.md
- [[Hook C1 and C2 a sweep is a leaf with the move index as its instance; cells record the first move that cut them]] - concept - docs/PRODUCT_ROADMAP.md
- [[M1 was the closed-form cusp test, 0.6251 um]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - rationale - docs/DECISIONS.md
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - rationale - docs/DECISIONS.md
- [[Not adopted for values replacing far-away parts of the tree by a constant]] - rationale - docs/ARCHITECTURE.md
- [[P2 tests by module]] - concept - docs/specs/TEST_PLAN.md
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - concept - docs/ARCHITECTURE.md
- [[Process P5 each plan item gets a spec with pass criteria before it starts and a report with measured numbers when it ends]] - rationale - docs/DECISIONS.md
- [[Property tests on random scenes of two to eight primitives]] - concept - docs/specs/C1.md
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - rationale - docs/ARCHITECTURE.md
- [[Question for the user parametric feature history, API-first, or both]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Rule 1 tests before implementation]] - rationale - docs/specs/TEST_PLAN.md
- [[Rule 2 every tolerance is derived, not chosen]] - rationale - docs/specs/TEST_PLAN.md
- [[Rule 4 everything random is seeded]] - rationale - docs/specs/TEST_PLAN.md
- [[Rule 7 every reader is tested with damaged and randomly corrupted input]] - rationale - docs/specs/TEST_PLAN.md
- [[Test rules (seven)]] - concept - docs/specs/TEST_PLAN.md
- [[Tests before implementation; every claim comes from a test or benchmark that was run]] - rationale - docs/PROJECT_BRIEF.md
- [[The cusp test a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart]] - concept - docs/specs/C1.md
- [[U11 the three thesis-check definitions are settled before gate G1]] - rationale - docs/DECISIONS.md
- [[U13 the project's own code has no licence yet]] - rationale - docs/DECISIONS.md
- [[U14 the C1 pass criteria are explained and confirmed before C1 starts]] - rationale - docs/DECISIONS.md
- [[U1 the CAD user model is API-first first; feature history comes later as a view over the same graph]] - rationale - docs/DECISIONS.md
- [[U2 the names fieldgeom and fg are kept]] - rationale - docs/DECISIONS.md
- [[U4 identical for culling means value, gradient, patch id and status, bit for bit]] - rationale - docs/DECISIONS.md
- [[U5 the 500,000-move workload is a ball-end raster finishing pattern on a 100 mm block, designed for 16 GB of RAM]] - rationale - docs/DECISIONS.md
- [[U7 a minimal command-line tool in P1 to inspect a STEP file; Python bindings from P2]] - rationale - docs/DECISIONS.md
- [[U8 named parameters only; expressions in M7; angles in radians]] - rationale - docs/DECISIONS.md
- [[What C1 builds tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark]] - concept - docs/specs/C1.md
- [[What an item's report contains]] - concept - docs/specs/TEST_PLAN.md
- [[specsC1]] - document - docs/specs/C1.md
- [[specsTEST_PLAN]] - document - docs/specs/TEST_PLAN.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_51
SORT file.name ASC
```

## Connections to other communities
- 22 edges to [[_COMMUNITY_Reading List Papers]]
- 13 edges to [[_COMMUNITY_Community 2]]
- 8 edges to [[_COMMUNITY_Community 33]]
- 6 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 5 edges to [[_COMMUNITY_Community 7]]
- 4 edges to [[_COMMUNITY_Community 10]]
- 3 edges to [[_COMMUNITY_Explainer Pages]]
- 1 edge to [[_COMMUNITY_Step 1 Commands and Report]]
- 1 edge to [[_COMMUNITY_Fuzz Test]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_CAM, CMM and Queries]]
- 1 edge to [[_COMMUNITY_Community 43]]
- 1 edge to [[_COMMUNITY_Web Stack Licences]]
- 1 edge to [[_COMMUNITY_Community 55]]

## Top bridge nodes
- [[Decisions made by the user (U1 to U17)]] - degree 18, connects to 7 communities
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - degree 12, connects to 4 communities
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - degree 11, connects to 3 communities
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - degree 11, connects to 3 communities
- [[C1 cusp test and sweep tests]] - degree 9, connects to 3 communities
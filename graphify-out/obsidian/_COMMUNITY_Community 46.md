---
type: community
members: 35
---

# Community 46

**Members:** 35 nodes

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
- [[Expected cusp height 0.6251 um for R = 2 mm and s = 100 um]] - concept - docs/PROJECT_BRIEF.md
- [[Expected cusp height R - sqrt(R2 - (s2)2) = 0.000625097686779504 mm]] - concept - docs/specs/C1.md
- [[GoogleTest cases are discovered by CTest and labelled unit]] - concept - tests/CMakeLists.txt
- [[Hook C1 and C2 a sweep is a leaf with the move index as its instance; cells record the first move that cut them]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook C4 a strategy is a function registered by name that returns a toolpath]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M4 motion is expressed as tool poses over time, independent of any machine]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M5 curves traced on fields are a reusable result type with identity]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M6 accessibility is a query with a bound, not a voxel map]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P1 the importer returns diagnostics, census, units, the assembly tree and the source entity of every face]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P5 B-spline faces become evaluated faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - rationale - docs/PRODUCT_ROADMAP.md
- [[M1 was the closed-form cusp test, 0.6251 um]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - rationale - docs/DECISIONS.md
- [[P2 tests by module]] - concept - docs/specs/TEST_PLAN.md
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - concept - docs/ARCHITECTURE.md
- [[Property tests on random scenes of two to eight primitives]] - concept - docs/specs/C1.md
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - rationale - docs/ARCHITECTURE.md
- [[Stock = base minus the union of sweeps exact inside, lower bound outside]] - concept - docs/ARCHITECTURE.md
- [[T4 property tests use a small in-house seeded generator]] - rationale - docs/DECISIONS.md
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - concept - docs/specs/TEST_PLAN.md
- [[The cusp test a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart]] - concept - docs/specs/C1.md
- [[U14 the C1 pass criteria are explained and confirmed before C1 starts]] - rationale - docs/DECISIONS.md
- [[U4 identical for culling means value, gradient, patch id and status, bit for bit]] - rationale - docs/DECISIONS.md
- [[U5 the 500,000-move workload is a ball-end raster finishing pattern on a 100 mm block, designed for 16 GB of RAM]] - rationale - docs/DECISIONS.md
- [[What C1 builds tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark]] - concept - docs/specs/C1.md
- [[specsC1]] - document - docs/specs/C1.md
- [[specsTEST_PLAN]] - document - docs/specs/TEST_PLAN.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_46
SORT file.name ASC
```

## Connections to other communities
- 18 edges to [[_COMMUNITY_Community 5]]
- 11 edges to [[_COMMUNITY_Community 33]]
- 6 edges to [[_COMMUNITY_Community 10]]
- 5 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 5 edges to [[_COMMUNITY_Community 7]]
- 3 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 3 edges to [[_COMMUNITY_Community 2]]
- 2 edges to [[_COMMUNITY_Explainer Pages]]
- 2 edges to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_Community 26]]
- 1 edge to [[_COMMUNITY_Community 94]]
- 1 edge to [[_COMMUNITY_Web Stack Licences]]
- 1 edge to [[_COMMUNITY_Community 76]]

## Top bridge nodes
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - degree 16, connects to 8 communities
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - degree 12, connects to 6 communities
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - degree 11, connects to 4 communities
- [[C1 cusp test and sweep tests]] - degree 9, connects to 3 communities
- [[specsTEST_PLAN]] - degree 9, connects to 3 communities
---
type: community
members: 16
---

# Community 121

**Members:** 16 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Deterministic, seeded, no hidden global state]] - rationale - docs/PROJECT_BRIEF.md
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - concept - docs/ARCHITECTURE.md
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - concept - docs/ARCHITECTURE.md
- [[Interval arithmetic for bounds and culling, not sampled culling]] - rationale - docs/PROJECT_BRIEF.md
- [[Leaf-level instructions the tape is made of whole leaves, not arithmetic]] - rationale - docs/ARCHITECTURE.md
- [[N13 the in-trim test is three-valued (inside, outside, undecided), computed on intervals]] - rationale - docs/DECISIONS.md
- [[N2 tape instructions are whole primitives, not arithmetic operations]] - rationale - docs/DECISIONS.md
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - rationale - docs/DECISIONS.md
- [[N4 the CPU reference evaluates points as degenerate intervals]] - rationale - docs/DECISIONS.md
- [[N5 kernels use only correctly rounded operations]] - rationale - docs/DECISIONS.md
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - rationale - docs/DECISIONS.md
- [[Numerics decisions (N1 to N14)]] - concept - docs/DECISIONS.md
- [[One interface for every leaf leaf_eval and leaf_range]] - rationale - docs/ARCHITECTURE.md
- [[Rule 4 everything random is seeded]] - rationale - docs/specs/TEST_PLAN.md
- [[Ties are broken by the lower leaf index, and inside a face set by the lower face index]] - rationale - docs/ARCHITECTURE.md
- [[Transforms are folded into leaves, so evaluation never walks a transform stack]] - concept - docs/ARCHITECTURE.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_121
SORT file.name ASC
```

## Connections to other communities
- 7 edges to [[_COMMUNITY_Community 2]]
- 7 edges to [[_COMMUNITY_Community 25]]
- 6 edges to [[_COMMUNITY_Community 6]]
- 5 edges to [[_COMMUNITY_Community 5]]
- 3 edges to [[_COMMUNITY_Community 0]]
- 2 edges to [[_COMMUNITY_Community 18]]
- 2 edges to [[_COMMUNITY_Community 43]]
- 2 edges to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_Community 64]]

## Top bridge nodes
- [[Numerics decisions (N1 to N14)]] - degree 15, connects to 5 communities
- [[Interval arithmetic for bounds and culling, not sampled culling]] - degree 10, connects to 4 communities
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - degree 7, connects to 3 communities
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - degree 7, connects to 2 communities
- [[Deterministic, seeded, no hidden global state]] - degree 6, connects to 2 communities
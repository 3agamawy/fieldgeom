---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Face-Set Leaf and Numerics"
location: "L95"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Face-Set_Leaf_and_Numerics
---

# N3: intervals round outward with nextafter; the rounding mode is never changed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** No hidden global state, safe with threads and optimizers

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N3 | **Intervals round outward with `nextafter`. The rounding mode is never changed** | No hidden global state, safe with threads and optimizers. Costs at most one extra unit in the last place per operation | Cheap, it is inside one class |

Open in VS Code: [docs/DECISIONS.md:95](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:95)
<!-- context:end -->

## Connections
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - `semantically_similar_to` [INFERRED]
- [[Interval arithmetic for bounds and culling, not sampled culling]] - `references` [INFERRED]
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - `references` [EXTRACTED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[P2 criteria 1 to 6 (foundation) intervals enclose, kernels, lower bound, declared classes, Booleans and offsets, witness check]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Face-Set_Leaf_and_Numerics
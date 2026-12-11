---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 168"
location: "L97"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_168
---

# N4: the CPU reference evaluates points as degenerate intervals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The reported error bound is then rigorous

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N3 | **Intervals round outward with `nextafter`. The rounding mode is never changed** | No hidden global state, safe with threads and optimizers. Costs at most one extra unit in the last place per operation | Cheap, it is inside one class |

Open in VS Code: [docs/DECISIONS.md:114](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:114)
<!-- context:end -->

## Connections
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [INFERRED]
- [[Every result carries an error bound]] - `references` [EXTRACTED]
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - `semantically_similar_to` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_168
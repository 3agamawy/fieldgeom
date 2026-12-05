---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Face-Set Leaf and Numerics"
location: "L96"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# N4: the CPU reference evaluates points as degenerate intervals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The reported error bound is then rigorous

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N4 | **The CPU reference evaluates points as degenerate intervals** | The reported error bound is then rigorous. A faster plain-float64 path can be added later and tested against it | Cheap |

Open in VS Code: [docs/DECISIONS.md:96](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:96)
<!-- context:end -->

## Connections
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [INFERRED]
- [[Every result carries an error bound]] - `references` [EXTRACTED]
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - `semantically_similar_to` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics
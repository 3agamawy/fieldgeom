---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L105"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# N13: the in-trim test is three-valued (inside, outside, undecided), computed on intervals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N12 | **A face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume. Results that could depend on it report status unknown** | Real files load and are exact where they can be. Nothing is dropped or guessed | Moderate |

Open in VS Code: [docs/DECISIONS.md:108](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:108)
<!-- context:end -->

## Connections
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `semantically_similar_to` [INFERRED]
- [[Interval arithmetic for bounds and culling, not sampled culling]] - `references` [EXTRACTED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Product_Readiness_and_Identity
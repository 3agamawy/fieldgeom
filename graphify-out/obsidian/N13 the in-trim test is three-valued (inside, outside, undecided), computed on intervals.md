---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 24"
location: "L106"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_24
---

# N13: the in-trim test is three-valued (inside, outside, undecided), computed on intervals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N1 | **Distance class is tracked per side (outside, inside), with a Lipschitz bound** | One class per node hides the most useful fact about stock: its material side is exact. It is also needed to reject offsets that would give the wrong shape | Expensive after M1 |

Open in VS Code: [docs/DECISIONS.md:106](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:106)
<!-- context:end -->

## Connections
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `semantically_similar_to` [INFERRED]
- [[Interval arithmetic for bounds and culling, not sampled culling]] - `references` [EXTRACTED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_24
---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Face-Set Leaf and Numerics"
location: "L93"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Face-Set_Leaf_and_Numerics
---

# N1: the distance class is tracked per side (outside, inside), with a Lipschitz bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The material side of stock is exact, which one class per node would hide

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N1 | **Distance class is tracked per side (outside, inside), with a Lipschitz bound** | One class per node hides the most useful fact about stock: its material side is exact. It is also needed to reject offsets that would give the wrong shape | Expensive after M1 |

Open in VS Code: [docs/DECISIONS.md:93](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:93)
<!-- context:end -->

## Connections
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - `references` [INFERRED]
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - `references` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Face-Set_Leaf_and_Numerics
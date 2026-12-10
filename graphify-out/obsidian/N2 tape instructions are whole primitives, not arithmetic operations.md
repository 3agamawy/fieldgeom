---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 173"
location: "L95"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_173
---

# N2: tape instructions are whole primitives, not arithmetic operations

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Identity, closest point, class and tight ranges are properties of primitives

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N1 | **Distance class is tracked per side (outside, inside), with a Lipschitz bound** | One class per node hides the most useful fact about stock: its material side is exact. It is also needed to reject offsets that would give the wrong shape | Expensive after M1 |

Open in VS Code: [docs/DECISIONS.md:107](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:107)
<!-- context:end -->

## Connections
- [[Leaf-level instructions the tape is made of whole leaves, not arithmetic]] - `semantically_similar_to` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_173
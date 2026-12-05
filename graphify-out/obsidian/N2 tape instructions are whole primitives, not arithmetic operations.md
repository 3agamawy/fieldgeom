---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Face-Set Leaf and Numerics"
location: "L94"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# N2: tape instructions are whole primitives, not arithmetic operations

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Identity, closest point, class and tight ranges are properties of primitives

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N2 | **Tape instructions are whole primitives, not arithmetic operations** | Identity, closest point, class and tight ranges are properties of primitives | Expensive after M1 |

Open in VS Code: [docs/DECISIONS.md:94](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:94)
<!-- context:end -->

## Connections
- [[Leaf-level instructions the tape is made of whole leaves, not arithmetic]] - `semantically_similar_to` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics
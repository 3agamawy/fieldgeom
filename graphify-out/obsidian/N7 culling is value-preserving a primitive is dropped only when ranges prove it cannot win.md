---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Cuts, Culling, User Decisions"
location: "L99"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Cuts_Culling_User_Decisions
---

# N7: culling is value-preserving: a primitive is dropped only when ranges prove it cannot win

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Makes identical with and without culling true by construction

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N7 | **Culling is value-preserving: a primitive is dropped only when ranges prove it cannot win** | Makes "identical with and without culling" true by construction | Moderate |

Open in VS Code: [docs/DECISIONS.md:99](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:99)
<!-- context:end -->

## Connections
- [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]] - `semantically_similar_to` [INFERRED]
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - `references` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - `semantically_similar_to` [INFERRED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `semantically_similar_to` [INFERRED]
- [[U4 identical for culling means value, gradient, patch id and status, bit for bit]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Cuts_Culling_User_Decisions
---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 168"
location: "L100"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_168
---

# N7: culling is value-preserving: a primitive is dropped only when ranges prove it cannot win

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Makes identical with and without culling true by construction

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S8 | **An importer cannot skip an entity silently: every instance is used, ignored by a stated rule, or reported, and the three counts must add up** | The brief's "never fail silently", enforced by a test instead of by care | Cheap |

Open in VS Code: [docs/DECISIONS.md:100](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:100)
<!-- context:end -->

## Connections
- [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]] - `semantically_similar_to` [INFERRED]
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - `references` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - `semantically_similar_to` [INFERRED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `semantically_similar_to` [INFERRED]
- [[U4 identical for culling means value, gradient, patch id and status, bit for bit]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_168
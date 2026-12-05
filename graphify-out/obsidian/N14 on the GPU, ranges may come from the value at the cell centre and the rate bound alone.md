---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Reference Rules and Papers"
location: "L106"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# N14: on the GPU, ranges may come from the value at the cell centre and the rate bound alone

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Cheaper than interval kernels with about the same pruning; decided again with measurements in P3

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N14 | **On the GPU, ranges may be formed from the value at the cell centre and the rate bound alone (Barbier 2025). Replacing far parts of a tree by a constant may classify cells but never answers a certified query** | Cheaper than interval kernels on the GPU with about the same pruning. The second half keeps certified results exact | Cheap, decided again with measurements in P3 |

Open in VS Code: [docs/DECISIONS.md:106](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:106)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[Not adopted for values replacing far-away parts of the tree by a constant]] - `semantically_similar_to` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Reference_Rules_and_Papers
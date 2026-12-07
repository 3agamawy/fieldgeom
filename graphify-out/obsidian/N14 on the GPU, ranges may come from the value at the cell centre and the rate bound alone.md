---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 154"
location: "L107"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_154
---

# N14: on the GPU, ranges may come from the value at the cell centre and the rate bound alone

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Cheaper than interval kernels with about the same pruning; decided again with measurements in P3

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N9 | **An imported solid is one leaf whose value is the exact distance to its trimmed faces. It is not tessellated and not converted to a Boolean expression** | It is EXACT on both sides, where a Boolean expression is only a bound away from the surface, and every value keeps its face | Expensive after P2 |

Open in VS Code: [docs/DECISIONS.md:107](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:107)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[Not adopted for values replacing far-away parts of the tree by a constant]] - `semantically_similar_to` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_154
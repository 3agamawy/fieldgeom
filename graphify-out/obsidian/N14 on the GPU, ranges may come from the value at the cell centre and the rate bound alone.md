---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 2"
location: "L107"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_2
---

# N14: on the GPU, ranges may come from the value at the cell centre and the rate bound alone

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Cheaper than interval kernels with about the same pruning; decided again with measurements in P3

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N2 | **Tape instructions are whole primitives, not arithmetic operations** | Identity, closest point, class and tight ranges are properties of primitives | Expensive after M1 |

Open in VS Code: [docs/DECISIONS.md:107](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:107)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[Not adopted for values replacing far-away parts of the tree by a constant]] - `semantically_similar_to` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_2
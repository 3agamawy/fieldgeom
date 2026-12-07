---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 24"
location: "L107"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_24
---

# N14: on the GPU, ranges may come from the value at the cell centre and the rate bound alone

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Cheaper than interval kernels with about the same pruning; decided again with measurements in P3

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N8 | **GPU backend: CUDA 12.x, behind the backend interface** (needs your approval to install, asked when P3 is next) | The only GPU here is an NVIDIA GTX 1080. CUDA offers arithmetic with a chosen rounding direction, which interval bounds on the GPU need. CUDA 13 dropped this card, so 12.x is the ceiling | Moderate, the interface isolates it |

Open in VS Code: [docs/DECISIONS.md:107](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:107)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[Not adopted for values replacing far-away parts of the tree by a constant]] - `semantically_similar_to` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_24
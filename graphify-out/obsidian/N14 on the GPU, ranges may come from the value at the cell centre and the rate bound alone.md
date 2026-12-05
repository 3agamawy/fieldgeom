---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "GPU Plan and Thesis Check"
location: "L106"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/GPU_Plan_and_Thesis_Check
---

# N14: on the GPU, ranges may come from the value at the cell centre and the rate bound alone

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Cheaper than interval kernels with about the same pruning; decided again with measurements in P3

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N13 | **The in-trim test is three-valued (inside, outside, undecided), computed on intervals** | No decision near a face boundary is ever forced, and the cost of an undecided one is a known, tiny addition to the error bound | Cheap |

Open in VS Code: [docs/DECISIONS.md:109](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:109)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[Not adopted for values replacing far-away parts of the tree by a constant]] - `semantically_similar_to` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/GPU_Plan_and_Thesis_Check
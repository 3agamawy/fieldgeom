---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 16"
location: "L805"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_16
---

# Not adopted for values: replacing far-away parts of the tree by a constant

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** That keeps a lower bound, not the same value

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API › 6.2 The witness check
> Let `p` be the query point and let the winning leaf at `p` be `w`, with an EXACT class on the side
> `p` is on. Let `q` be a closest point to `p` on the surface of `w`, which every leaf returns. Walk
> from `w` up to the root. At each min node on the way, every other child must be positive at `q` by
> more than a margin. At each max node, every other child must be negative at `q` by more than the
> margin. The margin is the position error of `q` plus the error bounds of the sibling values.

Open in VS Code: [docs/ARCHITECTURE.md:806](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:806)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - `semantically_similar_to` [INFERRED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_16
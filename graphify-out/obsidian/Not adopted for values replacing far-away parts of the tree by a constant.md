---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 218"
location: "L805"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_218
---

# Not adopted for values: replacing far-away parts of the tree by a constant

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** That keeps a lower bound, not the same value

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API › 6.2 The witness check
> - The siblings are evaluated at `q` with the expression that is valid **at `q`**, not the pruned
>   expression of the region that contains `p`.
> - A tie at `q` fails the check. Coincident and tangent surfaces therefore report bound-only. Parts
>   of an assembly that touch are the common case (section 4.9).
> - For a face-set leaf the position error of `q` includes the leaf's tolerance term.

Open in VS Code: [docs/ARCHITECTURE.md:805](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:805)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - `semantically_similar_to` [INFERRED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_218
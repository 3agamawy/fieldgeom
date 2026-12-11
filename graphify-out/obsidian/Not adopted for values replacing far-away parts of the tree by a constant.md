---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 73"
location: "L805"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_73
---

# Not adopted for values: replacing far-away parts of the tree by a constant

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** That keeps a lower bound, not the same value

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API › 6.2 The witness check
> This is the step that turns a bound into a certified distance. The idea of a per-query certificate
> that may answer "unknown" is from Pei 2026. That paper proves it for hard union and for shapes
> without sharp edges. The version below is my own derivation. It covers any min/max tree and needs
> only exact leaves.

Open in VS Code: [docs/ARCHITECTURE.md:805](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:805)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - `semantically_similar_to` [INFERRED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_73
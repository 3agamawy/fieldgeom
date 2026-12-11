---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 2"
location: "L805"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_2
---

# Not adopted for values: replacing far-away parts of the tree by a constant

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** That keeps a lower bound, not the same value

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API › 6.1 Results
> In every status the point is certainly inside when `value < -error_bound` and certainly outside
> when `value > error_bound`. Values from nodes with a `lipschitz` above 1 are divided by it before
> they are returned, so a bound-only value is always a bound in millimetres.

Open in VS Code: [docs/ARCHITECTURE.md:806](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:806)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - `semantically_similar_to` [INFERRED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_2
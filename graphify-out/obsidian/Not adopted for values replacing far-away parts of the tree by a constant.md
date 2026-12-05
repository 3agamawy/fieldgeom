---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Reference Rules and Papers"
location: "L775"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# Not adopted for values: replacing far-away parts of the tree by a constant

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** That keeps a lower bound, not the same value

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache › 7.2 Pruning rule
> One thing in Barbier 2025 is not adopted for values: replacing far-away parts of the tree by a
> constant. That keeps a lower bound, not the same value. It may be used to classify cells and to
> step rays, never to answer a query that is reported as certified.

Open in VS Code: [docs/ARCHITECTURE.md:775](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:775)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - `semantically_similar_to` [INFERRED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Reference_Rules_and_Papers
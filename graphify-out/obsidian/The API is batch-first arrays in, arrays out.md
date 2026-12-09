---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 144"
location: "L681"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_144
---

# The API is batch-first: arrays in, arrays out

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The only shape that maps to a GPU, to NumPy and to a network request without copies

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API › 6.1 Results
> In every status the point is certainly inside when `value < -error_bound` and certainly outside
> when `value > error_bound`. Values from nodes with a `lipschitz` above 1 are divided by it before
> they are returned, so a bound-only value is always a bound in millimetres.
>
> The API is batch-first (arrays in, arrays out) because that is the only shape that maps to a GPU,
> to NumPy and to a network request without copies or chatter.

Open in VS Code: [docs/ARCHITECTURE.md:777](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:777)
<!-- context:end -->

## Connections
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - `semantically_similar_to` [INFERRED]
- [[For 1M points the copy over PCIe is a large share of GPU time, so keeping data on the GPU matters as much as the chip]] - `conceptually_related_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_144
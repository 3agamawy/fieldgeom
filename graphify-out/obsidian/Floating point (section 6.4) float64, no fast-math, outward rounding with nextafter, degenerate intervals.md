---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 16"
location: "L735"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_16
---

# Floating point (section 6.4): float64, no fast-math, outward rounding with nextafter, degenerate intervals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API › 6.2 The witness check
> Let `p` be the query point and let the winning leaf at `p` be `w`, with an EXACT class on the side
> `p` is on. Let `q` be a closest point to `p` on the surface of `w`, which every leaf returns. Walk
> from `w` up to the root. At each min node on the way, every other child must be positive at `q` by
> more than a margin. At each max node, every other child must be negative at `q` by more than the
> margin. The margin is the position error of `q` plus the error bounds of the sibling values.

Open in VS Code: [docs/ARCHITECTURE.md:735](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:735)

Groups it belongs to:

- How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals: with [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]], [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]], [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]], [[What each status promises certified, bound-only, unknown]]
<!-- context:end -->

## Connections
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Interval arithmetic for bounds and culling, not sampled culling]] - `references` [INFERRED]
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - `semantically_similar_to` [INFERRED]
- [[N4 the CPU reference evaluates points as degenerate intervals]] - `semantically_similar_to` [INFERRED]
- [[N5 kernels use only correctly rounded operations]] - `references` [INFERRED]
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - `references` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_16
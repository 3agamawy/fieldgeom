---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Explainer Pages"
location: "L735"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Explainer_Pages
---

# Floating point (section 6.4): float64, no fast-math, outward rounding with nextafter, degenerate intervals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API › 6.2 The witness check
> If the check passes, then near `q` the composite field equals the field of `w`, so `q` is on the
> composite surface. The true distance is then at most `|p - q|`, which is `|value|`. Because the
> value is also a lower bound, the two are equal: the value is the exact distance, `q` is the closest
> surface point, and the status is certified. If the check fails, nothing is claimed and the status
> stays bound-only.

Open in VS Code: [docs/ARCHITECTURE.md:736](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:736)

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

#graphify/concept #graphify/INFERRED #community/Explainer_Pages
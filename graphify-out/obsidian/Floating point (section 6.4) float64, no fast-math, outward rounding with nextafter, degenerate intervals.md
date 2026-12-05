---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L705"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Face-Set_Leaf_and_Numerics
---

# Floating point (section 6.4): float64, no fast-math, outward rounding with nextafter, degenerate intervals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API
> **6.4 Floating point**
>
> - The reference backend computes in IEEE float64, compiled without fast-math and without fused
>   multiply-add contraction. A unit test detects either.
> - `Interval` rounds outward by stepping each computed bound to the next representable number
>   (`std::nextafter`). Basic operations and square root are correctly rounded by IEEE 754, so one
>   step encloses the exact result. No rounding mode is changed, so there is no hidden global state
>   and the code is safe under threads and optimization.
> - **The reference backend evaluates point values as degenerate intervals.** The half-width of the
>   result is the rounding error, reported in `error_bound`. It costs a small constant factor, which
>   is acceptable for a reference whose job is to be right.
> - Kernels are written once as templates over the scalar type and instantiated for `double` (the
>   later fast path) and `Interval` (reference values and ranges).
> - Kernels use only correctly rounded operations. Angles on a surface are compared through sines and
>   cosines obtained from coordinates, not through inverse trigonometric functions.
>

Open in VS Code: [docs/ARCHITECTURE.md:705](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:705)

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

#graphify/concept #graphify/INFERRED #community/Face-Set_Leaf_and_Numerics
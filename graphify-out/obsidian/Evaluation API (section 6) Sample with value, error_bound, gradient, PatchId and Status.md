---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L629"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.10 Freeform faces (P5)
> - The control points give a box and a plane that bound the distance to a piece from below. A place
>   found on the surface by a few Newton steps bounds it from above.
> - Around its nearest place the squared distance minus a constant is itself a polynomial. When the
>   second differences of its control values prove it convex, the piece has one low point. If that
>   point lies in the face, the piece is done. If it lies outside, the piece's nearest place is on the
>   face's boundary, which the edges answer.
> - Where neither holds, cutting goes on until the two bounds are within 5e-5 mm. The search stops
>   after 4,000 cuts and then says how far it got: the answer's error bound is what is left.

Open in VS Code: [docs/ARCHITECTURE.md:629](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:629)
<!-- context:end -->

## Connections
- [[Evaluation API value, gradient, error_bound, patch_id and status (certified, bound-only, unknown)]] - `references` [INFERRED]
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - `references` [EXTRACTED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[Module eval (fgeval) evaluator interface, CPU reference backend, certificates]] - `references` [INFERRED]
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - `references` [EXTRACTED]
- [[The API is batch-first arrays in, arrays out]] - `references` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]
- [[What each status promises certified, bound-only, unknown]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168
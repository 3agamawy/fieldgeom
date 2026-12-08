---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 293"
location: "L629"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_293
---

# Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.10 Freeform faces (P5)
> - A ray from the point counts each passage out of the material as 1 and into it as -1. The sum says
>   how many times the surface goes around the point. At least once is inside, 0 is outside. Less than
>   0 is a pocket that is wrapped the wrong way round, and it gets no side.
> - The nearest piece of the surface may lie inside the material. It is the boundary where the point
>   is outside and in front of it, or inside once and behind it. Where that cannot be read off the
>   surface, a place just beyond it is asked: when it is on the other side, the boundary is there.
> - Elsewhere the answer holds on one side only: inside an overlap a point is at least as deep as it
>   says, and the status is bound-only.
> - Such a solid gets no bricks. The processor answers for it.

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

#graphify/concept #graphify/EXTRACTED #community/Community_293
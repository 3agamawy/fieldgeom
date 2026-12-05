---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Reference Rules and Papers"
location: "L688"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# Ranges (section 6.3): the leaf's own range intersected with the centre value plus or minus the rate bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API
> **6.3 Ranges**
>
> `range(box)` returns an interval that is guaranteed to contain the field over the box. For each
> leaf it is the intersection of two valid enclosures:
>
> - the leaf's own range: the natural interval evaluation of a primitive's formula, which is tight
>   for the primitives whose formula uses each coordinate once (sphere, box, cylinder, capsule,
>   torus), or the bounding-volume range of a face set (section 4.7);
> - value at the box centre, plus and minus the leaf's `lipschitz` times the half-diagonal, which is
>   tight for small boxes and unaffected by rotation (Galin 2020, Barbier 2025).
>
> Min and max of intervals are exact, so operators add no looseness.
>
> Barbier 2025 reports that the second enclosure alone prunes about as well as interval or affine
> arithmetic for trees of distance primitives. The CPU reference keeps both. The GPU backend may use
> only the second, with a rounding margin, wherever a rate bound exists (section 7.5).
>

Open in VS Code: [docs/ARCHITECTURE.md:688](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:688)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `references` [EXTRACTED]
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - `references` [EXTRACTED]
- [[Galin et al. 2020 Segment Tracing Using Local Lipschitz Bounds]] - `cites` [EXTRACTED]
- [[Mass properties as enclosures computed from ranges]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Reference_Rules_and_Papers
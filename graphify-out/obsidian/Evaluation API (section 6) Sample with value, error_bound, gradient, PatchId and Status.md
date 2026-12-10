---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 33"
location: "L629"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_33
---

# Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.10 Freeform faces (P5)
> **A surface that passes through itself**, as that of a coil spring whose turns overlap, makes the rule
> of section 4.4 call wrong sides certain. Every solid is therefore searched when it is prepared
> (since P6; `EngineConfig::overlap_check = Freeform` keeps the way before, solids with freeform faces
> only). The search starts from up to 96 places on freeform faces, up to 96 middles of the corners of
> flat and round faces, and 48 places in the box: a walk moves away from the surface without ever
> crossing it, so in a sound solid it stays on one side. Beside a place of the surface it also asks
> two points, one on either side: with nothing nearer, both on the same side means flat pieces lying
> on top of each other, unless four places beside it along the surface say otherwise (a line contact
> at an edge is not a crossing). When it meets both sides, the solid gets the warning
> `face_set.crossing` and is read as one body:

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

#graphify/concept #graphify/EXTRACTED #community/Community_33
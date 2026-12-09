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
> **A surface that passes through itself**, as that of a coil spring whose turns overlap, makes the rule
> of section 4.4 call wrong sides certain. Solids with freeform faces are therefore searched when they
> are prepared, from up to 144 places: a walk moves away from the surface without ever crossing it, so
> in a sound solid it stays on one side. When it meets both, the solid gets the warning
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

#graphify/concept #graphify/EXTRACTED #community/Community_168
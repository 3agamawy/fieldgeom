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

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application › 13.2 Rendering, picking and what the browser computes
> - **Cross-sections.** The engine evaluates the field on a grid in the section plane and sends
>   value, error bound and patch id per sample. The browser maps them to colours.

Open in VS Code: [docs/ARCHITECTURE.md:1377](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1377)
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
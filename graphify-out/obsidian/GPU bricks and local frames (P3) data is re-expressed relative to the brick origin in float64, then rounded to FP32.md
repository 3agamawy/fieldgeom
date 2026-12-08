---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 242"
location: "L828"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_242
---

# GPU bricks and local frames (P3): data is re-expressed relative to the brick origin in float64, then rounded to FP32

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API › 6.3 Ranges
> Barbier 2025 reports that the second enclosure alone prunes about as well as interval or affine
> arithmetic for trees of distance primitives. The CPU reference keeps both. The GPU backend may use
> only the second, with a rounding margin, wherever a rate bound exists (section 7.5).

Open in VS Code: [docs/ARCHITECTURE.md:828](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:828)
<!-- context:end -->

## Connections
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - `references` [INFERRED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - `references` [EXTRACTED]
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - `references` [EXTRACTED]
- [[Warps of 32 points move in lockstep, so lanes wait for the slowest ray]] - `conceptually_related_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_242
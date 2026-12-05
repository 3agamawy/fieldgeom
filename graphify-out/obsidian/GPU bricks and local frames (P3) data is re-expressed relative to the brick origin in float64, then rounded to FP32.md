---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "GPU Plan and Thesis Check"
location: "L798"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/GPU_Plan_and_Thesis_Check
---

# GPU bricks and local frames (P3): data is re-expressed relative to the brick origin in float64, then rounded to FP32

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache
> **7.5 GPU bricks and local frames (P3)**
>
> Each leaf cell (brick) has an origin kept in float64 on the CPU. Before upload, everything the
> brick needs is re-expressed relative to that origin in float64 and then rounded to FP32: primitive
> parameters, and for a face set the surface frames, edge curves and vertex data of the faces on the
> brick's list. Where a formula would subtract two large nearly equal numbers (for example a point's
> distance from the axis of a large cylinder minus its radius), the item is uploaded in a rearranged
> form whose large constant part was cancelled in float64. Each brick carries an error budget,
> computed in float64 when the brick is built, which the GPU adds to every `error_bound` it returns.
>
> The P3 pass criterion is that every GPU result lies within the stated bound of the CPU reference
> result for the same point. What bound FP32 can hold on real parts is a P3 measurement, not a claim.
>

Open in VS Code: [docs/ARCHITECTURE.md:798](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:798)
<!-- context:end -->

## Connections
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - `references` [INFERRED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - `references` [EXTRACTED]
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - `references` [EXTRACTED]
- [[Warps of 32 points move in lockstep, so lanes wait for the slowest ray]] - `conceptually_related_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/GPU_Plan_and_Thesis_Check
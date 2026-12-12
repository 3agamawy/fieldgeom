---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 119"
location: "L982"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_119
---

# As built in step 2: probe, closest_point, slice_points and slice, all taking the compiled program

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache › 7.5 GPU bricks and local frames (P3)
> Each leaf cell (brick) has an origin kept in float64 on the CPU. Before upload, everything the
> brick needs is re-expressed relative to that origin in float64 and then rounded to FP32: primitive
> parameters, and for a face set the surface frames, edge curves and vertex data of the faces on the
> brick's list. Where a formula would subtract two large nearly equal numbers (for example a point's
> distance from the axis of a large cylinder minus its radius), the item is uploaded in a rearranged
> form whose large constant part was cancelled in float64. Each brick carries an error budget,
> computed in float64 when the brick is built, which the GPU adds to every `error_bound` it returns.

Open in VS Code: [docs/ARCHITECTURE.md:982](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:982)
<!-- context:end -->

## Connections
- [[F10 queries take the compiled program, not a scene object]] - `references` [INFERRED]
- [[probe()]] - `implements` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_119
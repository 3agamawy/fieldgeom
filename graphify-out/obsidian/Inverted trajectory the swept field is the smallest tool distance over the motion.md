---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 10"
location: "L842"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_10
---

# Inverted trajectory: the swept field is the smallest tool distance over the motion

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

Open in VS Code: [docs/ARCHITECTURE.md:842](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:842)
<!-- context:end -->

## Connections
- [[Sullivan et al. 2012 High Accuracy NC Milling Simulation Using Composite ADFs]] - `cites` [EXTRACTED]
- [[Sweeps (section 8, Phase 2) ToolProfile, Motion and SweepMethod behind an interface]] - `references` [EXTRACTED]
- [[Wang et al. 2025 Swept Volume Computation with Enhanced Geometric Detail Preservation]] - `cites` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_10
---
source_file: "docs/PROJECT_BRIEF.md"
type: "rationale"
community: "Face-Set Leaf and Numerics"
location: "L22"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# Interval arithmetic for bounds and culling, not sampled culling

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> - Every result carries an error bound. Use interval arithmetic for bounds and culling, not sampled culling.

Open in VS Code: [docs/PROJECT_BRIEF.md:22](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:22)
<!-- context:end -->

## Connections
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - `references` [EXTRACTED]
- [[Every result carries an error bound]] - `references` [EXTRACTED]
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - `references` [INFERRED]
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - `references` [EXTRACTED]
- [[Keeter 2020 Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces]] - `conceptually_related_to` [EXTRACTED]
- [[N13 the in-trim test is three-valued (inside, outside, undecided), computed on intervals]] - `references` [EXTRACTED]
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - `references` [INFERRED]
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]
- [[Snyder 1992 Interval Analysis for Computer Graphics]] - `conceptually_related_to` [EXTRACTED]
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics
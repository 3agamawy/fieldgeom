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

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache › 7.1 Interface
> Queries see only this interface. The first implementation is an octree on the CPU. A hash grid of
> bricks and a NanoVDB index grid are the candidates for the GPU. NanoVDB can now change its tree on
> the GPU (Sifakis 2026), which a growing stock needs, and we would use it as an index and not as the
> field itself. Its licence was checked as the brief asks: the OpenVDB repository, which contains
> NanoVDB, carries the Apache License 2.0 (read from the repository on 2026-12-03). Nothing is built
> on it before you say so, and gate G1 compares it with the hash grid.

Open in VS Code: [docs/ARCHITECTURE.md:828](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:828)
<!-- context:end -->

## Connections
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - `references` [INFERRED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - `references` [EXTRACTED]
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - `references` [EXTRACTED]
- [[Warps of 32 points move in lockstep, so lanes wait for the slowest ray]] - `conceptually_related_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_242
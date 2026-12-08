---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 2"
location: "L751"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_2
---

# Spatial cache (section 7): the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache › 7.1 Interface
> Queries see only this interface. The first implementation is an octree on the CPU. A hash grid of
> bricks and a NanoVDB index grid are the candidates for the GPU. NanoVDB can now change its tree on
> the GPU (Sifakis 2026), which a growing stock needs, and we would use it as an index and not as the
> field itself. Its licence was checked as the brief asks: the OpenVDB repository, which contains
> NanoVDB, carries the Apache License 2.0 (read from the repository on 2026-12-03). Nothing is built
> on it before you say so, and gate G1 compares it with the hash grid.

Open in VS Code: [docs/ARCHITECTURE.md:824](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:824)
<!-- context:end -->

## Connections
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - `references` [EXTRACTED]
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [INFERRED]
- [[Module cache (fgcache) spatial index interface and implementations]] - `references` [INFERRED]
- [[OpenVDB with NanoVDB (Apache-2.0, a candidate compared with a hash grid at gate G1)]] - `references` [INFERRED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `references` [EXTRACTED]
- [[Sifakis et al. 2026 Dynamic GPU Sparse Grids in NanoVDB]] - `cites` [EXTRACTED]
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - `references` [INFERRED]
- [[Stock update and provenance (Phase 2) first_cut_move is recorded at insertion time]] - `references` [EXTRACTED]
- [[Subdivision a cell is split when its pruned program has too many leaves; the hierarchy is wide and shallow]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_2
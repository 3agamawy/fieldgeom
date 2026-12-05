---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "GPU Plan and Thesis Check"
location: "L525"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/GPU_Plan_and_Thesis_Check
---

# Sifakis et al. 2026: Dynamic GPU Sparse Grids in NanoVDB

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Sparse grids for the cache
> **Sifakis, Williams, Horvath, Sawhney, Harris, Swartz, Museth. Dynamic GPU Sparse Grids and Voxel-sequential Processing in NanoVDB**
>
> - **Venue / year:** ACM Transactions on Graphics 45(6), December 2026. arXiv 2611.08665.
> - **Link:** https://arxiv.org/abs/2611.08665
> - **File:** `Sifakis-2026-DynamicGPUSparseGridsNanoVDB.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 1: P3 (candidate for the brick cache). Phase 2: C2 and gate G1.
> - **Summary:** Adds operations that change the tree's shape on the GPU (grow, merge, prune,
>   change resolution), keeps the tree's shape separate from the data stored per voxel, and adds a
>   way to stream over active voxels for stencil computations. Rebuilds of very large grids are
>   reported in milliseconds, on hardware far above ours.
> - **What it means for our design:**
>   - It removes the "static only" objection to NanoVDB for a cache that changes as stock is cut.
>   - The split between tree shape and side arrays fits what we store: the tree says which bricks
>     exist, and side arrays hold each brick's pruned expression, local frame and bounds. We would
>     use it as a sparse index, not as the representation of the field.
>   - For M3 the comparison is this index against a plain hash grid, on build time, lookup time and
>     memory, on the GTX 1080. Their numbers cannot be transferred to that card.
> - **Brief section 4:** No claim concerns it. It bears on the M3 instruction to evaluate NanoVDB
>   against a custom hash grid.
>

Open in VS Code: [docs/refs/READING_LIST.md:525](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:525)
<!-- context:end -->

## Connections
- [[Museth 2021 NanoVDB]] - `semantically_similar_to` [INFERRED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[OpenVDB with NanoVDB (Apache-2.0, a candidate compared with a hash grid at gate G1)]] - `conceptually_related_to` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]
- [[Reference documents and reading rules (brief section 11)]] - `cites` [EXTRACTED]
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - `cites` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/GPU_Plan_and_Thesis_Check
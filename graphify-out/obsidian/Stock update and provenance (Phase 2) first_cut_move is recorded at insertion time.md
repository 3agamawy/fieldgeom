---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Reading List Papers"
location: "L787"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Stock update and provenance (Phase 2): first_cut_move is recorded at insertion time

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache
> **7.4 Stock update and provenance (Phase 2)**
>
> Adding move `i` inserts one sweep leaf. Only cells that meet the leaf's bounds are touched: the
> leaf's range over the cell decides whether it joins the cell's list, and the list is pruned again
> because a new cut can make older ones irrelevant.
>
> `first_cut_move` is recorded at insertion time and cannot be derived later, because pruning drops
> early moves that a later, deeper move has overtaken. Its meaning is conservative: the smallest move
> index whose swept volume may reach material in the cell. The exact first-cut index at a point is a
> query over the unpruned leaves near that point.
>

Open in VS Code: [docs/ARCHITECTURE.md:787](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:787)

Groups it belongs to:

- The same value-preserving pruning rule at three levels: leaves, faces of a face set, moves of a stock: with [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]], [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]]
<!-- context:end -->

## Connections
- [[Hook C1 and C2 a sweep is a leaf with the move index as its instance; cells record the first move that cut them]] - `semantically_similar_to` [INFERRED]
- [[Qu et al. 2025 INF-3DP, Implicit Neural Fields for Collision-Free Multi-Axis 3D Printing]] - `conceptually_related_to` [EXTRACTED]
- [[Sellán, Aigerman, Jacobson 2021 Swept Volumes via Spacetime Numerical Continuation]] - `conceptually_related_to` [EXTRACTED]
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - `references` [EXTRACTED]
- [[Tool sweeps behind an interface stock = base shape minus the union of swept tools]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Reading_List_Papers
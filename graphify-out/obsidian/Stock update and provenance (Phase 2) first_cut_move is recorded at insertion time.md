---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 16"
location: "L788"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_16
---

# Stock update and provenance (Phase 2): first_cut_move is recorded at insertion time

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache › 7.1 Interface
> ```cpp
> namespace fg::cache {
>
> enum class CellClass : std::uint8_t { Inside, Outside, Boundary };
>
> struct CellView {
>   Box3 box;
>   CellClass cls;
>   eval::Range range;              // of the full field over the cell
>   compile::ProgramRef pruned;     // the leaves, and inside face sets the faces, that matter here
>   std::uint32_t first_cut_move;   // Phase 2: smallest move index that may have removed material here
> };
>
> class SpatialIndex {
>  public:
>   virtual void build(const compile::Program&, const Box3& domain, const BuildPolicy&,
>                      JobContext&) = 0;                                   // reports progress, can be cancelled
>   virtual void insert(std::span<const std::uint32_t> new_leaves) = 0;    // incremental stock update
>   virtual CellView locate(const Vec3& p) const = 0;
>   virtual void visit(const Box3& region, CellVisitor&) const = 0;
>   virtual CacheStats stats() const = 0;                                  // cells, bytes, depth
>   virtual ~SpatialIndex() = default;
> };
>
> }  // namespace fg::cache
> ```

Open in VS Code: [docs/ARCHITECTURE.md:789](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:789)

Groups it belongs to:

- The same value-preserving pruning rule at three levels: leaves, faces of a face set, moves of a stock: with [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]], [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]]
<!-- context:end -->

## Connections
- [[Hook C1 and C2 a sweep is a leaf with the move index as its instance; cells record the first move that cut them]] - `semantically_similar_to` [INFERRED]
- [[Qu et al. 2025 INF-3DP, Implicit Neural Fields for Collision-Free Multi-Axis 3D Printing]] - `conceptually_related_to` [EXTRACTED]
- [[Sellán, Aigerman, Jacobson 2021 Swept Volumes via Spacetime Numerical Continuation]] - `conceptually_related_to` [EXTRACTED]
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - `references` [EXTRACTED]
- [[Tool sweeps behind an interface stock = base shape minus the union of swept tools]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_16
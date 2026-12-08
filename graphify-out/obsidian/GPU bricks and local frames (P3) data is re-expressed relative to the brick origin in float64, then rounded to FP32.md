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

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **7. Spatial cache**
>
> **7.1 Interface**
>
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
>
> Queries see only this interface. The first implementation is an octree on the CPU. A hash grid of
> bricks and a NanoVDB index grid are the candidates for the GPU. NanoVDB can now change its tree on
> the GPU (Sifakis 2026), which a growing stock needs, and we would use it as an index and not as the
> field itself. Its licence was checked as the brief asks: the OpenVDB repository, which contains
> NanoVDB, carries the Apache License 2.0 (read from the repository on 2026-12-03). Nothing is built
> on it before you say so, and gate G1 compares it with the hash grid.
>
> **7.2 Pruning rule**
>
> For a min node over a region, child `j` is dropped when its lower bound over the region is strictly
> greater than the smallest upper bound among the children. For a max node, the mirror rule. A
> dropped child can never win anywhere in the region, not even on a tie, so evaluating the pruned
> program gives the same value, the same winner and the same patch id as evaluating the full one.
> This is the rule in Keeter 2020 applied to leaves. Barbier 2025 arrives at the same rule from
> values at the cell centre and confirms that the pruned tree is value-preserving.
>
> The same rule serves three places: the leaves of a min or max node, the faces inside a face set
> (section 4.7), and in Phase 2 the moves of a stock.
>
> That is the entire correctness argument for culling: **results with culling are identical to
> results without because nothing that could affect a result is ever removed.** The tests still check
> it bit for bit, in P3 for face sets and in C2 for sweeps.
>
> One thing in Barbier 2025 is not adopted for values: replacing far-away parts of the tree by a
> constant. That keeps a lower bound, not the same value. It may be used to classify cells and to
> step rays, never to answer a query that is reported as certified.
>
> **7.3 Subdivision**
>
>
> *… 33 more lines in the source.*

Open in VS Code: [docs/ARCHITECTURE.md:829](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:829)
<!-- context:end -->

## Connections
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - `references` [INFERRED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - `references` [EXTRACTED]
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - `references` [EXTRACTED]
- [[Warps of 32 points move in lockstep, so lanes wait for the slowest ray]] - `conceptually_related_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_242
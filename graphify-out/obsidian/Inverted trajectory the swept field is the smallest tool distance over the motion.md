---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 2"
location: "L872"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_2
---

# Inverted trajectory: the swept field is the smallest tool distance over the motion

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

Open in VS Code: [docs/ARCHITECTURE.md:873](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:873)
<!-- context:end -->

## Connections
- [[Sullivan et al. 2012 High Accuracy NC Milling Simulation Using Composite ADFs]] - `cites` [EXTRACTED]
- [[Sweeps (section 8, Phase 2) ToolProfile, Motion and SweepMethod behind an interface]] - `references` [EXTRACTED]
- [[Wang et al. 2025 Swept Volume Computation with Enhanced Geometric Detail Preservation]] - `cites` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_2
---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L905"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Face table of an imported solid: STEP entity id, name, surface kind and geometric signature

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

Open in VS Code: [docs/ARCHITECTURE.md:905](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:905)
<!-- context:end -->

## Connections
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - `semantically_similar_to` [INFERRED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168
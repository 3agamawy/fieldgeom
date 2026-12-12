---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 73"
location: "L910"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_73
---

# Not given yet: a stable face name across re-imports, and names for the pieces of a split face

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

Open in VS Code: [docs/ARCHITECTURE.md:910](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:910)
<!-- context:end -->

## Connections
- [[C5 matching faces between two exports of the same part]] - `conceptually_related_to` [INFERRED]
- [[Farjana, Han 2018 Persistent Identification of Topological Entities in CAD (not retrieved)]] - `cites` [EXTRACTED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[U12 naming of faces that an edit splits or merges is done in M7]] - `semantically_similar_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_73
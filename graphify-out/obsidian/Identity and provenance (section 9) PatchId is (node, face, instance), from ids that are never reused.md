---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 168"
location: "L888"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_168
---

# Identity and provenance (section 9): PatchId is (node, face, instance), from ids that are never reused

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache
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

Open in VS Code: [docs/ARCHITECTURE.md:889](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:889)
<!-- context:end -->

## Connections
- [[Drawing generation views from patch-id changes, sections as 2D fields, dimensions attached by PatchId]] - `references` [EXTRACTED]
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Every answer names the STEP face that produced it]] - `references` [INFERRED]
- [[Face table of an imported solid STEP entity id, name, surface kind and geometric signature]] - `references` [EXTRACTED]
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - `references` [EXTRACTED]
- [[Not given yet a stable face name across re-imports, and names for the pieces of a split face]] - `references` [EXTRACTED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [INFERRED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[What a result from a face set promises certified, with rounding, in-trim and tolerance terms]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_168
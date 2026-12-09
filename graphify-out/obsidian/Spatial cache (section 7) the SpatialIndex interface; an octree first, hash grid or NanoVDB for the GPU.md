---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 293"
location: "L751"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_293
---

# Spatial cache (section 7): the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API › 6.1 Results
> ```cpp
> namespace fg::eval {
>
> enum class Status : std::uint8_t { Certified, BoundOnly, Unknown };
>
> struct PatchId { std::uint64_t node; std::uint32_t face; std::uint32_t instance; };
>
> struct Sample {
>   double value;         // field value in mm, negative inside
>   double error_bound;   // >= 0, mm; meaning depends on status, below
>   Vec3 gradient;        // gradient of the winning leaf, in world axes
>   PatchId patch;        // the winning leaf and which of its faces
>   Status status;
> };
>
> struct Range { double lo, hi; };    // guaranteed: lo <= f(x) <= hi for every x in the box
>
> enum class Certify : std::uint8_t { None, Witness, Exact };
> struct EvalOptions {
>   bool gradient = true;
>   Certify certify = Certify::Witness;
>   double exact_tolerance_mm = 0.0;      // for Certify::Exact
>   std::uint32_t exact_budget = 0;       // maximum branch-and-bound steps for Certify::Exact
>   double within_mm = 0.0;               // above 0: a certified value may be off by this, on top of the
>                                         // file's gaps, and a GPU may answer. 0: the reference, bit for bit
> };
>
> class Evaluator {
>  public:
>   virtual void eval(std::span<const Vec3> points, const EvalOptions&,
>                     std::span<Sample> out) const = 0;
>   virtual void range(std::span<const Box3> boxes, std::span<Range> out) const = 0;
>   virtual std::size_t batch() const;    // how many points to ask for at once
>   virtual ~Evaluator() = default;
> };
>
> }  // namespace fg::eval
> ```

Open in VS Code: [docs/ARCHITECTURE.md:751](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:751)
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

#graphify/concept #graphify/EXTRACTED #community/Community_293
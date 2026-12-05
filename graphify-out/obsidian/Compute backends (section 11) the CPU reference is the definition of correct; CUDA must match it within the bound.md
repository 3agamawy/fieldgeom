---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Face-Set Leaf and Numerics"
location: "L941"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# Compute backends (section 11): the CPU reference is the definition of correct; CUDA must match it within the bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **11. Compute backends**
>
> ```cpp
> namespace fg {
> class Backend {                       // CPU reference now, CUDA in P3
>  public:
>   virtual std::unique_ptr<eval::Evaluator> make_evaluator(const compile::Program&) = 0;
>   virtual std::unique_ptr<cache::SpatialIndex> make_index(IndexKind) = 0;
>   virtual BackendInfo info() const = 0;      // name, precision, device
>   virtual ~Backend() = default;
> };
> }
> ```
>
> - The CPU reference backend is the definition of correct. It is float64, interval-based and
>   deterministic at any thread count (reductions use index-ordered tie-breaks and a fixed summation
>   order).
> - The CUDA backend must return results within the stated bound of the reference's. The same test
>   suites run against both backends through this interface.
> - No file outside `fg::gpu` includes a CUDA header. The build works with no toolkit installed.
> - Because everything above this interface is backend-neutral, a different GPU technology is one
>   more backend and not a redesign. That matters for the open question of where the GPU runs
>   (section 13.5).
>

Open in VS Code: [docs/ARCHITECTURE.md:941](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:941)
<!-- context:end -->

## Connections
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [INFERRED]
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[Module gpu (fggpu, P3) CUDA backend]] - `references` [EXTRACTED]
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - `semantically_similar_to` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics
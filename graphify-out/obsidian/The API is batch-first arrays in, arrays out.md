---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Explainer Pages"
location: "L651"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Explainer_Pages
---

# The API is batch-first: arrays in, arrays out

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The only shape that maps to a GPU, to NumPy and to a network request without copies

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
> };
>
> class Evaluator {
>  public:
>   virtual void eval(std::span<const Vec3> points, const EvalOptions&,
>                     std::span<Sample> out) const = 0;
>   virtual void range(std::span<const Box3> boxes, std::span<Range> out) const = 0;
>   virtual ~Evaluator() = default;
> };
>
> }  // namespace fg::eval
> ```

Open in VS Code: [docs/ARCHITECTURE.md:651](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:651)
<!-- context:end -->

## Connections
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - `semantically_similar_to` [INFERRED]
- [[For 1M points the copy over PCIe is a large share of GPU time, so keeping data on the GPU matters as much as the chip]] - `conceptually_related_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Explainer_Pages
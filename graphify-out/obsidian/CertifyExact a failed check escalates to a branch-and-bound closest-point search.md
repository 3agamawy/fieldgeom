---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 293"
location: "L711"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_293
---

# Certify::Exact: a failed check escalates to a branch-and-bound closest-point search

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

Open in VS Code: [docs/ARCHITECTURE.md:711](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:711)
<!-- context:end -->

## Connections
- [[Snyder 1992 Interval Analysis for Computer Graphics]] - `cites` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_293
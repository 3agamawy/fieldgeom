---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 133"
location: "L669"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_133
---

# What each status promises: certified, bound-only, unknown

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **6. Evaluation API**
>
> **6.1 Results**
>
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
>
> What a result promises, with `d` the true signed distance:
>
> | Status | Promise |
> |---|---|
> | certified | `abs(value - d) <= error_bound` |
> | bound-only | `d` has the sign of `value`, and `abs(d) >= abs(value) - error_bound`. Nothing is promised about how much larger `abs(d)` is |
> | unknown | no distance is promised. The sign of `value` is meaningful only when `abs(value) > error_bound`. An infinite `error_bound` means that not even the sign is known, which is what a point near a bound-only face returns (section 4.6) |
>
> In every status the point is certainly inside when `value < -error_bound` and certainly outside
> when `value > error_bound`. Values from nodes with a `lipschitz` above 1 are divided by it before
> they are returned, so a bound-only value is always a bound in millimetres.
>
> The API is batch-first (arrays in, arrays out) because that is the only shape that maps to a GPU,
> to NumPy and to a network request without copies or chatter.
>
> **6.2 The witness check**
>
>
> *… 65 more lines in the source.*

Open in VS Code: [docs/ARCHITECTURE.md:669](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:669)

Groups it belongs to:

- How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals: with [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]], [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]], [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]], [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]]
<!-- context:end -->

## Connections
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [EXTRACTED]
- [[Pei 2026 Witnessed Boolean Contracts (preprint)]] - `conceptually_related_to` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_133
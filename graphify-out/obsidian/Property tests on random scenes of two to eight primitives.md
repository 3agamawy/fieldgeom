---
source_file: "docs/specs/C1.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L81"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Property tests on random scenes of two to eight primitives

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsC1|docs/specs/C1.md]] › C1 specification (formerly M1): closed-form cusp test and property tests
> **Property tests**
>
> Random scenes are trees of two to eight primitives with random rigid transforms, combined by union,
> intersection, difference, complement and valid offsets. Every scene and point set comes from a
> seed that the test prints on failure.
>
> **Brute-force reference.** For each scene the surface of every primitive is sampled on a grid of
> spacing `h`. A sample is kept only if the composite field changes sign across it (evaluated a small
> step `delta` either side along the primitive's normal), which proves a true boundary point lies
> within `delta`. For a query point `p`, `d_up(p)` is the smallest distance to a kept sample plus
> `delta`. This is a rigorous upper bound on the true distance, and it is within `h + delta` of it.
>
> | Property | Test | Failure means |
> |---|---|---|
> | Lower bound never violated | for every query point, `abs(value) <= d_up + rounding` | the field overestimates a distance: a bug |
> | EXACT is really exact | on sides declared EXACT, also `d_up - abs(value) <= h + delta` | a class is over-claimed |
> | The classifier does not over-claim | a wedge (two half-spaces) queried in the region beyond its edge must be declared LOWER BOUND, and the value there must be strictly below the true distance | the class rules are wrong |
> | Booleans are set operations | the sign of a union, intersection, difference and complement equals the same operation on the signs of the children, at every query point | a Boolean is wrong |
> | De Morgan identities | complement of a union equals the intersection of complements, bit for bit | sign handling is wrong |
> | Offsets are validated | growing a shape whose outside is not EXACT is rejected by `validate` | wrong shapes can be built silently |
> | Sweep of a ball is a capsule | `LinearMoveSweep` of a sphere agrees with the capsule primitive within the reported bound | the sweep is wrong |
> | Sweep against dense time sampling | for the ball-end tool, the swept value agrees with the minimum over finely sampled poses within the sampling step | the minimization is wrong |
> | Ranges enclose | for random boxes, values at random points and at the corners lie inside `range` | culling in M2 would be unsound |
> | Interval operations enclose | sum, difference, product, quotient and square root enclose the exact result, checked with error-free transformations, not by sampling | every bound is unsound |
> | Primitive kernels | value at hand-computed points, gradient against central differences, closest point on the surface at the stated distance | a primitive is wrong |
> | Floating-point environment | a multiply-add is not fused and rounding is to nearest | compiler flags are wrong |
> | Determinism | the same seed gives bit-identical output across runs and thread counts | hidden state |
>
> Details, sizes and tiers are in `TEST_PLAN.md`.
>

Open in VS Code: [docs/specs/C1.md:81](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C1.md:81)
<!-- context:end -->

## Connections
- [[Brute-force reference surface samples are kept only where the composite field changes sign]] - `references` [EXTRACTED]
- [[specsC1]] - `references` [EXTRACTED]
- [[specsTEST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping
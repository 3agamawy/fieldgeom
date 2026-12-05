---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L654"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# The witness check: a bound becomes a certified distance when the siblings are tested at the closest point

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** If the check fails nothing is claimed and the status stays bound-only

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API
> **6.2 The witness check**
>
> This is the step that turns a bound into a certified distance. The idea of a per-query certificate
> that may answer "unknown" is from Pei 2026. That paper proves it for hard union and for shapes
> without sharp edges. The version below is my own derivation. It covers any min/max tree and needs
> only exact leaves.
>
> Let `p` be the query point and let the winning leaf at `p` be `w`, with an EXACT class on the side
> `p` is on. Let `q` be a closest point to `p` on the surface of `w`, which every leaf returns. Walk
> from `w` up to the root. At each min node on the way, every other child must be positive at `q` by
> more than a margin. At each max node, every other child must be negative at `q` by more than the
> margin. The margin is the position error of `q` plus the error bounds of the sibling values.
>
> If the check passes, then near `q` the composite field equals the field of `w`, so `q` is on the
> composite surface. The true distance is then at most `|p - q|`, which is `|value|`. Because the
> value is also a lower bound, the two are equal: the value is the exact distance, `q` is the closest
> surface point, and the status is certified. If the check fails, nothing is claimed and the status
> stays bound-only.
>
> Details the implementation must respect:
>
> - The siblings are evaluated at `q` with the expression that is valid **at `q`**, not the pruned
>   expression of the region that contains `p`.
> - A tie at `q` fails the check. Coincident and tangent surfaces therefore report bound-only. Parts
>   of an assembly that touch are the common case (section 4.9).
> - For a face-set leaf the position error of `q` includes the leaf's tolerance term.
>
> With `Certify::Exact` a failed check escalates to a branch-and-bound closest-point search over the
> cache (Snyder 1992 is the template), which either returns a certified distance within the requested
> tolerance or stops at its budget and returns the best bound.
>
> Tests: P2 compares certified results with brute-force distances on random scenes. A certified
> result that disagrees beyond its bound is a hard failure.
>

Open in VS Code: [docs/ARCHITECTURE.md:654](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:654)

Groups it belongs to:

- How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals: with [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]], [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]], [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]], [[What each status promises certified, bound-only, unknown]]
<!-- context:end -->

## Connections
- [[Assemblies a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only]] - `references` [EXTRACTED]
- [[CertifyExact a failed check escalates to a branch-and-bound closest-point search]] - `references` [EXTRACTED]
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[P2 criteria 1 to 6 (foundation) intervals enclose, kernels, lower bound, declared classes, Booleans and offsets, witness check]] - `references` [INFERRED]
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]
- [[Pei 2026 Witnessed Boolean Contracts (preprint)]] - `cites` [EXTRACTED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[The witness check moves into P2]] - `references` [INFERRED]
- [[What a result from a face set promises certified, with rounding, in-trim and tolerance terms]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics
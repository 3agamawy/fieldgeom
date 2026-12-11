---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L684"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# The witness check: a bound becomes a certified distance when the siblings are tested at the closest point

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** If the check fails nothing is claimed and the status stays bound-only

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.11 What the tests must show before any of this is relied on
> - Hand-written STEP files of a box, a cylinder, a sphere, a torus and a bracket are also built as
>   Boolean expressions of primitives. The **sign** of the face-set leaf must equal the sign of the
>   expression at every test point outside the error band. This reference is fully independent of
>   the B-rep code.
> - The **distance** must agree with the primitive's closed form where one exists, and elsewhere must
>   never exceed a brute-force upper bound from dense samples of the faces, and must be within the
>   sampling step of it.
> - The **in-trim test** is compared with the slow winding-number method on random surface points.
> - The **face identity** of each result must be the face that the brute-force search finds nearest.
> - The **tolerance term** is tested by perturbing edge curves of a file by a known amount.
> - Results **with the face hierarchy and without it** must be identical.

Open in VS Code: [docs/ARCHITECTURE.md:684](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:684)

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

#graphify/concept #graphify/EXTRACTED #community/Community_168
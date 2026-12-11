---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L669"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# What each status promises: certified, bound-only, unknown

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf
> **4.11 What the tests must show before any of this is relied on**
>
> Details and pass criteria are in `docs/specs/P2.md`. In outline:
>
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
>

Open in VS Code: [docs/ARCHITECTURE.md:669](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:669)

Groups it belongs to:

- How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals: with [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]], [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]], [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]], [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]]
<!-- context:end -->

## Connections
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [EXTRACTED]
- [[Pei 2026 Witnessed Boolean Contracts (preprint)]] - `conceptually_related_to` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168
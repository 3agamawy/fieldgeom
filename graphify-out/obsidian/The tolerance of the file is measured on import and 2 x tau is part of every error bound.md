---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L408"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# The tolerance of the file is measured on import and 2 x tau is part of every error bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A STEP file describes each boundary curve three times, and the three agree only to the exporter's tolerance

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf
> **4.5 The tolerance of the file, and the error bound**
>
> A STEP file describes each boundary curve three times: as vertex points, as an edge curve, and as
> the edges of the two surfaces that meet there. The three agree only to the tolerance of the system
> that wrote the file. The file therefore defines the solid only up to that tolerance, and no reader
> can do better.
>
> - The importer **measures** the tolerance of each solid: the largest gap between a vertex and the
>   ends of its edge curves, and between an edge curve and each of its two surfaces. For analytic
>   pairs these gaps are bounded in closed form. The measured value `tau` is compared with the
>   uncertainty the file itself states, and a disagreement is reported.
> - `tau` is stored with the leaf. Every sample's `error_bound` includes `2 x tau`: once because the
>   file's edge curves may be that far off the surface, and once because two neighbouring faces may
>   disagree by that much about where their common boundary runs. This is my own derivation
>   (`docs/specs/P2.md`, section 3), checked by tests that perturb a file by a known amount.
> - The bound is relative to the file as stated: each face is its surface trimmed by its own edge
>   curves. If a file's curves are wrong in a way that still lies on its surfaces, no reader can
>   know.
> - Within about `tau` of the boundary the sign is not certified. The result contract already says
>   this: a sign is promised only when `abs(value) > error_bound`.
> - A solid whose measured tolerance is unusually large loads anyway, with a warning and a
>   correspondingly large bound.
>

Open in VS Code: [docs/ARCHITECTURE.md:408](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:408)

Groups it belongs to:

- How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals: with [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]], [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]], [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]], [[What each status promises certified, bound-only, unknown]]
<!-- context:end -->

## Connections
- [[Every result carries an error bound]] - `references` [EXTRACTED]
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - `references` [INFERRED]
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `semantically_similar_to` [INFERRED]
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - `references` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Product_Readiness_and_Identity
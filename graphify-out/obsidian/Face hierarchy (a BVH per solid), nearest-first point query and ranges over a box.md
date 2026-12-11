---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L480"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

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

Open in VS Code: [docs/ARCHITECTURE.md:480](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:480)
<!-- context:end -->

## Connections
- [[Faces grouped into nested boxes, split at the median along the longer side, at most four faces per box]] - `semantically_similar_to` [INFERRED]
- [[Karras 2012 Maximizing Parallelism in the Construction of BVHs]] - `conceptually_related_to` [INFERRED]
- [[P2 criterion 17 the hierarchy changes nothing, bit for bit]] - `references` [INFERRED]
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - `references` [EXTRACTED]
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[Where the imported solid goes next the face-set leaf and its BVH (not built yet)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168
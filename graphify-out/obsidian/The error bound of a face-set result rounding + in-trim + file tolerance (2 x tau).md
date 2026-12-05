---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L65"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# The error bound of a face-set result: rounding + in-trim + file tolerance (2 x tau)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference
> **3. The error bound of a face-set result**
>
> Three parts, added together:
>
> | Part | Where it comes from | How it is obtained |
> |---|---|---|
> | Rounding | float64 arithmetic in the kernels | rigorous: the kernels run on intervals, and the half-width of the result is the bound |
> | In-trim | a foot point too close to the face boundary to classify | rigorous: the undecided distance from step 3 above |
> | File tolerance | the file's curves do not lie exactly on its surfaces | `2 x tau`, with `tau` the measured tolerance of the solid |
>
> Why `2 x tau` (my own derivation, tested by criterion 15): the boundary term uses the file's edge
> curves, which are up to `tau` away from the surface, and two neighbouring faces may disagree by up
> to `tau` each about where their common boundary runs.
>
> What the bound is relative to: **the file as stated**, meaning each face is its surface trimmed by
> its own edge curves. If a file's curves are wrong in a way that still lies on its surfaces, no
> reader can know.
>

Open in VS Code: [docs/specs/P2.md:65](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:65)
<!-- context:end -->

## Connections
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `semantically_similar_to` [INFERRED]
- [[P2 criterion 15 file tolerance, the bound holds on perturbed models]] - `references` [EXTRACTED]
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - `references` [EXTRACTED]
- [[Why small errors in the in-trim test are harmless delta is added to the error bound]] - `references` [INFERRED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics
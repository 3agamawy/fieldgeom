---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L523"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# What the tests must show before the face set is relied on (section 4.11)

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

Open in VS Code: [docs/ARCHITECTURE.md:523](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:523)
<!-- context:end -->

## Connections
- [[P2 B-rep to field, CPU float64 reference]] - `references` [INFERRED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics
---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L484"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# What a result from a face set promises: certified, with rounding, in-trim and tolerance terms

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf
> **4.8 What a result from a face set promises**
>
> - A face set that is complete and passed the shell checks is EXACT on both sides. A sample from it
>   is `certified`, with an error bound made of rounding, the in-trim term `delta` and the tolerance
>   term. No witness check is needed when the face set is the whole model.
> - Inside a larger expression (an assembly, or later a stock) it behaves like a primitive. It
>   returns its closest point, which is what the witness check of section 6.2 asks of every leaf.
> - The gradient is the unit vector from the closest point to `p`, with the sign applied. On the
>   surface itself it is the normal used in section 4.4.
> - Identity: `PatchId.face` is the index of the face in the face set. A table kept with the leaf
>   maps the index to the STEP entity id, the face's name if the file gives one, and its surface
>   kind (section 9).
>

Open in VS Code: [docs/ARCHITECTURE.md:484](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:484)
<!-- context:end -->

## Connections
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics
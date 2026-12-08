---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 16"
location: "L553"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_16
---

# What the tests must show before the face set is relied on (section 4.11)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.8 What a result from a face set promises
> - A face set that is complete and passed the shell checks is EXACT on both sides. A sample from it
>   is `certified`, with an error bound made of rounding, the in-trim term `delta` and the tolerance
>   term. No witness check is needed when the face set is the whole model.
> - Inside a larger expression (an assembly, or later a stock) it behaves like a primitive. It
>   returns its closest point, which is what the witness check of section 6.2 asks of every leaf.
> - The gradient is the unit vector from the closest point to `p`, with the sign applied. On the
>   surface itself it is the normal used in section 4.4.
> - Identity: `PatchId.face` is the index of the face in the part's model (`brep::Model::faces`),
>   the same number for every solid and every use of the part. The model maps it to the STEP entity
>   id, the face's name if the file gives one, and its surface kind (section 9).
> - A face set names itself by a content id: the SHA-256 of a canonical dump of everything its
>   answers depend on. A `FaceSet` node of the graph refers to its solid by this id.

Open in VS Code: [docs/ARCHITECTURE.md:553](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:553)
<!-- context:end -->

## Connections
- [[P2 B-rep to field, CPU float64 reference]] - `references` [INFERRED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_16
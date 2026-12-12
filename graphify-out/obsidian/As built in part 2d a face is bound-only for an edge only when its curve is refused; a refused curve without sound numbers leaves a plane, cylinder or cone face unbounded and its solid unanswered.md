---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 422"
location: "L505"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_422
---

# As built in part 2d: a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.5 The tolerance of the file, and the error bound
> - Within about `tau` of the boundary the sign is not certified. The result contract already says
>   this: a sign is promised only when `abs(value) > error_bound`.

Open in VS Code: [docs/ARCHITECTURE.md:505](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:505)
<!-- context:end -->

## Connections
- [[E7 a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered]] - `references` [EXTRACTED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_422
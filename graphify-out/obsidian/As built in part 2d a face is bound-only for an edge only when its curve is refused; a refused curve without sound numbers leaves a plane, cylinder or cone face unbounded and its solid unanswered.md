---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 167"
location: "L505"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_167
---

# As built in part 2d: a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> So a model with a few unsupported faces loads, is exact and certified everywhere those faces
> cannot matter, and says "unknown" in the regions near them. The API reports every such face with
> its STEP entity id and type, and the UI lists them and can show the affected regions. Nothing is
> dropped and nothing is guessed.

Open in VS Code: [docs/ARCHITECTURE.md:506](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:506)
<!-- context:end -->

## Connections
- [[E7 a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered]] - `references` [EXTRACTED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_167
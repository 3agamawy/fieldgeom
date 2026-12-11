---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 307"
location: "L505"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_307
---

# As built in part 2d: a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> - If `l > u`, no bound-only face can be the nearest one. The result is the normal certified one.

Open in VS Code: [docs/ARCHITECTURE.md:505](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:505)
<!-- context:end -->

## Connections
- [[E7 a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered]] - `references` [EXTRACTED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_307
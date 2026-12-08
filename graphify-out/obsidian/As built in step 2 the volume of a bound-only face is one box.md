---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 258"
location: "L498"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_258
---

# As built in step 2: the volume of a bound-only face is one box

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> So a model with a few unsupported faces loads, is exact and certified everywhere those faces
> cannot matter, and says "unknown" in the regions near them. The API reports every such face with
> its STEP entity id and type, and the UI lists them and can show the affected regions. Nothing is
> dropped and nothing is guessed.

Open in VS Code: [docs/ARCHITECTURE.md:498](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:498)
<!-- context:end -->

## Connections
- [[F1 a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_258
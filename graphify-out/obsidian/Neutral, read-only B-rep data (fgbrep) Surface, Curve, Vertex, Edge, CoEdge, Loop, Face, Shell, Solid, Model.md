---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 78"
location: "L245"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_78
---

# Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.1 What is imported, and what is deliberately not built
> The STEP reader (P1) turns a file into neutral, read-only B-rep data. The engine never modifies a
> B-rep. There are no B-rep Booleans, no healing and no fillets. The data is used to answer three
> questions only: where is the closest point of this face, is this surface point inside the face's
> boundary, and which faces meet at this edge or vertex.

Open in VS Code: [docs/ARCHITECTURE.md:245](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:245)
<!-- context:end -->

## Connections
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - `references` [EXTRACTED]
- [[Model]] - `implements` [EXTRACTED]
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_78
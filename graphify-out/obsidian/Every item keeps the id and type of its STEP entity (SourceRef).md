---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L279"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# Every item keeps the id and type of its STEP entity (SourceRef)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A diagnostic or a picked face can always be traced to a line of the file

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.1 What is imported, and what is deliberately not built
> Every item keeps the id and type of the STEP entity it came from, so a diagnostic or a picked face
> can always be traced to a line of the file.

Open in VS Code: [docs/ARCHITECTURE.md:279](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:279)
<!-- context:end -->

## Connections
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - `references` [INFERRED]
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - `references` [INFERRED]
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - `references` [EXTRACTED]
- [[SourceRef]] - `implements` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Assembly_Representation_Mapping
---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L876"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Face table of an imported solid: STEP entity id, name, surface kind and geometric signature

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 9. Identity and provenance
> For an imported solid a face table is kept with the leaf: for each face the STEP entity id, the
> name if the file gives one, the surface kind, and a geometric signature (surface parameters,
> bounding box, neighbours). Picking returns the `PatchId`, and the table turns it into what a person
> recognizes.

Open in VS Code: [docs/ARCHITECTURE.md:915](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:915)
<!-- context:end -->

## Connections
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - `semantically_similar_to` [INFERRED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping
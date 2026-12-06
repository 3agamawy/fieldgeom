---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L1366"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> **Drawing generation.** A view is a projection of the model: visible edges are where the patch id
> changes or where the surface turns away from the viewer, both of which the field and the mesh with
> identity give. A section is the field restricted to a plane, which is a 2D field of the same kind
> as a sketch profile. A dimension is attached to faces and edges by `PatchId`, so it follows the
> model through edits. Output formats (DXF, PDF) are exporters. Nothing in the kernel is specific to
> drawings.

Open in VS Code: [docs/ARCHITECTURE.md:1374](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1374)
<!-- context:end -->

## Connections
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q4 drawings and 2D import]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity
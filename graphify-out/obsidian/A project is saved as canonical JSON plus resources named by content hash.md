---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L1091"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# A project is saved as canonical JSON plus resources named by content hash

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.4 Project model
> - A project is saved as a small text file (the model, in canonical JSON) plus its resources, each
>   in a file named by its hash. The text file can be read, compared and versioned. The original CAD
>   file is kept as a resource, so a part can be re-imported by a newer reader.

Open in VS Code: [docs/ARCHITECTURE.md:1152](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1152)
<!-- context:end -->

## Connections
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [INFERRED]
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity
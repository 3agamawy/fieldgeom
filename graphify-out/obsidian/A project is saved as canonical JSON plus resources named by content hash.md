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
> ```
> Project        id, name, schema version, units (mm), history
>   Part         id, name, body (NodeId: the root of its field graph), import record, face table
>   Assembly     id, name, occurrences: [ id, name, target (part or assembly), transform ]
>   Resources    immutable blobs by content hash: imported B-rep data, the original file, profiles
>   Graph        every field node and named parameter
>   ---------------------------------------------------------------- Phase 2 and later
>   Stock        id, base shape (NodeId), material name
>   Setup        id, part or assembly, stock, work coordinate system (a frame), fixture (NodeId), machine
>   Tool         id, cutting profile (Profile2D), holder profile, flutes, default feeds and speeds
>   Operation    id, setup, tool, strategy and its parameters, target faces (sets of PatchId)
>   Toolpath     id, operation, moves in the controller-neutral format, the revision it was made from
>   Post         id, target controller, options
> ```

Open in VS Code: [docs/ARCHITECTURE.md:1091](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1091)
<!-- context:end -->

## Connections
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [INFERRED]
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity
---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L1138"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Service interface (section 12.6): versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash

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

Open in VS Code: [docs/ARCHITECTURE.md:1138](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1138)
<!-- context:end -->

## Connections
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - `references` [INFERRED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity
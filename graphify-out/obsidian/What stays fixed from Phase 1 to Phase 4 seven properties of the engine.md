---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L10"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# What stays fixed from Phase 1 to Phase 4: seven properties of the engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4)
> **1. What stays fixed from Phase 1 to Phase 4**
>
> These are the properties of the engine that the product is built on. Each is in
> `docs/ARCHITECTURE.md`.
>
> | Property | Where | Why the product needs it |
> |---|---|---|
> | One geometric model: the field graph | sections 3 to 5 | design, stock, tools, fixtures and machine parts are the same kind of object, so every query works on all of them |
> | Every result has an error bound and a status | section 6 | simulation, collision and inspection results can be trusted or are marked as not certified |
> | Identity on every result (`PatchId`) | section 9 | selecting faces, attaching dimensions, tracing a surface point to the move that cut it |
> | Every change is a command, every state a revision | section 12.3 | undo and redo, history, scripts, later collaboration |
> | Long work runs as cancellable jobs | section 12.2 | the interface never freezes |
> | Clients contain no geometry code | section 2 | the Phase 1 viewer and the Phase 4 applications are different front ends of one engine |
> | Importers, exporters and post-processors are plugins | sections 12.5, 14 | a new CAD format or a new controller is an addition, not a change |
>

Open in VS Code: [docs/PRODUCT_ROADMAP.md:10](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:10)
<!-- context:end -->

## Connections
- [[Edits are commands on the field graph (undo, redo, history)]] - `references` [EXTRACTED]
- [[Every result carries an error bound]] - `references` [EXTRACTED]
- [[Importers and exporters are plugins behind interfaces]] - `references` [EXTRACTED]
- [[Long-running work runs as cancellable jobs with progress]] - `references` [EXTRACTED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [EXTRACTED]
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - `references` [INFERRED]
- [[The field graph is the design model parametric, editable, serializable, diffable]] - `references` [EXTRACTED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity
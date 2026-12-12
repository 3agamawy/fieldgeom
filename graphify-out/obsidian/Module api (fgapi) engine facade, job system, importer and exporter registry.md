---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L102"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Module api (fg::api): engine facade, job system, importer and exporter registry

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | view (new, Phase 1.5) | `fg::view` | the two new ways to form the surface (step #8): the cells of one fixed grid that may hold surface (`cells.h`), the direct view with a ray a pixel, which takes a cut plane with the camera (`direct.h`), and the kept surface points with their refill after an edit (`witness.h`). A point stands for a flat piece of the surface: the disc of its footprint, c …

Open in VS Code: [docs/ARCHITECTURE.md:102](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:102)
<!-- context:end -->

## Connections
- [[Client bindings (Python fieldgeom, P2) nanobind wrappers over the facade]] - `references` [EXTRACTED]
- [[Client cli (fg executable, P1)]] - `references` [EXTRACTED]
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - `references` [EXTRACTED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [INFERRED]
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `references` [EXTRACTED]
- [[Module project (fgproject) project model, commands, revisions, stored resources]] - `references` [EXTRACTED]
- [[Module query (fgquery) probe, closest point, casts, slices, clearance, deviation, mass properties]] - `references` [EXTRACTED]
- [[engine.h]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3
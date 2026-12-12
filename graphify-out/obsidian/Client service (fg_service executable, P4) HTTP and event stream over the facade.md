---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L103"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Client service (fg_service executable, P4): HTTP and event stream over the facade

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | product | api (new) | `fg::api` | engine facade, job system, importer and exporter registry; since Phase 1.5 `api::Document`, the open model with its history and one state number that goes up with every edit (`document.h`, steps #24 to #27), and the checks of steps #9 to #11 as requests (`checks.h`) | all of the above |

Open in VS Code: [docs/ARCHITECTURE.md:112](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:112)
<!-- context:end -->

## Connections
- [[Client web (TypeScript browser UI, P4) uses the service protocol only]] - `references` [EXTRACTED]
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module api (fgapi) engine facade, job system, importer and exporter registry]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[Service interface (section 12.6) versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3
---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L95"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Module query (fg::query): probe, closest point, casts, slices, clearance, deviation, mass properties

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | sweep (new, Phase 2, milestone 1) | `fg::sweep` | the shape of a tool as round stages in `(r, z)` with interval numbers (`profile.h`), straight moves, the method for them behind `SweepMethod`, and the swept solid of a tool along its moves as a field (`sweep.h`). Planned: arcs (C3), general motion (M4) | core |

Open in VS Code: [docs/ARCHITECTURE.md:95](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:95)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module api (fgapi) engine facade, job system, importer and exporter registry]] - `references` [EXTRACTED]
- [[Module cache (fgcache) spatial index interface and implementations]] - `references` [EXTRACTED]
- [[Module mesh (fgmesh, first version in P4) feature-preserving extraction]] - `references` [EXTRACTED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3
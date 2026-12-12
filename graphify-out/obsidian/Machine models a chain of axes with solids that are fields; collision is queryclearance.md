---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 33"
location: "L1398"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_33
---

# Machine models: a chain of axes with solids that are fields; collision is query::clearance

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.6 Service interface
> **As built in P4** (`apps/service/service.h` lists every request): models, jobs, probes and clicks as
> planned. Different from the plan below: uploads stay in memory and are never written to disk, progress
> is asked for (`GET /api/v1/state`) instead of streamed, and meshes, cuts and maps travel in one small
> container of plain arrays (`apps/service/pack.h`) instead of glTF. The service listens on 127.0.0.1
> only, makes a new key at each start, and refuses a request without the key, from another origin or
> under another host name. Projects, commands and undo come with the phases that need them.

Open in VS Code: [docs/ARCHITECTURE.md:1398](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1398)
<!-- context:end -->

## Connections
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q2.5 Machine models kinematics, travel limits, collision]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_33
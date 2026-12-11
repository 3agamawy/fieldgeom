---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 33"
location: "L1256"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_33
---

# The browser draws and does not compute geometry: picking and probing are ray casts in the engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** What the user reads off is the engine's certified answer, at any zoom

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.2 Jobs
> As built in step 2 (interface 0.2.0, `include/fieldgeom/api/engine.h`; step 3 made it 0.3.0 with
> `Engine::surface` and its `SurfaceJob`, the drawn surface): there is no `Project` yet.
> `Engine::load` and `load_file` start a `LoadJob` (read the file, then build the scene),
> `Engine::evaluate` starts an `EvalJob` over a batch of points, and `ImportJob` reads without
> building a field. Each job class gives its own typed result (`result()`, `scene()`, `samples()`)
> only after it succeeded; `wait()` returns the final state and `failure()` the reason in words. A
> batch is evaluated in pieces by `EngineConfig::threads` workers, cancelled between pieces, and the
> samples are the same bits for any number of threads (tested with 1, 2, 4 and 5).

Open in VS Code: [docs/ARCHITECTURE.md:1256](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1256)
<!-- context:end -->

## Connections
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - `conceptually_related_to` [INFERRED]
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]
- [[The web application (section 13)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_33
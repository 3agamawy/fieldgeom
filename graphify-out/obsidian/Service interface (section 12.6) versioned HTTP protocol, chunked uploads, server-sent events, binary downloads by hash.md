---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L1186"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Service interface (section 12.6): versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.2 Jobs
> As built in step 2 (interface 0.2.0, `include/fieldgeom/api/engine.h`; step 3 made it 0.3.0 with
> `Engine::surface` and its `SurfaceJob`, the drawn surface): there is no `Project` yet.
> `Engine::load` and `load_file` start a `LoadJob` (read the file, then build the scene),
> `Engine::evaluate` starts an `EvalJob` over a batch of points, and `ImportJob` reads without
> building a field. Each job class gives its own typed result (`result()`, `scene()`, `samples()`)
> only after it succeeded; `wait()` returns the final state and `failure()` the reason in words. A
> batch is evaluated in pieces by `EngineConfig::threads` workers, cancelled between pieces, and the
> samples are the same bits for any number of threads (tested with 1, 2, 4 and 5).

Open in VS Code: [docs/ARCHITECTURE.md:1186](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1186)
<!-- context:end -->

## Connections
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - `references` [INFERRED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3
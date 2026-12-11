---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 167"
location: "L1139"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_167
---

# As built in step 2: the facade is interface 0.2.0 and there is no Project yet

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

Open in VS Code: [docs/ARCHITECTURE.md:1218](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1218)
<!-- context:end -->

## Connections
- [[F9 jobs are typed (ImportJob, LoadJob, EvalJob) and give their result only after success; interface 0.2.0]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_167
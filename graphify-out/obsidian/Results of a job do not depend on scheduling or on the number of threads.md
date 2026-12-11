---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 275"
location: "L1080"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_275
---

# Results of a job do not depend on scheduling or on the number of threads

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.2 Jobs
> - **The engine never blocks its caller.** `start` returns at once. Progress is polled or pushed.
> - **Cancellation is cooperative and clean.** Workers check between chunks. A cancelled job
>   publishes nothing: outputs appear only when a job succeeds, all at once.
> - **Results do not depend on scheduling.** The output of a job is a function of its inputs, its
>   parameters, the engine version and the backend's precision class. It does not depend on the
>   number of threads or on what else is running.
> - **Outputs are stored by content hash** (meshes, slices, reports). A repeated request is answered
>   from the store, and a large output can be fetched in pieces.

Open in VS Code: [docs/ARCHITECTURE.md:1208](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1208)
<!-- context:end -->

## Connections
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_275
---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Job Progress"
location: "L1041"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Job_Progress
---

# Results of a job do not depend on scheduling or on the number of threads

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.2 Jobs
> - **Results do not depend on scheduling.** The output of a job is a function of its inputs, its
>   parameters, the engine version and the backend's precision class. It does not depend on the
>   number of threads or on what else is running.

Open in VS Code: [docs/ARCHITECTURE.md:1041](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1041)
<!-- context:end -->

## Connections
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Job_Progress
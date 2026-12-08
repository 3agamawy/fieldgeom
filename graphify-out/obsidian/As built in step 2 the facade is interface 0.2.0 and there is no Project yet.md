---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 83"
location: "L1139"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_83
---

# As built in step 2: the facade is interface 0.2.0 and there is no Project yet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.1 The facade
> - **No global state.** Two `Engine` objects in one process do not know about each other. The seed
>   for anything random is in `EngineConfig`.
> - **One facade, three faces.** The C++ API is this facade. The Python module wraps it. The service
>   exposes it over HTTP. A feature that exists in one exists in all three, because there is one
>   implementation.
> - **Versioned.** The facade, the service protocol and the file format each carry a version number.
>   A client states the version it was built for and is refused clearly when it is too old or too
>   new.

Open in VS Code: [docs/ARCHITECTURE.md:1139](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1139)
<!-- context:end -->

## Connections
- [[F9 jobs are typed (ImportJob, LoadJob, EvalJob) and give their result only after success; interface 0.2.0]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_83
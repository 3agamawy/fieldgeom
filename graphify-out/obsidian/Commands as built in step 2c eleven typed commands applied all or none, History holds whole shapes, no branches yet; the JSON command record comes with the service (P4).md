---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 169"
location: "L1172"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_169
---

# Commands as built in step 2c: eleven typed commands applied all or none, History holds whole shapes, no branches yet; the JSON command record comes with the service (P4)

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

Open in VS Code: [docs/ARCHITECTURE.md:1172](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1172)
<!-- context:end -->

## Connections
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - `references` [EXTRACTED]
- [[L8 edits are eleven typed commands, applied all or none; their JSON form comes with the service (P4)]] - `references` [EXTRACTED]
- [[history.h]] - `rationale_for` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_169
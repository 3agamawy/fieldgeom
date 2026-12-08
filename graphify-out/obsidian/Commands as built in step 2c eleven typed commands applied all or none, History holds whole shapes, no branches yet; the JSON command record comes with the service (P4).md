---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 186"
location: "L1172"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_186
---

# Commands as built in step 2c: eleven typed commands applied all or none, History holds whole shapes, no branches yet; the JSON command record comes with the service (P4)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.3 Commands, revisions, undo and redo
> - **Every change is a command.** The UI, a Python script and the service all send the same
>   commands. Nothing reaches into the model directly.
> - **A command produces a new revision.** The project state is an immutable value, like the `Graph`
>   inside it. A revision shares everything it did not change with the one before it.
> - **Undo is moving the head back one revision. Redo is moving it forward.** There are no inverse
>   operations to write and get wrong. Applying a new command after an undo starts a new branch.
> - **The history is a list of commands with their revisions.** It is also a replayable script and a
>   journal for recovery after a crash.
> - **Derived data follows by itself.** Caches and meshes are keyed by the content of what they were
>   built from, so after an undo the old cache is found again if it is still stored, and after an
>   edit only the changed region is rebuilt (section 5).
> - **Several steps can form one history entry** (an import creates many nodes).

Open in VS Code: [docs/ARCHITECTURE.md:1172](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1172)
<!-- context:end -->

## Connections
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - `references` [EXTRACTED]
- [[L8 edits are eleven typed commands, applied all or none; their JSON form comes with the service (P4)]] - `references` [EXTRACTED]
- [[history.h]] - `rationale_for` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_186
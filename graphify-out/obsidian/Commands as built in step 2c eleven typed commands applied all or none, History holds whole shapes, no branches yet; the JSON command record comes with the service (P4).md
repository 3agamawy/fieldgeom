---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Diagnostics Counts"
location: "L1143"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# Commands as built in step 2c: eleven typed commands applied all or none, History holds whole shapes, no branches yet; the JSON command record comes with the service (P4)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.3 Commands, revisions, undo and redo
> *As built in step 2c* (`graph/history.h`; `DECISIONS.md`, L8 to L10). Eleven commands exist as
> typed values, under the names their JSON form will have: `graph.set_param`, `graph.add_node`,
> `graph.set_node`, `graph.suppress`, `graph.remove_node`, `graph.set_root`, `feature.declare`,
> `feature.set`, `feature.remove`, `datum.add` and `datum.remove`. Several applied together are one
> history entry and are all applied or none. `History` holds whole shapes, so a revision does not
> yet share what it did not change with the one before, and an edit after an undo drops what was
> undone instead of starting a branch. The command record with `type`, `version` and JSON `args`
> comes with the service (P4).

Open in VS Code: [docs/ARCHITECTURE.md:1143](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1143)
<!-- context:end -->

## Connections
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - `references` [EXTRACTED]
- [[L8 edits are eleven typed commands, applied all or none; their JSON form comes with the service (P4)]] - `references` [EXTRACTED]
- [[history.h]] - `rationale_for` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Diagnostics_Counts
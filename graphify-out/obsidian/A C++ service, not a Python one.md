---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 36"
location: "L1240"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_36
---

# A C++ service, not a Python one

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** One executable that also serves the UI, with no Python runtime to install at a customer

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.3 Commands, revisions, undo and redo
> *As built in step 2c* (`graph/history.h`; `DECISIONS.md`, L8 to L10). Eleven commands exist as
> typed values, under the names their JSON form will have: `graph.set_param`, `graph.add_node`,
> `graph.set_node`, `graph.suppress`, `graph.remove_node`, `graph.set_root`, `feature.declare`,
> `feature.set`, `feature.remove`, `datum.add` and `datum.remove`. Several applied together are one
> history entry and are all applied or none. `History` holds whole shapes, so a revision does not
> yet share what it did not change with the one before, and an edit after an undo drops what was
> undone instead of starting a branch. The command record with `type`, `version` and JSON `args`
> comes with the service (P4).

Open in VS Code: [docs/ARCHITECTURE.md:1241](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1241)
<!-- context:end -->

## Connections
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_36
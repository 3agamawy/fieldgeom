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

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.3 Commands, revisions, undo and redo
> *As built in step 2c* (`graph/history.h`; `DECISIONS.md`, L8 to L10). Eleven commands exist as
> typed values, under the names their JSON form will have: `graph.set_param`, `graph.add_node`,
> `graph.set_node`, `graph.suppress`, `graph.remove_node`, `graph.set_root`, `feature.declare`,
> `feature.set`, `feature.remove`, `datum.add` and `datum.remove`. Several applied together are one
> history entry and are all applied or none. `History` holds whole shapes, so a revision does not
> yet share what it did not change with the one before, and an edit after an undo drops what was
> undone instead of starting a branch. The command record with `type`, `version` and JSON `args`
> comes with the service (P4).

Open in VS Code: [docs/ARCHITECTURE.md:1186](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1186)
<!-- context:end -->

## Connections
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - `references` [INFERRED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3
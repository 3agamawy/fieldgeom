---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 187"
location: "L1256"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_187
---

# The browser draws and does not compute geometry: picking and probing are ray casts in the engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** What the user reads off is the engine's certified answer, at any zoom

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.3 Commands, revisions, undo and redo
> *As built in step 2c* (`graph/history.h`; `DECISIONS.md`, L8 to L10). Eleven commands exist as
> typed values, under the names their JSON form will have: `graph.set_param`, `graph.add_node`,
> `graph.set_node`, `graph.suppress`, `graph.remove_node`, `graph.set_root`, `feature.declare`,
> `feature.set`, `feature.remove`, `datum.add` and `datum.remove`. Several applied together are one
> history entry and are all applied or none. `History` holds whole shapes, so a revision does not
> yet share what it did not change with the one before, and an edit after an undo drops what was
> undone instead of starting a branch. The command record with `type`, `version` and JSON `args`
> comes with the service (P4).

Open in VS Code: [docs/ARCHITECTURE.md:1256](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1256)
<!-- context:end -->

## Connections
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - `conceptually_related_to` [INFERRED]
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]
- [[The web application (section 13)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_187
---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 347"
location: "L1337"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_347
---

# Serialization: one canonical JSON document that always produces the same bytes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model
> **12.3 Commands, revisions, undo and redo**
>
> ```cpp
> struct Command { std::string type; std::uint32_t version; Json args; };
> // examples: "project.import", "graph.set_param", "graph.add_node", "part.rename", "setup.set_wcs"
> ```
>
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
>
> Open CASCADE's application framework and FreeCAD, read as public documentation only, use
> transactions with recorded changes for undo and a dependency graph for recomputation. Immutable
> revisions give the same behaviour with less to get wrong, and the field graph already is the
> dependency graph.
>
> *As built in step 2c* (`graph/history.h`; `DECISIONS.md`, L8 to L10). Eleven commands exist as
> typed values, under the names their JSON form will have: `graph.set_param`, `graph.add_node`,
> `graph.set_node`, `graph.suppress`, `graph.remove_node`, `graph.set_root`, `feature.declare`,
> `feature.set`, `feature.remove`, `datum.add` and `datum.remove`. Several applied together are one
> history entry and are all applied or none. `History` holds whole shapes, so a revision does not
> yet share what it did not change with the one before, and an edit after an undo drops what was
> undone instead of starting a branch. The command record with `type`, `version` and JSON `args`
> comes with the service (P4).
>

Open in VS Code: [docs/ARCHITECTURE.md:1337](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1337)
<!-- context:end -->

## Connections
- [[As built in step 2b the canonical JSON document is the shape file; diff and the store for imported data are not built yet]] - `references` [EXTRACTED]
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - `references` [EXTRACTED]
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [EXTRACTED]
- [[Part 2b, fields without STEP a shape file that fg probe and fg view accept; it is the graph's own canonical JSON]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[The field graph is the design model parametric, editable, serializable, diffable]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_347
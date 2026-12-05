---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Modules and Layering"
location: "L1047"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Modules_and_Layering
---

# Commands, revisions, undo and redo: every change is a command that produces a new immutable revision

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Undo is moving the head back one revision, so there are no inverse operations to get wrong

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

Open in VS Code: [docs/ARCHITECTURE.md:1047](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1047)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[The facade Engine and Project; one facade with three faces, no global state, versioned]], [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]], [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]], [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]]
<!-- context:end -->

## Connections
- [[Edits are commands on the field graph (undo, redo, history)]] - `references` [INFERRED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[S6 every change to a project is a command that produces a new immutable revision]] - `semantically_similar_to` [INFERRED]
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Modules_and_Layering
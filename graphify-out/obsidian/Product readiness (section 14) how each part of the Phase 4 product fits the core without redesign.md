---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L1319"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Product readiness (section 14): how each part of the Phase 4 product fits the core without redesign

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.2 Jobs
> As built in step 2 (interface 0.2.0, `include/fieldgeom/api/engine.h`; step 3 made it 0.3.0 with
> `Engine::surface` and its `SurfaceJob`, the drawn surface): there is no `Project` yet.
> `Engine::load` and `load_file` start a `LoadJob` (read the file, then build the scene),
> `Engine::evaluate` starts an `EvalJob` over a batch of points, and `ImportJob` reads without
> building a field. Each job class gives its own typed result (`result()`, `scene()`, `samples()`)
> only after it succeeded; `wait()` returns the final state and `failure()` the reason in words. A
> batch is evaluated in pieces by `EngineConfig::threads` workers, cancelled between pieces, and the
> samples are the same bits for any number of threads (tested with 1, 2, 4 and 5).

Open in VS Code: [docs/ARCHITECTURE.md:1319](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1319)
<!-- context:end -->

## Connections
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - `references` [EXTRACTED]
- [[Controller-neutral toolpath format moves with the tool axis as a direction; arcs stay arcs]] - `references` [EXTRACTED]
- [[Drawing generation views from patch-id changes, sections as 2D fields, dimensions attached by PatchId]] - `references` [EXTRACTED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - `references` [EXTRACTED]
- [[Machine models a chain of axes with solids that are fields; collision is queryclearance]] - `references` [EXTRACTED]
- [[Mass properties as enclosures computed from ranges]] - `references` [EXTRACTED]
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - `references` [EXTRACTED]
- [[Post-processors one per target controller behind one interface; the G-code reader is the inverse]] - `references` [EXTRACTED]
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - `references` [EXTRACTED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168
---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 144"
location: "L1319"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_144
---

# Product readiness (section 14): how each part of the Phase 4 product fits the core without redesign

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.6 Service interface
> **As built in P4** (`apps/service/service.h` lists every request): models, jobs, probes and clicks as
> planned. Different from the plan below: uploads stay in memory and are never written to disk, progress
> is asked for (`GET /api/v1/state`) instead of streamed, and meshes, cuts and maps travel in one small
> container of plain arrays (`apps/service/pack.h`) instead of glTF. The service listens on 127.0.0.1
> only, makes a new key at each start, and refuses a request without the key, from another origin or
> under another host name. Projects, commands and undo come with the phases that need them.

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

#graphify/concept #graphify/EXTRACTED #community/Community_144
---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 2"
location: "L841"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_2
---

# Sweeps (section 8, Phase 2): ToolProfile, Motion and SweepMethod behind an interface

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.5 Importers, exporters and diagnostics
> - STEP is the first importer (P1). STL is the second (P4, for cross-checking): a triangle mesh is
>   a face set whose faces are all planar, so it uses the same leaf.
> - **Never fail silently** is enforced by construction. An importer has no way to skip an entity
>   without either producing data for it or adding a `Diagnostic`. The census counts every entity
>   type seen, so "what is in my files and what is unsupported" (P6) is a report, not an
>   investigation.
> - Exporters mirror this interface: meshes first (P4 uses one internally to send geometry to the
>   browser), drawings and others in Phase 4. A post-processor is not an exporter. It has its own
>   interface (section 14).

Open in VS Code: [docs/ARCHITECTURE.md:1332](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1332)
<!-- context:end -->

## Connections
- [[Hasegawa, Rosso, Tsuzuki 2018 Interactive CNC simulation using distance fields]] - `cites` [EXTRACTED]
- [[Inverted trajectory the swept field is the smallest tool distance over the motion]] - `references` [EXTRACTED]
- [[Module sweep (fgsweep, Phase 2) tool profile, motion, sweep methods]] - `references` [INFERRED]
- [[Sweep methods LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4]] - `references` [EXTRACTED]
- [[Tool sweeps behind an interface stock = base shape minus the union of swept tools]] - `references` [INFERRED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_2
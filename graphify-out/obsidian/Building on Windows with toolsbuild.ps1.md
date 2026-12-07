---
source_file: "README.md"
type: "concept"
community: "Community 28"
location: "L210"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_28
---

# Building on Windows with tools/build.ps1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › All phases
> **Phase 1: STEP in, distance-field engine, see it**
>
> | Item | Content | Status |
> |---|---|---|
> | P0 | Repository, build, test runner, benchmark harness | done |
> | P1 | STEP reader: ISO 10303-21 parsing; AP203, AP214 and AP242 geometry and topology; units; assemblies; topology validation and measured tolerance | done ([[reportsP1\|report]]) |
> | P2 | B-rep to field: the CPU float64 reference with error bounds | done in its slimmed form, as step 2 ([[reportsP2\|report]]) |
> | P3 | GPU evaluation: face hierarchy with lower-bound culling, brick cache, GPU matching the CPU within the bound | |
> | P4 | Upload and viewer, the first client of the engine API: face and instance tree, 3D view, sections coloured by distance, click-to-probe, error-bound heat map | |
> | P5 | Freeform faces: trimmed B-spline surfaces with certified bounds; surfaces of revolution and extrusion | edges on B-spline curves done in step 2; the surfaces not started |
> | P6 | Hardening on real files and larger assemblies | |
> | Gate 1 | Review of Phase 1 | |
>

Open in VS Code: [README.md:211](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:211)
<!-- context:end -->

## Connections
- [[README]] - `references` [EXTRACTED]
- [[build.ps1]] - `references` [EXTRACTED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_28
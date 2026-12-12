---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 33"
location: "L921"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_33
---

# Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache › 7.1 Interface
> Queries see only this interface. The first implementation is an octree on the CPU. A hash grid of
> bricks and a NanoVDB index grid are the candidates for the GPU. NanoVDB can now change its tree on
> the GPU (Sifakis 2026), which a growing stock needs, and we would use it as an index and not as the
> field itself. Its licence was checked as the brief asks: the OpenVDB repository, which contains
> NanoVDB, carries the Apache License 2.0 (read from the repository on 2026-12-03). Nothing is built
> on it before you say so, and gate G1 compares it with the hash grid.

Open in VS Code: [docs/ARCHITECTURE.md:921](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:921)
<!-- context:end -->

## Connections
- [[Bank, Bugdayci 2026 FusionCut, B-rep cutter-workpiece engagement]] - `cites` [EXTRACTED]
- [[C3 cut playback, 3-axis and 3+2]] - `references` [EXTRACTED]
- [[Hart 1996 Sphere Tracing]] - `cites` [EXTRACTED]
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - `references` [EXTRACTED]
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[Machine models a chain of axes with solids that are fields; collision is queryclearance]] - `references` [EXTRACTED]
- [[Module query (fgquery) probe, closest point, casts, slices, clearance, deviation, mass properties]] - `references` [INFERRED]
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[Q5 CMM inspection]] - `references` [EXTRACTED]
- [[Queries closest point, ray and sphere cast, engagement volume, collision, clearance]] - `references` [INFERRED]
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - `references` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_33
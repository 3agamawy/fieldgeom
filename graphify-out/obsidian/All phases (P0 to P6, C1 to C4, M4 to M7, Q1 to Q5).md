---
source_file: "README.md"
type: "concept"
community: "Brief, Phases and Plan"
location: "L163"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# All phases (P0 to P6, C1 to C4, M4 to M7, Q1 to Q5)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom
> **All phases**
>
> **Phase 1: STEP in, distance-field engine, see it**
>
> | Item | Content | Status |
> |---|---|---|
> | P0 | Repository, build, test runner, benchmark harness | done |
> | P1 | STEP reader: ISO 10303-21 parsing; AP203, AP214 and AP242 geometry and topology; units; assemblies; topology validation and measured tolerance | done ([[reportsP1\|report]]) |
> | P2 | B-rep to field: the CPU float64 reference with error bounds | |
> | P3 | GPU evaluation: face hierarchy with lower-bound culling, brick cache, GPU matching the CPU within the bound | |
> | P4 | Upload and viewer, the first client of the engine API: face and instance tree, 3D view, sections coloured by distance, click-to-probe, error-bound heat map | |
> | P5 | Freeform faces: trimmed B-spline surfaces with certified bounds; surfaces of revolution and extrusion | |
> | P6 | Hardening on real files and larger assemblies | |
> | Gate 1 | Review of Phase 1 | |
>
> **Phase 2: cuts (after Phase 1 is approved)**
>
> | Item | Content |
> |---|---|
> | C1 | Cusp test and the tool-sweep tests |
> | C2 | Guaranteed interval culling for tool sweeps, with a workload of 500,000 cutter locations |
> | C3 | Cut playback for 3-axis and 3+2: tools, stock, toolpaths, G-code reading, deviation and gouge display |
> | C4 | Simple toolpath generators: raster finishing and Z-level roughing |
> | Gate G1 | Thesis check: the GPU against an optimized CPU reference at equal error |
>
> **Phase 3: deeper engine**
>
> | Item | Content |
> |---|---|
> | M4 | Continuous 5-axis swept volumes |
> | M5 | Curve tracing as field intersection, and 3D constant engagement |
> | M6 | Accessibility and sequencing |
> | M7 | CAD modelling layer: parametric editing, sketches, blends, shells, patterns, mass properties, meshing |
>
> **Phase 4: the CAD/CAM product (planned only, built last)**
>
> | Item | Content |
> |---|---|
> | Q1 | CAD application: sketcher, feature tree, parametric editing, assemblies |
> | Q2 | CAM application: setups, stock, tool library, operations, simulation, machine models and collision |
> | Q3 | Post-processors and G-code output, with simulation of the emitted program |
> | Q4 | Drawings (views, sections, dimensions) and 2D import |
> | Q5 | Inspection (CMM): planning, probe paths, deviation reports |
>
> The breakdown is proposed in [[docsPRODUCT_ROADMAP|`docs/PRODUCT_ROADMAP.md`]]. Nothing built in
> Phases 1 to 3 should need to be thrown away or redesigned for Phase 4.
>

Open in VS Code: [README.md:163](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:163)
<!-- context:end -->

## Connections
- [[Phase 1 STEP in, SDF engine, see it]] - `references` [EXTRACTED]
- [[Phase 2 cuts (only after Phase 1 is approved)]] - `references` [EXTRACTED]
- [[Phase 3 deeper engine]] - `references` [EXTRACTED]
- [[Phase 4 the CADCAM product, built last]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Brief_Phases_and_Plan
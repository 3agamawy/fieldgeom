---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "Brief, Phases and Plan"
location: "L59"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# P1: STEP reader (own, read-only)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> PHASE 1 - STEP in, SDF engine, see it (the first deliverable)
> P0  Repo, build, test runner, benchmark harness. DONE (this was M0). GPU bring-up (a CUDA kernel running, verified against the CPU) happens at the start of P3, after I approve the CUDA install.
> P1  STEP reader (own, read-only). ISO 10303-21 parsing, with geometry and topology for AP203/AP214/AP242, unit conversion to mm, assembly instance transforms, and B-rep topology (solids, shells, faces, loops, edges) with validation. Surfaces: plane, cylinder, cone, sphere, torus first. Curves: line, circle, ellipse. B-spline, revolution and extrusion entities are recognized and reported, then hand …
> P2  B-rep to field, CPU float64 reference. This includes the foundation from docs/specs/M1.md that is not specific to sweeps: core types, outward-rounded Interval, primitives, graph, distance classes, the CPU interval evaluator, and the property tests that do not involve sweeps (lower bound never violated, declared classes, Booleans, offsets, ranges, interval operations, kernels, floating-point en …
> P3  GPU evaluation. Face BVH with lower-bound culling, brick cache in local frames, GPU matching the CPU reference within the bound. Report speed vs the CPU at equal bound (informational, no gate).
> P4  Upload and viewer, built as the first client of the engine API (project model, jobs with progress and cancel, picking by patch_id). Upload STEP, with STL accepted for cross-checking. Show a face/instance tree, an orbit view from GPU-extracted meshes, cross-section planes coloured by distance, click-to-probe (distance, bound, face id), an error-bound heat map, colouring by face identity, and a  …
> P5  Freeform faces. Trimmed B-spline surfaces with certified lower bounds (control-hull bounds refined to the requested tolerance), tagged LOWER BOUND until converged. Revolution and extrusion surfaces. Tests against high-resolution brute-force evaluation.
> P6  Hardening on real files. Run on all samples and report which entity types appear in my files, which are unsupported, and performance on larger assemblies (thousands of faces).
> GATE 1: after P6 STOP for my review of Phase 1.

Open in VS Code: [docs/PROJECT_BRIEF.md:59](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:59)

Groups it belongs to:

- Phase 1 pipeline: STEP reader, B-rep to field, GPU evaluation, viewer: with [[P2 B-rep to field, CPU float64 reference]], [[P3 GPU evaluation]], [[P4 upload and viewer, the first client of the engine API]]
<!-- context:end -->

## Connections
- [[Client cli (fg executable, P1)]] - `references` [EXTRACTED]
- [[GATE 0 stop after the section 9 documents; ARCHITECTURE is not approved until the user says so]] - `references` [EXTRACTED]
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - `references` [EXTRACTED]
- [[Hook P1 the importer returns diagnostics, census, units, the assembly tree and the source entity of every face]] - `references` [EXTRACTED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `references` [EXTRACTED]
- [[Module step (fgstep, P1) ISO 10303-21 parser, entity mapping, units, assembly tree]] - `references` [EXTRACTED]
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [INFERRED]
- [[P1.0 verify the public format sources and sample terms (entity table 135 entities, no mismatch)]] - `references` [EXTRACTED]
- [[P1.10 engine facade, importer registry, import as a job]] - `references` [EXTRACTED]
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - `references` [EXTRACTED]
- [[P1.12 real files (37 public files and two of the user's)]] - `references` [EXTRACTED]
- [[P1.13 fg view, a 3D edge outline beside the inspect report]] - `references` [EXTRACTED]
- [[P1.1 core additions, B-rep data model, byte sources]] - `references` [EXTRACTED]
- [[P1.2 exchange-file parser, tests first]] - `references` [EXTRACTED]
- [[P1.3 damaged-input and random-corruption tests]] - `references` [EXTRACTED]
- [[P1.4 test-file generator and the 38 generated models]] - `references` [EXTRACTED]
- [[P1.5 units and contexts]] - `references` [EXTRACTED]
- [[P1.6 geometry and topology into brepModel]] - `references` [EXTRACTED]
- [[P1.7 validation and measured tolerance]] - `references` [EXTRACTED]
- [[P1.8 assemblies]] - `references` [EXTRACTED]
- [[P1.9 census, accounting, diagnostics]] - `references` [EXTRACTED]
- [[Phase 1 STEP in, SDF engine, see it]] - `references` [EXTRACTED]
- [[Q1.4 Assemblies parts placed by transforms, then by mates]] - `references` [EXTRACTED]
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - `rationale_for` [INFERRED]
- [[Step 1 finish P1, with the edge view (fg inspect and fg view)]] - `references` [EXTRACTED]
- [[U7 a minimal command-line tool in P1 to inspect a STEP file; Python bindings from P2]] - `references` [EXTRACTED]
- [[Units millimetres internally, STEP units converted on import]] - `references` [EXTRACTED]
- [[reportsP1]] - `references` [INFERRED]
- [[specsP1]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Brief_Phases_and_Plan
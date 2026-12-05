---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "Brief, Phases and Plan"
location: "L57"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Phase 1: STEP in, SDF engine, see it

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

Open in VS Code: [docs/PROJECT_BRIEF.md:57](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:57)
<!-- context:end -->

## Connections
- [[All phases (P0 to P6, C1 to C4, M4 to M7, Q1 to Q5)]] - `references` [EXTRACTED]
- [[First deliverable upload a STEP model, convert it to a signed-distance model on the GPU, see and probe it]] - `conceptually_related_to` [EXTRACTED]
- [[GATE 1 stop after P6 for the review of Phase 1]] - `references` [EXTRACTED]
- [[P0 repo, build, test runner, benchmark harness (was M0)]] - `references` [EXTRACTED]
- [[P1 STEP reader (own, read-only)]] - `references` [EXTRACTED]
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - `references` [EXTRACTED]
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[Plan Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5)]] - `semantically_similar_to` [INFERRED]
- [[docsPROJECT_BRIEF]] - `references` [EXTRACTED]
- [[docsTASKS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Brief_Phases_and_Plan
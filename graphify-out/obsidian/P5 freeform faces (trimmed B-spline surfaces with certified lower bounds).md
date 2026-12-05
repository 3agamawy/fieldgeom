---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "Open Questions and Later Items"
location: "L63"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Open_Questions_and_Later_Items
---

# P5: freeform faces (trimmed B-spline surfaces with certified lower bounds)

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

Open in VS Code: [docs/PROJECT_BRIEF.md:63](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:63)
<!-- context:end -->

## Connections
- [[A1 one more real STEP file is wanted, a part with freeform surfaces]] - `references` [EXTRACTED]
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `references` [EXTRACTED]
- [[Closest point on an edge curve line and circle in closed form, ellipse by an interval-isolated quartic]] - `references` [EXTRACTED]
- [[Deferred until the user says go P4, P5, P6 and the Python bindings]] - `references` [EXTRACTED]
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - `conceptually_related_to` [EXTRACTED]
- [[Entity groups and their treatment read, recognized for P5, unsupported, ignored by design]] - `references` [EXTRACTED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [EXTRACTED]
- [[Freeform faces (P5) certified branch-and-bound over the parameter domain, after Snyder 1992]] - `references` [EXTRACTED]
- [[Hook P5 B-spline faces become evaluated faces]] - `references` [EXTRACTED]
- [[Krishnamurthy et al. 2009 NURBS modeling operations on the GPU]] - `conceptually_related_to` [EXTRACTED]
- [[Outline of the checks for P3 to P6 (not criteria yet)]] - `references` [EXTRACTED]
- [[Phase 1 STEP in, SDF engine, see it]] - `references` [EXTRACTED]
- [[The revolved 2D profile moves out of P2 and is built with C1 or P5, whichever comes first]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Open_Questions_and_Later_Items
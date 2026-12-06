---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L60"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# P2: B-rep to field, CPU float64 reference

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

Open in VS Code: [docs/PROJECT_BRIEF.md:60](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:60)

Groups it belongs to:

- Phase 1 pipeline: STEP reader, B-rep to field, GPU evaluation, viewer: with [[P1 STEP reader (own, read-only)]], [[P3 GPU evaluation]], [[P4 upload and viewer, the first client of the engine API]]
<!-- context:end -->

## Connections
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `conceptually_related_to` [EXTRACTED]
- [[Client bindings (Python fieldgeom, P2) nanobind wrappers over the facade]] - `references` [EXTRACTED]
- [[Evaluation API value, gradient, error_bound, patch_id and status (certified, bound-only, unknown)]] - `references` [EXTRACTED]
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - `references` [EXTRACTED]
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - `references` [EXTRACTED]
- [[Hook P2 selections are stored as lists of PatchId, not as screen state]] - `references` [EXTRACTED]
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - `references` [EXTRACTED]
- [[Interval arithmetic for bounds and culling, not sampled culling]] - `references` [EXTRACTED]
- [[Phase 1 STEP in, SDF engine, see it]] - `references` [EXTRACTED]
- [[Q1.5 Imported parts as a base feature]] - `references` [EXTRACTED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]
- [[Robust sign strategy for imported solids (pseudo-normals, winding numbers, or both)]] - `references` [EXTRACTED]
- [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]] - `conceptually_related_to` [EXTRACTED]
- [[Status early development; P1 and fg are done; the engine does not produce a field yet]] - `references` [EXTRACTED]
- [[Step 2 P2 slimmed, with slices (fg probe)]] - `references` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]
- [[What the tests must show before the face set is relied on (section 4.11)]] - `references` [INFERRED]
- [[Zhang et al. 2025 B-Rep Distance Functions (BR-DF)]] - `conceptually_related_to` [EXTRACTED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity
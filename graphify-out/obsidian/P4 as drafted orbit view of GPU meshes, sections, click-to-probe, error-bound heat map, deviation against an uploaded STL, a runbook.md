---
source_file: "docs/archive/PROJECT_BRIEF_v2_step_first_draft.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L60"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# P4 as drafted: orbit view of GPU meshes, sections, click-to-probe, error-bound heat map, deviation against an uploaded STL, a runbook

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[archivePROJECT_BRIEF_v2_step_first_draft|docs/archive/PROJECT_BRIEF_v2_step_first_draft.md]]
> PHASE 1 - STEP in, SDF engine, see it (the first deliverable)
> P0  Repo, build, test runner, benchmark harness, GPU bring-up (a kernel running, verified against the CPU).
> P1  STEP reader (own, read-only). ISO 10303-21 parsing, with geometry and topology for AP203/AP214/AP242, unit conversion to mm, assembly instance transforms, and B-rep topology (solids, shells, faces, loops, edges) with validation. Surfaces: plane, cylinder, cone, sphere, torus first. Curves: line, circle, ellipse. B-spline, revolution and extrusion entities are recognized and reported, then hand …
> P2  B-rep to field, CPU float64 reference. Exact signed distance to trimmed analytic faces, a validated sign strategy, and value, gradient, error_bound and patch_id (face and instance) on every result. Tests: closed-form distances for the primitives; bounds never violated against brute-force dense sampling of the faces; face identity correct.
> P3  GPU evaluation. Face BVH with lower-bound culling, brick cache in local frames, GPU matching the CPU reference within the bound. Report speed vs the CPU at equal bound (informational, no gate).
> P4  Upload and viewer, built as the first client of the engine API (project model, jobs with progress and cancel, picking by patch_id). Upload STEP, with STL accepted for cross-checking. Show a face/instance tree, an orbit view from GPU-extracted meshes, cross-section planes coloured by distance, click-to-probe (distance, bound, face id), an error-bound heat map, colouring by face identity, and a  …
> P5  Freeform faces. Trimmed B-spline surfaces with certified lower bounds (control-hull bounds refined to the requested tolerance), tagged LOWER BOUND until converged. Revolution and extrusion surfaces. Tests against high-resolution brute-force evaluation.
> P6  Hardening on real files. Run on all samples and report which entity types appear in my files, which are unsupported, and performance on larger assemblies (thousands of faces).
> GATE 1: after P6 STOP for my review of Phase 1.

Open in VS Code: [docs/archive/PROJECT_BRIEF_v2_step_first_draft.md:60](vscode://file/C:/Users/3agamawy/fieldgeom/docs/archive/PROJECT_BRIEF_v2_step_first_draft.md:60)
<!-- context:end -->

## Connections
- [[Deferred until the user says go P4, P5, P6 and the Python bindings]] - `conceptually_related_to` [INFERRED]
- [[P4 upload and viewer, the first client of the engine API]] - `semantically_similar_to` [INFERRED]
- [[Step 3 finish the view]] - `conceptually_related_to` [INFERRED]
- [[archivePROJECT_BRIEF_v2_step_first_draft]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Product_Readiness_and_Identity
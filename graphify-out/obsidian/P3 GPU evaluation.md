---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "GPU Plan and Thesis Check"
location: "L61"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/GPU_Plan_and_Thesis_Check
---

# P3: GPU evaluation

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

Open in VS Code: [docs/PROJECT_BRIEF.md:61](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:61)

Groups it belongs to:

- Phase 1 pipeline: STEP reader, B-rep to field, GPU evaluation, viewer: with [[P1 STEP reader (own, read-only)]], [[P2 B-rep to field, CPU float64 reference]], [[P4 upload and viewer, the first client of the engine API]]
<!-- context:end -->

## Connections
- [[B1 CUDA Toolkit install, before P3]] - `references` [EXTRACTED]
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `conceptually_related_to` [EXTRACTED]
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `conceptually_related_to` [EXTRACTED]
- [[Frisken et al. 2000 Adaptively Sampled Distance Fields]] - `conceptually_related_to` [EXTRACTED]
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - `references` [EXTRACTED]
- [[Hook P3 nothing above the backend interface knows the GPU technology; cache builds are cancellable jobs]] - `references` [EXTRACTED]
- [[Karras 2012 Maximizing Parallelism in the Construction of BVHs]] - `conceptually_related_to` [EXTRACTED]
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - `conceptually_related_to` [EXTRACTED]
- [[Module gpu (fggpu, P3) CUDA backend]] - `references` [EXTRACTED]
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - `references` [EXTRACTED]
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - `references` [EXTRACTED]
- [[Outline of the checks for P3 to P6 (not criteria yet)]] - `references` [EXTRACTED]
- [[Phase 1 STEP in, SDF engine, see it]] - `references` [EXTRACTED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `references` [EXTRACTED]
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - `references` [INFERRED]
- [[Step 4 GPU speed check at equal error bound]] - `references` [INFERRED]
- [[The CUDA Toolkit is not installed; it needs approval, asked when P3 is next]] - `references` [EXTRACTED]
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/GPU_Plan_and_Thesis_Check
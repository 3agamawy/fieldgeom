---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L62"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# P4: upload and viewer, the first client of the engine API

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

Open in VS Code: [docs/PROJECT_BRIEF.md:62](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:62)

Groups it belongs to:

- Phase 1 pipeline: STEP reader, B-rep to field, GPU evaluation, viewer: with [[P1 STEP reader (own, read-only)]], [[P2 B-rep to field, CPU float64 reference]], [[P3 GPU evaluation]]
<!-- context:end -->

## Connections
- [[B2 Node.js with npm install, before P4]] - `references` [EXTRACTED]
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - `references` [EXTRACTED]
- [[Client web (TypeScript browser UI, P4) uses the service protocol only]] - `references` [EXTRACTED]
- [[Deferred until the user says go P4, P5, P6 and the Python bindings]] - `references` [EXTRACTED]
- [[Hook P4 a versioned service protocol; picking returns PatchId and FeatureRef; the UI keeps no model state]] - `references` [EXTRACTED]
- [[Ju et al. 2002 Dual Contouring of Hermite Data]] - `conceptually_related_to` [EXTRACTED]
- [[Long-running work runs as cancellable jobs with progress]] - `references` [EXTRACTED]
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - `references` [EXTRACTED]
- [[Module mesh (fgmesh, first version in P4) feature-preserving extraction]] - `references` [EXTRACTED]
- [[Node.js and npm are not installed; needed for P4]] - `references` [EXTRACTED]
- [[Outline of the checks for P3 to P6 (not criteria yet)]] - `references` [EXTRACTED]
- [[P4 as drafted orbit view of GPU meshes, sections, click-to-probe, error-bound heat map, deviation against an uploaded STL, a runbook]] - `semantically_similar_to` [INFERRED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [EXTRACTED]
- [[Phase 1 STEP in, SDF engine, see it]] - `references` [EXTRACTED]
- [[Platform a web application; the service runs locally in Phase 1]] - `conceptually_related_to` [INFERRED]
- [[Project model Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors]] - `references` [EXTRACTED]
- [[Q5.3 Deviation reports]] - `references` [EXTRACTED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]
- [[STL is the second importer (P4) a triangle mesh is a face set of planar faces]] - `references` [EXTRACTED]
- [[Service interface (section 12.6) versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash]] - `references` [INFERRED]
- [[Stable, versioned engine API (C++, Python, service interface)]] - `references` [EXTRACTED]
- [[T11 web stack for P4 a C++ service with cpp-httplib and nlohmannjson, server-sent events, TypeScript with React, three.js and Vite]] - `references` [EXTRACTED]
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - `conceptually_related_to` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity
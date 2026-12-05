---
source_file: "docs/archive/PROJECT_BRIEF_v2_step_first_draft.md"
type: "document"
community: "Brief, Phases and Plan"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# archive/PROJECT_BRIEF_v2_step_first_draft.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/archive/PROJECT_BRIEF_v2_step_first_draft.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/archive/PROJECT_BRIEF_v2_step_first_draft.md) · 154 lines

Recent commits:

- 2026-12-03 · `ce9bb12` · Adopt project brief v2 (STEP first) and archive the earlier versions

### Full text

You are starting a large, long-running software project with me, and I will not be watching closely. Work autonomously through sections 0, 9 and 10 below, keep a visible task list, and stop at the gates in section 9. Do not ask permission for anything this brief already authorizes.

0. FIRST ACTIONS (in order)
a. If this folder is not a git repo, run git init. Create .gitignore with build outputs, caches, docs/refs/*.pdf and samples/ (reference PDFs and my sample files stay local only).
b. Save this entire brief verbatim to docs/PROJECT_BRIEF.md. Create a short CLAUDE.md that points to it and restates the decisions (section 2) and working agreements (section 8).
c. Write docs/ENVIRONMENT.md: OS, compilers, CMake, Python, Node (for the UI), git, GPU model and driver (nvidia-smi), nvcc/CUDA, compute capability, RAM, VRAM. Report what is missing. Do not install anything large without asking. If there is no CUDA-capable GPU, say so and propose an alternative backend. Keep all GPU code behind an interface either way.
d. Look in samples/step/ for my STEP files. If it is empty, say so in your summary and proceed with hand-written test STEP files. Ask me for three real files: a prismatic part, a part with fillets and chamfers, and a part with freeform surfaces.
e. Gather and read the reference documents (section 10), Phase 1 reading first. They inform the architecture.

1. WHAT WE ARE BUILDING
A GPU-native, field-based geometry engine and, ultimately, a full CAD/CAM product built on it: a C++20 library with a GPU backend, Python bindings, a CLI, a benchmark harness, and an app. Geometry is represented as analytic/procedural signed distance fields, with a sparse adaptive structure as a derived cache. One kernel serves CAD, CAM, CNC and CMM: the same field graph that defines a design is what gets machined, simulated and measured. Every result carries a certified error bound.
The END GOAL is a CAD/CAM product for customers: design, toolpaths, simulation, drawings, inspection, and G-code for our own controllers. It is built last (Phase 4), but every earlier decision must keep it possible, and nothing in Phases 1 to 3 may have to be thrown away or redesigned for it.
The FIRST DELIVERABLE (Phase 1) is: I upload a STEP model into a local app, the engine processes it into its 3D signed-distance representation on the GPU, and I can see and probe the result and check that it is correct. Cutting and machining simulation start in Phase 2, after I approve Phase 1. The Phase 1 app is the first client of the product-grade engine API, not a throwaway.

2. DECISIONS ALREADY MADE
- Source of truth: analytic composite fields. ADF/bricks are a cache.
- 3D-native. No 2D slicing.
- STEP reading is our own and read-only: we parse STEP and convert it to fields. We do not build a B-rep modeling kernel (no B-rep Booleans, fillets or healing). Do not use OpenCascade or another B-rep kernel. If you conclude our own reader cannot reach the goal, stop and ask me before using any external reader.
- One model for all uses: the field graph IS the design model. It must be parametric (named parameters), editable, serializable (deterministic, versioned format) and diffable.
- Product-ready from day one. The engine and the app are separate: the engine exposes a stable, versioned API (C++, Python and a service interface), and every UI, including the Phase 1 viewer, is a client of it. Long-running work runs as cancellable jobs with progress reporting, and the engine never blocks the UI. Edits are commands on the field graph (undo/redo, history). Picking and selection use persistent identity (patch_id). Importers and exporters are plugins behind interfaces. Design the project model now and implement only what each phase needs: Project > Parts and assemblies > Stock > Setups (work coordinate system, fixture) > Tools > Operations > Toolpaths (controller-neutral internal format) > Post-processors (one per target controller).
- Every result carries an error bound. Use interval arithmetic for bounds and culling, not sampled culling.
- Persistent identity from day one: each surface patch maps back to the face (and assembly instance) that created it, later also the feature or tool move. Identity survives edits.
- CPU reference implementation first, in float64. The GPU must match it within the stated bound.
- Local coordinate frame per brick for FP32 precision on the GPU.
- Sign convention: NEGATIVE inside (union = min). State it at the top of every API file. Several reference papers use positive inside, so watch for it.
- Units: millimetres internally. Convert STEP units on import. Deterministic, seeded, no hidden global state.

3. TECHNICAL REQUIREMENTS
- Field graph nodes: primitives (plane, sphere, box, cylinder, capsule, cone, torus), rigid transforms, Booleans (min/max), offsets, a revolved 2D profile for tools, and imported B-rep face sets (trimmed analytic faces first, trimmed B-spline faces later).
- Every node declares its output as EXACT distance, LOWER BOUND, or UNKNOWN, and composition tracks this. Min/max composition gives an exact zero surface but only bounds elsewhere. The inexact regions are at convex creases. Smooth blends and warps break the distance property and their nodes must say so.
- Evaluation API: batch value, gradient and box-interval evaluation. Each result returns value, gradient, error_bound, patch_id and a status in {certified, bound-only, unknown}.
- Imported geometry: exact closest point on trimmed analytic faces (plane, cylinder, cone, sphere, torus). A robust sign strategy that you propose and validate (edge and vertex pseudo-normals, winding numbers, or both). Assemblies are a union of instance fields, each keeping its identity. Report unsupported or malformed STEP entities clearly in the API and UI. Never fail silently.
- Spatial cache behind an interface: start with a uniform octree or hash grid. Culling by interval evaluation (lower bounds on distance to face bounding volumes, per-region expression simplification). A face BVH for imported parts.
- Tool sweeps (Phase 2) behind an interface: tool as a revolved profile, linear moves first, then general motion. Stock = base shape minus the union of swept tools, with provenance and the first-cut move index per cell.
- Queries: closest point, ray/sphere cast, tool-stock engagement volume, collision, distance/thickness/clearance checks.
- CAD-facing requirements (design the interfaces now, implement in Phase 3): parametric graph editing, 2D sketch profiles, blends, shell, patterns, mass properties with bounds, feature-preserving mesh extraction for display and STL export.
- CAM-facing requirements (design the interfaces now, implement in Phases 2 to 4): controller-neutral toolpath format, post-processor interface (one per controller), machine model interface (kinematics, envelope, collision), simulating the emitted G-code, tool library.
- Tooling: CMake, a unit-test framework you propose, clang-format, nanobind or pybind11 for Python (propose one), and a UI approach you propose with the Phase 4 product in mind (desktop, web or both; local or remote GPU). Local service plus browser UI is my default. Confirm or counter-propose in ARCHITECTURE.md.

4. LITERATURE CONTEXT (numbers are as reported by the sources. Verify against the PDFs and correct docs if they differ)
- Sullivan 2012 (composite ADF NC milling): analytic fields reached cusp accuracy near float precision on a single CPU core. Its sampled culling (25 rays) differed from a 625-ray reference by up to 2 um, hence guaranteed culling here.
- Hasegawa 2018: Booleans were about 1.4% of runtime; about 56% went to distance sampling.
- GPU voxel machining simulation already exists. Schnös et al. 2021 report 18-25x over their own CPU voxel code on roughing. Kurfess/Saldana GPU voxel CAM uses 5-axis accessibility maps. Our differentiator must be analytic fields + certified bounds + provenance, not "GPU" alone.
- Keeter's MPR (2020) shows the proven GPU pattern: interval arithmetic over a spatial hierarchy with a simplified expression per region. It needs only C0 continuity and does not address distance exactness.
- Hard min/max gives exact zero sets, not distances. A 2026 single-author preprint (arXiv 2610.39650, framed around implicit CAD) proposes per-query certificates that return Unknown. It proves hard union only. Treat it as an idea source, not an authority.
- B-rep to field: BR-DF (arXiv 2511.14870) is approximate and ML-focused. The winding-number paper for trimmed NURBS (arXiv 2605.19200) addresses inside/outside on curved B-reps. Neither gives us certified distance, so exact distance to trimmed analytic faces is our own work.
- Field-based modeling already exists in CAD-adjacent tools (libfive, nTop). Before claiming a differentiator on the CAD side, check what they do for error bounds and persistent identity.
- R-functions (Shapiro) are a route to smoother Boolean composition with guaranteed differential properties. Evaluate them for blends in Phase 3.
- Constant-engagement toolpaths are demonstrated in 2D/2.5D only (Ibaraki group, Jacso 2019). In the sources found, volumetric field-based subtractive toolpaths are not established, so that is the riskiest Phase 3 item.
- PARC (Behandish et al.) is the baseline for feature-free planning: C-space accessibility via FFT convolution on voxels, A*/IDA* over Boolean plans.
- No distance-field CMM prior work was found. The CMM design rests on engineering reasoning.

5. PLAN (confirm pass criteria with me before each item starts)

PHASE 1 - STEP in, SDF engine, see it (the first deliverable)
P0  Repo, build, test runner, benchmark harness, GPU bring-up (a kernel running, verified against the CPU).
P1  STEP reader (own, read-only). ISO 10303-21 parsing, with geometry and topology for AP203/AP214/AP242, unit conversion to mm, assembly instance transforms, and B-rep topology (solids, shells, faces, loops, edges) with validation. Surfaces: plane, cylinder, cone, sphere, torus first. Curves: line, circle, ellipse. B-spline, revolution and extrusion entities are recognized and reported, then handled in P5. Tests: hand-written STEP for box, cylinder, sphere, torus and a bracket of known geometry, plus samples/step/ files when present; topology checks (closed shells, Euler characteristic).
P2  B-rep to field, CPU float64 reference. Exact signed distance to trimmed analytic faces, a validated sign strategy, and value, gradient, error_bound and patch_id (face and instance) on every result. Tests: closed-form distances for the primitives; bounds never violated against brute-force dense sampling of the faces; face identity correct.
P3  GPU evaluation. Face BVH with lower-bound culling, brick cache in local frames, GPU matching the CPU reference within the bound. Report speed vs the CPU at equal bound (informational, no gate).
P4  Upload and viewer, built as the first client of the engine API (project model, jobs with progress and cancel, picking by patch_id). Upload STEP, with STL accepted for cross-checking. Show a face/instance tree, an orbit view from GPU-extracted meshes, cross-section planes coloured by distance, click-to-probe (distance, bound, face id), an error-bound heat map, colouring by face identity, and a deviation map between the STEP-derived field and an uploaded STL of the same part. List unsupported entities in the UI. Write docs/RUNBOOK.md: how to start the app and what to try. Pass: I upload my STEP and can verify the geometry visually and numerically.
P5  Freeform faces. Trimmed B-spline surfaces with certified lower bounds (control-hull bounds refined to the requested tolerance), tagged LOWER BOUND until converged. Revolution and extrusion surfaces. Tests against high-resolution brute-force evaluation.
P6  Hardening on real files. Run on all samples and report which entity types appear in my files, which are unsupported, and performance on larger assemblies (thousands of faces).
GATE 1: after P6 STOP for my review of Phase 1.

PHASE 2 - cuts (starts only after I approve Phase 1)
C1  Closed-form cusp test: 4 mm ball-end tool (R = 2 mm), 100 um pass spacing, parallel linear passes on a cube. Expected cusp height R - sqrt(R^2 - (s/2)^2) = 0.6251 um. Pass: measured value within the reported bound, and the bound is at most 50 nm (propose tighter if achievable). Plus the lower-bound property test against brute-force distances.
C2  Guaranteed interval culling for tool sweeps. Pass: results with culling identical to without on randomized scenes. Synthetic workload of at least 500,000 cutter locations with time and memory reported.
C3  Cut playback, 3-axis and 3+2. Tool from a revolved profile (ball, flat, bull), stock, toolpath from the controller-neutral internal format (JSON or CSV) plus a reader for G0-G3 absolute-coordinate G-code only. Inverted-trajectory sweep behind the sweep interface. Timeline scrubbing, remaining stock vs the uploaded part as a deviation colour map, gouge and collision flags, engagement, and click-a-surface-point to see which move cut it. Validate small cases against a brute-force reference.
C4  Simple toolpath generators on the field: drop-cutter raster finishing and Z-level roughing (3-axis), viewable in C3.
GATE G1 (after C4): thesis check. GPU engine with certified bounds vs the CPU reference at equal error, a simple GPU voxel/dexel baseline at equal accuracy, and a NanoVDB vs hash-grid comparison. If the GPU engine is not roughly 10x faster than the CPU reference at equal error, stop and report. Also report where it stands against the voxel baseline.

PHASE 3 - deeper engine, in this order
M4  Continuous 5-axis swept volumes with alternative sweep methods (SVSDF, spacetime continuation, conservative depth-buffer), validated at high resolution.
M5  Curve tracing as field intersection and 3D constant engagement (research risk).
M6  Accessibility and sequencing vs the PARC baseline.
M7  CAD modeling layer: parametric editing, sketches, blends, shell, patterns, mass properties, feature-preserving meshing.

PHASE 4 - the CAD/CAM product (built last. Plan only until I approve docs/PRODUCT_ROADMAP.md, updated after Phase 3)
Q1  CAD application: sketcher, feature tree, parametric editing, assemblies.
Q2  CAM application: setups and work coordinate systems, stock, tool library, operations (roughing, finishing, 3+2, continuous 5-axis), simulation view, machine models and machine/fixture collision.
Q3  Output: post-processors and G-code for our own controllers (first test target: Mazak ISO on a VARIAXIS 630-5X with an M640M), simulating the emitted G-code.
Q4  Drawings and import: 2D drawing generation (views, sections, dimensions) and DWG/DXF/PDF import.
Q5  CMM: inspection planning, probe paths, deviation reports.
Phase 4 items are not started earlier. The earlier phases only have to keep them possible through the interfaces in sections 2 and 3.

6. OUT OF SCOPE UNTIL THEIR PHASE
Cutting, toolpaths and machining simulation (Phase 2). Everything in Phase 4. Not planned at all: STEP export, B-rep modeling operations, a B-rep kernel, force and wear physics, error compensation, controller firmware.

7. LEGAL / LICENSING
Do not let legal or patent concerns steer design. If you notice one, tell me in one line in chat, keep working, and keep it out of the repo, commits and docs. Keep the spatial structure and swept-volume method behind interfaces so they are cheap to change. Ask me first before copying third-party code or documents, or relying on a dependency whose license would constrain us. This will ship as a product, so prefer permissively licensed dependencies and flag any copyleft one before adding it. Pre-approved exception: downloading the reference papers listed in section 10 into docs/refs/ for private reading. The ISO STEP standards are paywalled: do not copy their text. Use public documentation, public EXPRESS schemas where available, and sample files, and list in docs/OPEN_QUESTIONS.md anything you needed but could not get. Verify the license of any sample STEP files before using them, and keep them out of git unless clearly redistributable.

8. WORKING AGREEMENTS
- Plan first. Ask me about any fork that is expensive to undo.
- Tests before implementation. Every accuracy or speed claim comes from a test or benchmark you ran, with the numbers shown.
- Never state a number you did not measure. Say what you could not verify.
- Keep docs/DECISIONS.md (engineering rationale) and docs/OPEN_QUESTIONS.md current.
- Small commits, one concern each.

9. DELIVERABLES AND GATES
First session, in order:
1. docs/ENVIRONMENT.md.
2. docs/refs/READING_LIST.md and the downloaded PDFs (section 10).
3. docs/ARCHITECTURE.md: module boundaries and interface sketches for the field graph, B-rep face nodes, evaluation API, cache, queries, jobs, commands and the app. Include a "Product readiness (CAD and CAM)" section showing how the project model, parametric editing, undo, serialization, persistent identity and picking, mass properties, mesh extraction, toolpath format, post-processors, machine models and drawing generation fit the same core without redesign later.
4. docs/PRODUCT_ROADMAP.md: your proposed breakdown of Phase 4, and the hooks Phases 1 to 3 must include so Phase 4 is cheap. Interfaces and data-model sketches only. Do not build Phase 4 features early.
5. P0 to P2 specifications and a test plan.
6. Your tooling choices and why, in docs/DECISIONS.md.
7. docs/OPEN_QUESTIONS.md: what you need answered before P3. Include these questions for me: should the CAD user model be parametric feature history, programmatic/API-first, or both? Should the product be desktop, web, or both, and where does the GPU run?
Then build P0 only, commit it, and STOP (GATE 0).
After I approve ARCHITECTURE.md, work through P1 to P6 in order without waiting between items. Stop only when a pass criterion fails, when a decision is expensive to undo, and at GATE 1. Each stop ends with a summary of at most 15 lines: what exists, what the reading changed, and your questions. Phase 2 begins only after I approve Phase 1.

10. REFERENCE DOCUMENTS (find, download, read)
Inventory docs/refs/ first. I may already have placed papers there (Frisken 2000 and 2006 on adaptively sampled distance fields, Sullivan 2012, Hasegawa 2018, Kabaldin 2020, Karakoç et al. JMMP 2024). Do not re-download those.
Download rules: use only the links below, or legitimate open copies you find (arXiv, publisher open access, author or institution pages). Do not bypass paywalls or use shadow libraries. If a document cannot be retrieved, add it to docs/refs/MISSING.md with the reason and keep going. If a link is dead, search for the paper by title.
Name files Author-Year-ShortTitle.pdf. Never copy text or figures from them into code or docs. In docs/refs/READING_LIST.md give each entry: title, venue/year, link, phase it matters for, status (read, skimmed or not read), a one-line summary in your own words, what it means for our design, and what you verified or contradicted from section 4.
Read the Phase 1 list fully now. Download the rest, but skim them only when their phase begins. You may add up to 15 more papers you find yourself, marked "added by Claude". Search specifically for: closest point and distance to trimmed NURBS and analytic surfaces; signed distance from B-reps (pseudo-normals, winding numbers); GPU BVH distance queries; STEP/B-rep robustness issues; implicit/field-based CAD (blends, feature-preserving meshing, mass properties of implicit solids); and architectures of existing CAD/CAM products (undo/command models, parametric dependency graphs, job systems).

Phase 1 reading:
- Keeter, Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces, SIGGRAPH 2020: https://www.mattkeeter.com/research/mpr/keeter_mpr20.pdf
- Pei, Witnessed Boolean Contracts, arXiv 2610.39650: https://arxiv.org/pdf/2610.39650
- Spainhour, Whitlock, Weiss, Spatially Accelerated Winding Numbers for Curved Geometry, arXiv 2605.19200: https://arxiv.org/pdf/2605.19200
- Zhang et al., B-Rep Distance Functions (BR-DF), arXiv 2511.14870: https://arxiv.org/pdf/2511.14870
- Snyder, Interval Analysis for Computer Graphics, SIGGRAPH 1992: https://microsoft.com/en-us/research/wp-content/uploads/2017/01/snyder0_siggraph92.pdf
- Galin et al., Segment Tracing Using Local Lipschitz Bounds, 2020: https://diglib7.eg.org/bitstream/handle/10.1111/cgf13951/v39i2pp545-554.pdf
- Shapiro, Semi-analytic geometry with R-functions, Acta Numerica 2007, and the R-function notes at https://ftp1.cs.wisc.edu/pub/users/prem/rfuns.pdf (verify what this file actually is)
- Sifakis et al., Dynamic GPU Sparse Grids and Voxel-sequential Processing in NanoVDB, arXiv 2611.08665: https://arxiv.org/pdf/2611.08665
- NanoVDB (2021): https://research.nvidia.com/labs/prl/nanovdb/nanovdb2021.pdf

Phase 2 reading:
- Sullivan et al. 2012, MERL TR2012-025: https://merl.com/publications/docs/TR2012-025.pdf (if not already local)
- Schnös et al., GPU accelerated voxel-based machining simulation, IJAMT 115, 2021: https://link.springer.com/article/10.1007/s00170-021-07001-w
- Wang et al., Implicit Swept Volume SDF, ACM TOG 43(4), 2024: https://arxiv.org/pdf/2405.00362
- Sellán, Aigerman, Jacobson, Swept Volumes via Spacetime Numerical Continuation, SIGGRAPH 2021: https://www.dgp.toronto.edu/projects/swept-volumes/swept-volumes.pdf
- Wang et al. 2025, Swept Volume Computation with Enhanced Geometric Detail Preservation, arXiv 2509.09325: https://arxiv.org/pdf/2509.09325
- von Dziegielewski, Erbes, Schömer, Conservative Swept Volume Boundary Approximation: https://www.staff.uni-mainz.de/schoemer/publications/SPM10.pdf
- Peternell, Pottmann, Steiner, Zhao, Swept Volumes, CAD&A 2005: https://webapps.math.uci.edu/~zhao/publication/mypapers/pdf/swept_volume.pdf
- Abdel-Malek et al., Swept volumes: foundation, perspectives, and applications, 2006: https://user.engineering.uiowa.edu/~amalek/papers/swept-volume-review.pdf
- Kurfess et al., Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies (2018): https://par.nsf.gov//servlets/purl/10064948
- Kurfess et al., Converting Multi-Axis Machine Tools into Subtractive 3D Printers: https://cps-vo.org/sites/cps-vo.org/files/cpsvo_file_nodes/Converting_Multi-Axis_Machine_Tools_into_Subtractive_3D_Printers_by_using_Intelligent_Discrete_Geometry_Data_Structures.pdf
- Miers et al., Voxel-Based Modeling of Transient Material Removal in Machining: https://par.nsf.gov/servlets/purl/10327432
- Van Hook, Real-time shaded NC milling display, SIGGRAPH 1986 (ACM DOI 10.1145/15886.15887, likely paywalled)

Phase 3 reading:
- Behandish, Nelaturi, de Kleer, Automated Process Planning for Hybrid Manufacturing, arXiv 1805.07035: https://arxiv.org/pdf/1805.07035
- Harabin and Behandish, Hybrid Manufacturing Process Planning for Arbitrary Part and Tool Shapes, arXiv 2205.11805: https://arxiv.org/pdf/2205.11805
- Behandish et al., Automated Process Planning for Turning: A Feature-Free Approach, arXiv 1905.09434: https://arxiv.org/pdf/1905.09434
- Harabin, Mirzendehdel, Behandish, Deep Neural Implicit Representation of Accessibility, arXiv 2409.02115: https://arxiv.org/pdf/2409.02115
- Jacso, Matyasi, Szalay, The fast constant engagement offsetting method, IJAMT 103, 2019: https://link.springer.com/article/10.1007/s00170-019-03834-8
- Ibaraki et al., Constant Engagement Tool Path Generation for Two-dimensional End Milling: https://mecdes.hiroshima-u.ac.jp/~ibaraki.h0523/pubs/papers/jusfa04_ibaraki.pdf
- Dutta et al., Implicit Neural Field-Based Process Planning for Multi-Axis Manufacturing, arXiv 2511.17578: https://arxiv.org/pdf/2511.17578
- Qu et al., INF-3DP, arXiv 2509.05345: https://arxiv.org/pdf/2509.05345
- Shen et al., Topology-Preserving Scalar Field Optimization for Spiral Toolpaths, arXiv 2512.22502: https://arxiv.org/pdf/2512.22502
- Liu et al., Optimal Path Planning for Automated Dimensional Inspection of Free-Form Surfaces, arXiv 2005.07823: https://arxiv.org/pdf/2005.07823
- Bank and Bugdayci, FusionCut, arXiv 2603.03504: https://arxiv.org/pdf/2603.03504
- Chen et al., review of machining process route planning, Frontiers in Mechanical Engineering, July 2026: https://www.frontiersin.org/journals/mechanical-engineering/articles/10.3389/fmech.2026.1842661/full

Groups it belongs to:

- The brief's lineage: version 1, the step-first draft, version 2: with [[archivePROJECT_BRIEF_v1]], [[docsPROJECT_BRIEF]]
<!-- context:end -->

## Connections
- [[Ask the user for three real files prismatic, with fillets and chamfers, with freeform surfaces]] - `references` [EXTRACTED]
- [[CLAUDE]] - `references` [INFERRED]
- [[Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE]] - `references` [EXTRACTED]
- [[P4 as drafted orbit view of GPU meshes, sections, click-to-probe, error-bound heat map, deviation against an uploaded STL, a runbook]] - `references` [EXTRACTED]
- [[Plan Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5)]] - `references` [EXTRACTED]
- [[Reading split by phase Phase 1 papers read now, the rest when their phase begins]] - `references` [EXTRACTED]
- [[Step-first draft Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it]] - `references` [EXTRACTED]
- [[archivePROJECT_BRIEF_v1]] - `conceptually_related_to` [INFERRED]

#graphify/document #graphify/EXTRACTED #community/Brief_Phases_and_Plan
---
source_file: "docs/PROJECT_BRIEF.md"
type: "document"
community: "Community 84"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# docs/PROJECT_BRIEF.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/PROJECT_BRIEF.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md) · 155 lines

Recent commits:

- 2026-12-10 · `98917dd85` · docs: STEP export and cutting force planned, first part of the Python layer moved to Phase 1
- 2026-12-10 · `f8f420666` · docs: one roadmap of phases and steps, new sources in the one list
- 2026-12-10 · `af03dae94` · docs: engineering roadmap of 22 items, where fieldgeom sits, references
- 2026-12-03 · `ce9bb12c7` · Adopt project brief v2 (STEP first) and archive the earlier versions
- 2026-12-03 · `a54bf796f` · Add project brief, CLAUDE.md and task list

### Full text

You are continuing a large, long-running software project with me, and I will not be watching closely. This brief supersedes the earlier one. Work autonomously through sections 0 and 9, keep a visible task list, and stop at GATE 0. Do not ask permission for anything this brief already authorizes.

0. STATE AND FIRST ACTIONS
Current state, as I read it from your docs and commits: the repository at C:\Users\3agamawy\fieldgeom exists with M0 built and passing on MSVC and clang-cl, the environment survey, the reading list with the downloaded PDFs, the architecture proposal, the M1 spec, the test plan, DECISIONS.md and OPEN_QUESTIONS.md. All of that is kept. Delete nothing. Decisions in docs/DECISIONS.md stand unless this brief contradicts them.
a. docs/PROJECT_BRIEF.md already holds this brief, and docs/archive/ already holds the earlier versions: PROJECT_BRIEF_v1.md is the previous brief (do not overwrite it) and PROJECT_BRIEF_v2_step_first_draft.md is a superseded draft. I placed them there. If docs/PROJECT_BRIEF.md differs from the text I pasted into chat, save the pasted text over it. Update CLAUDE.md to point to it and restate sections 2 and 8. Commit (the PDFs in docs/refs/ stay untracked).
b. Update docs/ENVIRONMENT.md: add whether Node and npm are installed (needed for the browser UI). Do not install anything. CUDA stays uninstalled until I approve it (section 10).
c. Make sure .gitignore covers docs/refs/*.pdf and samples/. Look in samples/step/ for my STEP files. If it is empty, say so in your summary and proceed with hand-written test STEP files. Ask me for three real files: a prismatic part, a part with fillets and chamfers, and a part with freeform surfaces.
d. Do the reading in section 11.
e. Revise the documents listed in section 9, then STOP at GATE 0.

1. WHAT WE ARE BUILDING
A GPU-native, field-based geometry engine and, ultimately, a full CAD/CAM product built on it: a C++20 library with a GPU backend, Python bindings, a CLI, a benchmark harness, and an app. Geometry is represented as analytic/procedural signed distance fields, with a sparse adaptive structure as a derived cache. One kernel serves CAD, CAM, CNC and CMM: the same field graph that defines a design is what gets machined, simulated and measured. Every result carries a certified error bound.
The END GOAL is a CAD/CAM product for customers: design, toolpaths, simulation, drawings, inspection, and G-code for our own controllers. It is built last (Phase 4), but every earlier decision must keep it possible, and nothing in Phases 1 to 3 may have to be thrown away or redesigned for it.
The FIRST DELIVERABLE (Phase 1): I upload a STEP model in the browser UI (the service runs locally in Phase 1), the engine processes it into its 3D signed-distance representation on the GPU, and I can see and probe the result and check that it is correct. Cutting and machining simulation start in Phase 2, after I approve Phase 1. The Phase 1 app is the first client of the product-grade engine API, not a throwaway.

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
- Platform: the product is a web application: a browser UI that is a client of the engine's versioned service interface. In Phase 1 the service runs locally on my machine and uses its GPU. Where the GPU runs for customers (their own machine or a hosted GPU server) is not decided: keep the engine independent of that choice so either works, and lay out the options in ARCHITECTURE.md.

3. TECHNICAL REQUIREMENTS
- Field graph nodes: primitives (plane, sphere, box, cylinder, capsule, cone, torus), rigid transforms, Booleans (min/max), offsets, a revolved 2D profile for tools, and imported B-rep face sets (trimmed analytic faces first, trimmed B-spline faces later).
- Every node declares its output as EXACT distance, LOWER BOUND, or UNKNOWN, per side, and composition tracks this. Min/max composition gives an exact zero surface but only bounds elsewhere. The inexact regions are at convex creases. Smooth blends and warps break the distance property and their nodes must say so.
- Evaluation API: batch value, gradient and box-interval evaluation. Each result returns value, gradient, error_bound, patch_id and a status in {certified, bound-only, unknown}.
- Imported geometry: a B-rep face-set leaf kind with its own face BVH, exact closest point on trimmed analytic faces (plane, cylinder, cone, sphere, torus), and a robust sign strategy that you propose and validate (edge and vertex pseudo-normals, winding numbers, or both). It must support the same leaf interface as primitives (value, range, gradient, closest point, face id) so culling and the witness check still work. Assemblies are a union of instance fields, each keeping its identity. Report unsupported or malformed STEP entities clearly in the API and UI. Never fail silently.
- Spatial cache behind an interface: start with a uniform octree or hash grid. Culling by interval evaluation (lower bounds on distance to face bounding volumes, per-region expression simplification).
- Tool sweeps (Phase 2) behind an interface: tool as a revolved profile, linear moves first, then general motion. Stock = base shape minus the union of swept tools, with provenance and the first-cut move index per cell.
- Queries: closest point, ray/sphere cast, tool-stock engagement volume, collision, distance/thickness/clearance checks.
- CAD-facing requirements (design the interfaces now, implement in Phase 3): parametric graph editing, 2D sketch profiles, blends, shell, patterns, mass properties with bounds, feature-preserving mesh extraction for display and STL export.
- CAM-facing requirements (design the interfaces now, implement in Phases 2 to 4): controller-neutral toolpath format, post-processor interface (one per controller), machine model interface (kinematics, envelope, collision), simulating the emitted G-code, tool library.
- Tooling: as in docs/DECISIONS.md (CMake presets, Ninja, MSVC primary and clang-cl second, GoogleTest, nanobind, in-house property tests and benchmark harness). The product is a web application (decided). Propose the web stack in ARCHITECTURE.md with the Phase 4 CAD/CAM product in mind: 3D rendering in the browser, moving large models and meshes, jobs and progress over the network, and where customer CAD files are stored and who can see them. Flag the license of every UI dependency (section 7).

4. LITERATURE CONTEXT (as verified against the papers where noted)
- Sullivan 2012 (composite ADF NC milling): analytic fields reached cusp accuracy near float precision on a single CPU core (about 4 nm, read from a rendered depth buffer). Its sampled culling (25 rays) differed from a 625-ray reference by up to 2 um, hence guaranteed culling here.
- Hasegawa 2018 (IJCIM, "Interactive CNC simulation using distance fields"): Boolean operations about 1.4% of runtime. Swept-volume creation is 59.8% of runtime and 94% of that is distance sampling, so about 56% of the total on distance sampling (derived, not quoted).
- GPU voxel machining simulation already exists. Schnös et al. 2021 report about 25x (big tool) and 18x (small tool) over their sequential CPU voxel code on a roughing part, on a Tesla V100. On a laptop GPU the same case was about 1.8x, and the V100 was slower than the CPU on one small part (0.66x). Kurfess/Saldana GPU voxel CAM uses 5-axis accessibility maps. Our differentiator must be analytic fields + certified bounds + provenance, not "GPU" alone.
- Keeter's MPR (2020) shows the proven GPU pattern: interval arithmetic over a spatial hierarchy with a simplified expression per region. It needs only C0 continuity and does not address distance exactness.
- Hard min/max gives exact zero sets, not distances. A 2026 single-author preprint (arXiv 2610.39650, framed around implicit CAD) proposes per-query certificates that return Unknown. It proves hard union only. Treat it as an idea source, not an authority.
- B-rep to field: BR-DF (arXiv 2511.14870) is approximate and ML-focused. The winding-number paper for trimmed NURBS (arXiv 2605.19200) addresses inside/outside on curved B-reps. Neither gives us certified distance, so exact distance to trimmed analytic faces is our own work.
- Field-based modeling already exists in CAD-adjacent tools (libfive, nTop). Before claiming a differentiator on the CAD side, review libfive's source and nTop's documentation, specifically what they do for error bounds and persistent identity, at the latest before M7.
- R-functions (Shapiro) are a route to smoother Boolean composition with guaranteed differential properties. Evaluate them for blends in Phase 3.
- Constant-engagement toolpaths are demonstrated in 2D/2.5D only (Ibaraki group, Jacso 2019). Dutta 2025 shows sampled, unguaranteed field-based 5-axis roughing layers. Volumetric toolpaths with certified bounds or engagement control are not established in the sources found, so that is the riskiest Phase 3 item.
- PARC (Behandish et al.) is the baseline for feature-free planning: C-space accessibility via FFT convolution on voxels, A* in the 2018 paper and IDA* in Harabin and Behandish 2022.
- No distance-field CMM prior work was found in the listed papers. No further search has been done. The CMM design rests on engineering reasoning.

5. PLAN (confirm pass criteria with me before each item starts)

PHASE 1 - STEP in, SDF engine, see it (the first deliverable)
P0  Repo, build, test runner, benchmark harness. DONE (this was M0). GPU bring-up (a CUDA kernel running, verified against the CPU) happens at the start of P3, after I approve the CUDA install.
P1  STEP reader (own, read-only). ISO 10303-21 parsing, with geometry and topology for AP203/AP214/AP242, unit conversion to mm, assembly instance transforms, and B-rep topology (solids, shells, faces, loops, edges) with validation. Surfaces: plane, cylinder, cone, sphere, torus first. Curves: line, circle, ellipse. B-spline, revolution and extrusion entities are recognized and reported, then handled in P5. Tests: hand-written STEP for box, cylinder, sphere, torus and a bracket of known geometry, plus samples/step/ files when present; topology checks (closed shells, Euler characteristic).
P2  B-rep to field, CPU float64 reference. This includes the foundation from docs/specs/M1.md that is not specific to sweeps: core types, outward-rounded Interval, primitives, graph, distance classes, the CPU interval evaluator, and the property tests that do not involve sweeps (lower bound never violated, declared classes, Booleans, offsets, ranges, interval operations, kernels, floating-point environment, determinism). Then the B-rep face-set leaf: exact signed distance to trimmed analytic faces, a validated sign strategy, and value, gradient, error_bound and patch_id (face and instance) on every result. Tests: closed-form distances for the primitives; bounds never violated against brute-force dense sampling of the faces; face identity correct.
P3  GPU evaluation. Face BVH with lower-bound culling, brick cache in local frames, GPU matching the CPU reference within the bound. Report speed vs the CPU at equal bound (informational, no gate).
P4  Upload and viewer, built as the first client of the engine API (project model, jobs with progress and cancel, picking by patch_id). Upload STEP, with STL accepted for cross-checking. Show a face/instance tree, an orbit view from GPU-extracted meshes, cross-section planes coloured by distance, click-to-probe (distance, bound, face id), an error-bound heat map, colouring by face identity, and a deviation map between the STEP-derived field and an uploaded STL of the same part. List unsupported entities in the UI. Write docs/RUNBOOK.md: how to start the app and what to try. Pass: I upload my STEP and can verify the geometry visually and numerically.
P5  Freeform faces. Trimmed B-spline surfaces with certified lower bounds (control-hull bounds refined to the requested tolerance), tagged LOWER BOUND until converged. Revolution and extrusion surfaces. Tests against high-resolution brute-force evaluation.
P6  Hardening on real files. Run on all samples and report which entity types appear in my files, which are unsupported, and performance on larger assemblies (thousands of faces).
GATE 1: after P6 STOP for my review of Phase 1.

PHASE 2 - cuts (starts only after I approve Phase 1)
C1  The M1 cusp test and the sweep-specific M1 tests, exactly as in docs/specs/M1.md (rename it docs/specs/C1.md), with its proposed criteria (1 nm half-width target for the CPU reference, 50 nm kept for the FP32 GPU path, bit-identical results between MSVC and clang-cl), to be explained in plain language and confirmed with me before C1 starts. Expected cusp height R - sqrt(R^2 - (s/2)^2) = 0.6251 um for R = 2 mm, s = 100 um.
C2  Guaranteed interval culling for tool sweeps. Pass: results with culling identical to without (value, gradient, patch id and status, bit for bit) on randomized scenes. Synthetic workload of at least 500,000 cutter locations with time and memory reported. Workload per your proposal: a raster finishing pattern of a ball-end tool over a smooth analytic surface on a 100 mm block. Design for 16 GB RAM.
C3  Cut playback, 3-axis and 3+2. Tool from a revolved profile (ball, flat, bull), stock, toolpath from the controller-neutral internal format (JSON or CSV) plus a reader for G0-G3 absolute-coordinate G-code only. Inverted-trajectory sweep behind the sweep interface. Timeline scrubbing, remaining stock vs the uploaded part as a deviation colour map, gouge and collision flags, engagement, and click-a-surface-point to see which move cut it. Validate small cases against a brute-force reference.
C4  Simple toolpath generators on the field: drop-cutter raster finishing and Z-level roughing (3-axis), viewable in C3.
GATE G1 (after C4): thesis check. Before it, define with me the three things your C2 question raised: which CPU reference (an optimized multi-threaded float64 path, with the single-thread reference also reported), which hardware (this GTX 1080 and i7-8700K, and whether a newer card should also be sought), and what "equal error" means (largest certified surface deviation over the whole machined surface, with the baseline refined until it matches, and the finest resolution the baseline can reach if memory runs out). Then compare the GPU engine with certified bounds against the CPU reference, a simple GPU voxel/dexel baseline at equal accuracy, and NanoVDB vs a hash grid. If the GPU engine is not roughly 10x faster than the CPU reference at equal error, stop and report. Also report where it stands against the voxel baseline.

PHASE 3 - deeper engine, in this order
M4  Continuous 5-axis swept volumes with alternative sweep methods (SVSDF, spacetime continuation, conservative depth-buffer), validated at high resolution.
M5  Curve tracing as field intersection and 3D constant engagement (research risk).
M6  Accessibility and sequencing vs the PARC baseline.
M7  CAD modeling layer: parametric editing, sketches, blends, shell, patterns, mass properties, feature-preserving meshing, naming of faces that an edit splits or merges (only as far as feature history needs it).

PHASE 4 - the CAD/CAM product (built last. Plan only until I approve docs/PRODUCT_ROADMAP.md, updated after Phase 3)
Q1  CAD application: sketcher, feature tree, parametric editing, assemblies.
Q2  CAM application: setups and work coordinate systems, stock, tool library, operations (roughing, finishing, 3+2, continuous 5-axis), simulation view, machine models and machine/fixture collision.
Q3  Output: post-processors and G-code for our own controllers (first test target: Mazak ISO on a VARIAXIS 630-5X with an M640M), simulating the emitted G-code.
Q4  Drawings and import: 2D drawing generation (views, sections, dimensions) and DWG/DXF/PDF import.
Q5  CMM: inspection planning, probe paths, deviation reports.
Phase 4 items are not started earlier. The earlier phases only have to keep them possible through the interfaces in sections 2 and 3.

6. OUT OF SCOPE UNTIL THEIR PHASE
Cutting, toolpaths and machining simulation (Phase 2). Everything in Phase 4. Not planned at all: B-rep modeling operations, a B-rep kernel, wear physics, error compensation, controller firmware.
Changed on 2026-12-10 on the owner's word ("yes to both", docs/DECISIONS.md, U39; section 12, paragraph e). Until then this list also named STEP export and force physics. Both are planned now and stay out of scope until their phase: selective STEP export of analytic faces in Phase 4 (step 22 of docs/ROADMAP.md), and cutting force, wall deflection and chatter in Phase 2 (the second half of step 17).

7. LEGAL / LICENSING
Do not let legal or patent concerns steer design. If you notice one, tell me in one line in chat, keep working, and keep it out of the repo, commits and docs. Keep the spatial structure and swept-volume method behind interfaces so they are cheap to change. Ask me first before copying third-party code or documents, or relying on a dependency whose license would constrain us. This will ship as a product, so prefer permissively licensed dependencies and flag any copyleft one before adding it. The ISO STEP standards are paywalled: do not copy their text. Use public documentation, public EXPRESS schemas where available, and sample files, and list in docs/OPEN_QUESTIONS.md anything you needed but could not get. Verify the license of any sample STEP files before using them, and keep them out of git unless clearly redistributable. Pre-approved exception: downloading the reference papers named in section 11 into docs/refs/ for private reading, from open sources only.

8. WORKING AGREEMENTS
- Plan first. Ask me about any fork that is expensive to undo.
- Tests before implementation. Every accuracy or speed claim comes from a test or benchmark you ran, with the numbers shown.
- Never state a number you did not measure. Say what you could not verify.
- Keep docs/DECISIONS.md (engineering rationale), docs/OPEN_QUESTIONS.md and docs/TASKS.md current.
- Small commits, one concern each.
- When you ask me to confirm something, first explain it in plain language: what is being measured or decided, what counts as a pass, and what changes if I say yes or no.

9. DELIVERABLES AND GATES
Revise or write, in this order, committing each:
1. docs/ARCHITECTURE.md: add the B-rep face-set leaf kind to the graph, tape, range, witness-check and identity sections, and show how culling and the certificate work for it. Add the engine/app split, service interface, jobs, commands and undo, the project model and importer plugins. Add a "Product readiness (CAD and CAM)" section showing how the project model, parametric editing, undo, serialization, persistent identity and picking, mass properties, mesh extraction, toolpath format, post-processors, machine models and drawing generation fit the same core without redesign later.
2. docs/PRODUCT_ROADMAP.md: your proposed breakdown of Phase 4, and the hooks Phases 1 to 3 must include so Phase 4 is cheap. Interfaces and data-model sketches only. Do not build Phase 4 features early.
3. docs/specs/P1.md and docs/specs/P2.md with pass criteria, and the test plan updated for them. Keep the M1 text as docs/specs/C1.md.
4. docs/TASKS.md, DECISIONS.md and OPEN_QUESTIONS.md updated. Remove answered questions. Add: where the GPU runs for customers (their own machine or a hosted GPU server), with the options, their costs and how each handles customer CAD files; which STEP exporters and CAD systems my customers use (ask me for sample files).
Then STOP (GATE 0). Do not treat docs/ARCHITECTURE.md as approved. I will review it.
After I approve it, work through P1 to P6 in order without waiting between items. Stop only when a pass criterion fails, when a decision is expensive to undo, and at GATE 1. Each stop ends with a summary of at most 15 lines: what exists, what the reading changed, and your questions. Phase 2 begins only after I approve Phase 1.

10. DECISIONS ON YOUR OPEN QUESTIONS
- A1: not approved yet. Revise first (section 9), then I review at GATE 0.
- A2: not decided. The cusp-test criteria belong to C1 (Phase 2), so nothing is needed now. Before C1 starts, explain them to me in plain language (what is measured, what counts as a pass, why each number) and confirm them with me.
- A3: both parametric feature history and API-first, API-first first. Feature history is an ordered view over the same graph in M7.
- A4: keep the names fieldgeom, fg and the folder for now.
- A5: GoogleTest and nanobind are acceptable.
- B1 to B5: your recommendations are agreed, mapped to the new phases. B1 (what "identical" covers) and B2 (the 500,000-move workload) apply at C2. B3 (ties on coincident surfaces) stands through Phase 2 and is revisited with real CAD models in M7; touching faces between assembly instances can occur earlier with STEP input, so report them as bound-only and list them in the P6 report. B4: a minimal CLI starts in P1 (inspect a STEP file: entities, units, topology report), Python bindings from P2. B5: named parameters only, expressions in M7, angles in radians.
- Desktop vs web: web (section 2). Phase 1 runs the service locally on my GTX 1080. Where the GPU runs for customers is open: lay out the options at GATE 0.
- C1: do not install CUDA yet. Ask me again when P3 is next. If I approve it, it will be 12.x on D: or E:, as in docs/ENVIRONMENT.md.
- C2: the three definitions (CPU reference, hardware, "equal error") are settled before G1, as described in section 5. Whether to also test a newer card is my call at that point.
- C3: required in M7 only to the extent feature history needs it.
- C4: check NanoVDB's licence and report before building on it.
- C5: no project licence yet.
- D1: resolved. Hasegawa 2018 and Kabaldin 2020 are in docs/refs/ (section 11). I checked Hasegawa's figures: 1.4% is stated, and 56% is derived (59.8% x 94%), as section 4 says. Remove the "unverified" flag.
- D2: still open. Retry once (section 11). Barbier and Hart matter before the distance-class and culling rules are frozen. Tell me which missing papers block a decision.
- D3: review libfive and nTop properly before any external claim of a differentiator, at the latest before M7.
- D4: done. Section 4 of this brief carries the Dutta 2025 correction.

11. REFERENCE DOCUMENTS
Download rules: open sources only (arXiv, publisher open access, author or institution pages). Do not bypass paywalls or use shadow libraries. If a link is dead, search for the paper by title. Anything you cannot retrieve goes in docs/refs/MISSING.md with the reason; keep going.
Everything listed in docs/refs/sources.tsv stays. Do not re-download it. Update READING_LIST.md with a "phase it matters for" field and the corrections in section 4.
Newly supplied by me and already in docs/refs/: Hasegawa-2018-InteractiveCNCSimulationDistanceFields.pdf and Kabaldin-2020-AIAndCyberphysicalMachining.pdf. Read them, add them to sources.tsv and READING_LIST.md, and remove them from MISSING.md. Still missing (see docs/refs/MISSING.md): the Kurfess "Subtractive 3D Printers" deck, Van Hook 1986, Barbier 2025 (https://diglib.eg.org/handle/10.1111/cgf70057), Hart 1996, Dekkers 2004, Saye 2015, Farjana 2018. Retry open sources once. Barbier and Hart matter before the distance-class rules and the culling rule are frozen. For anything you cannot retrieve, tell me which ones block a decision.
Phase 1 priority re-read, with the STEP-first goal: Keeter 2020, Pei 2026, Spainhour 2026 (winding numbers), Zhang 2025 (BR-DF), Snyder 1992, Galin 2020, Bálint 2019, Shapiro 2007, Sifakis 2026 with NanoVDB 2021, Ju 2002, Kobbelt 2001. Skim the rest only when their phase begins.
You may add up to 15 more papers you find yourself, marked "added by Claude", from open sources only. Search specifically for: closest point and distance to trimmed NURBS and analytic surfaces; signed distance from B-reps (pseudo-normals, winding numbers); GPU BVH distance queries; STEP/B-rep robustness issues; implicit/field-based CAD (blends, feature-preserving meshing, mass properties of implicit solids); and architectures of existing CAD/CAM products (undo and command models, parametric dependency graphs, job systems).
Never copy text or figures from any paper into code or docs.

12. ADDENDUM OF 2026-12-10: WHERE FIELDGEOM SITS, AND 22 STEPS ADDED TO THE PLAN
Added at the owner's request of 2026-12-10 (docs/DECISIONS.md, U34 and U35), from the content the owner gave that day. Sections 0 to 11 above stay the authority. One line of them was changed afterwards, on the owner's word: the list in section 6, as paragraph e says. Where this addendum goes beyond them otherwise, paragraph e says so, and the point is asked back in docs/OPEN_QUESTIONS.md before anything is built. The plan in full is in docs/ROADMAP.md: the items of section 5 and the 22 added steps in one sequence, each with what is built and measured today. docs/REFERENCES.md holds the prior art, what is adopted and where fieldgeom differs. The summary for readers of the repository is in README.md, sections "Where fieldgeom sits" and "Roadmap: phases and steps".
a. House rule. Measured and planned are never mixed. "Implemented & Measured" means built, with a test or a benchmark that was run. "Planned / Roadmap (Modelled, not yet measured)" means not built: a figure there is arithmetic or an estimate. This applies section 8 ("never state a number you did not measure") to every document.
b. Where fieldgeom sits. Implicit field engines are fast on a GPU and their Booleans cannot fail, but they drop the identity of CAD faces, and away from the surface their value is not the true distance and does not say so. Classical B-rep kernels keep exact topology and the identity that metrology needs, but they are held back by pointer graphs on the processor, by Booleans that can fail and by a separate tessellation for the display. fieldgeom is to close that split. This sharpens the differentiator of section 4: analytic fields, certified bounds and provenance, not "GPU" alone.
c. The four points that are new.
- A status on every answer, on the processor and on the GPU, that keeps certified distances apart from lower bounds. Outside the opening of a cut, max(A, -B) is only a lower bound, and the answer says so. Built and measured, as sections 2 and 3 ask.
- The face of the STEP file and the assembly occurrence, carried through the scalar field on every answer (the owner's "Face ID", PatchId in the code). Built and measured. Planned: one provenance record (surface_role, op_id, parent_a, parent_b) that also covers the swept cuts of Phase 2, the zones of a tool assembly (CUTTING_FLUTE, NON_CENTER_CORE, NECK_RELIEF, SHANK, HOLDER_TAPER) and the blends of M7.
- STEP faces, analytic and trimmed freeform, evaluated directly with certified bounds, on the GPU as well, with no voxel grid and no mesh in between. Built and measured.
- One kernel of equations for viewing, live editing, measuring and verification, with a deterministic .shape.json under Python authoring, so that the engine can also referee designs made by programs and AI agents. Partly built: probing, cuts, scan comparison, parameter edits by command and simulations from Python. Planned: a live view without a display mesh, DFM queries and CAM verification on the shop floor.
d. Additions to the plan of section 5: 22 steps, numbered 1 to 22 as the owner gave them (#1 to #22 in docs/ROADMAP.md). They are steps of the same plan, each in the phase named here, and not a plan beside it (docs/DECISIONS.md, U38). Every item of section 5 stands as written, done or not yet done. None of the 22 is started. Each has its pass criteria confirmed first, as section 5 says.
- Phase 1, after P6 and before GATE 1 (foundations and contracts): 1 a provenance record for Face IDs and tool roles. 2 a float32 precision guard in local frames, tested at +2,000 mm. 3 directed rounding on the device behind a trait (IntervalMath), and Linux CI. 4 seam-free canonical primitives. 5 .shape.json frozen as a versioned wire format. 6 field certification kept apart from process metadata and trajectory kinematics. 7 repository onboarding: an example, a LICENSE, a script that fetches the public test files.
- Phase 1.5, new, between GATE 1 and Phase 2: 8 a live surface without a mesh, Plan A (direct field) measured against Plan B (3D surface witnesses with dirty boxes). 9 scan read-outs by status, and coverage per face in both directions. 10 principal curvature on the winning leaf, and crease checks by Face ID. 11 relations between bodies, and DFM queries. 12 sharp-edge dual contouring from Face IDs, for utility and export meshes only.
- Phase 2, among C1 to C4: 13 a calibrated tool twin with two envelopes. 14 a G-code certifier before cycle start, with crash attribution. 15 cutter offsets for general cutters by convex support functions. 16 CAD and CAM integrals with bounds. 17 oriented 3D tools that do not spin, and force waves per flute.
- Phase 3, among M4 to M7 (18 and 19 before M5, 20 with M7): 18 interval-valued gradients for topological certification. 19 exact Euclidean distance through Boolean cuts, by intersection-curve witnesses. 20 a composable Python layer, geometry as code.
- Phase 4, with Q1 to Q5: 21 derivatives by parameter, and Reynolds transport boundary integrals. 22 meshes with a certified tolerance, and selective analytic STEP export.
e. Where the added steps go beyond sections 5 and 6. Step 22 plans STEP export, and step 17 plans cutting force, deflection and chatter. Section 6 listed STEP export and force and wear physics as not planned at all. The owner confirmed both steps on 2026-12-10 ("yes to both", docs/DECISIONS.md, U39), and section 6 was changed that day: STEP export and force physics are planned, each in its phase, and wear physics stays not planned. Phase 1.5 is a new phase. Step 7 asks for a licence, which section 10 (C5) left open. Decided by the owner on 2026-12-10 (docs/DECISIONS.md, U36 and U37): steps 1 to 7 run in Phase 1, before GATE 1, and the licence is set aside for now. A B-rep modeling kernel stays ruled out: step 22 rebuilds the loops of faces only at export.
f. Ruled out, so that later work does not bring it back (docs/DECISIONS.md, X1 to X8): warping depth images for the live view; subtracting a raw fluted tool model from the stock; sphere tracing made safe by a gradient at one point; Hessians through the whole tree on the GPU; third derivatives of the field; hole checks by integrating curvature; voxel integrals with a smoothed step; a neural network in place of the field.
g. Credit. The building blocks are prior art: interval evaluation and the non-degeneracy test (Snyder 1992, Duff 1992), pruning of expressions by intervals (Keeter 2020), the algebra of ray spans through CSG (Roth 1982, BRL-CAD), programmatic and relational engineering fields (Courter, Gradient Control Laboratories). fieldgeom's own is their combination for measuring and machining: the status that tells a certified distance from a lower bound, B-rep and CAM provenance through the field, STEP evaluated without baking, and the verification of calibrated tools on the shop floor. The review of libfive and nTop that section 10 (D3) asks for before any outside claim of a differentiator is still owed, and docs/REFERENCES.md says what was and was not checked.

Groups it belongs to:

- The brief's lineage: version 1, the step-first draft, version 2: with [[archivePROJECT_BRIEF_v1]], [[archivePROJECT_BRIEF_v2_step_first_draft]]
<!-- context:end -->

## Connections
- [[CLAUDE]] - `references` [EXTRACTED]
- [[Decisions already made (brief section 2)]] - `references` [EXTRACTED]
- [[End goal a CADCAM product for customers (design, toolpaths, simulation, drawings, inspection, G-code)]] - `references` [EXTRACTED]
- [[First deliverable upload a STEP model, convert it to a signed-distance model on the GPU, see and probe it]] - `references` [EXTRACTED]
- [[GATE 0 stop after the section 9 documents; ARCHITECTURE is not approved until the user says so]] - `references` [EXTRACTED]
- [[Legal and licensing rules (brief section 7)]] - `references` [EXTRACTED]
- [[Literature context, as verified against the papers (brief section 4)]] - `references` [EXTRACTED]
- [[Not planned at all STEP export, B-rep operations, a B-rep kernel, force and wear physics, compensation, firmware]] - `references` [EXTRACTED]
- [[One kernel serves CAD, CAM, CNC and CMM through the same field graph]] - `references` [EXTRACTED]
- [[Phase 1 STEP in, SDF engine, see it]] - `references` [EXTRACTED]
- [[Phase 2 cuts (only after Phase 1 is approved)]] - `references` [EXTRACTED]
- [[Phase 3 deeper engine_1]] - `references` [EXTRACTED]
- [[Phase 4 the CADCAM product, built last_1]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Reference documents and reading rules (brief section 11)]] - `references` [EXTRACTED]
- [[Technical requirements (brief section 3)]] - `references` [EXTRACTED]
- [[The cost plan decides the order of work where it conflicts with the brief]] - `references` [EXTRACTED]
- [[Working agreements (brief section 8)]] - `references` [EXTRACTED]
- [[docsTASKS]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84
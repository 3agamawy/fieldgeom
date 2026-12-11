# Graph Report - fieldgeom  (2026-12-10)

## Corpus Check
- 367 files · ~643,276 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 79 file(s) not represented in the graph (top: .stp 53, .step 10, .cmake 6)

## Summary
- 9172 nodes · 21660 edges · 372 communities (348 shown, 24 thin omitted)
- Extraction: 91% EXTRACTED · 9% INFERRED · 0% AMBIGUOUS · INFERRED: 1852 edges (avg confidence: 0.87)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `f8f42066`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Parser
- Parser
- P3: GPU evaluation
- P4: upload and viewer, the first client of the engine API
- workspace.tsx
- Obtained: 53 documents, sorted by first author, each title linked to where it can be read
- interactives/index.html
- Inst
- report_test.cpp
- docs/OPEN_QUESTIONS.md
- docs/OPEN_QUESTIONS.md
- brick_parts.h
- PFace
- TEST
- between
- TEST
- Decisions made by the user (U1 to U17)
- cstdint
- JsonValue
- docs/OPEN_QUESTIONS.md
- Builder
- SourceRef
- Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties
- string
- OnThreads
- Plates
- PatchExport
- Lowering
- Finder
- Score
- TEST
- oracle_test.cpp
- __init__.py
- docs/ARCHITECTURE.md
- Extent
- Graph
- Tooling decisions (T1 to T12)
- Interval
- Config
- Batch
- Features
- Counter
- Diagnostics Counts
- TEST_F
- Bricks
- Feature
- mesh_test.cpp
- Persistent identity (patch_id): each surface patch maps back to its face and assembly instance
- TEST
- Fixture Part Writers
- report.cpp
- reference.cpp
- Mapped
- TEST
- Job::Core
- BSplineCurve
- PatchFace
- PatchId
- PFace
- TEST
- Patches
- write_parts
- CensusEntry
- Diagnostic Severity
- P1: STEP reader (own, read-only)
- TEST
- Plan
- TEST
- race.py
- design_speed.cpp
- TEST
- job.cpp
- The items
- .parse_param
- Box3
- TEST
- ModelExtent
- Builder
- P1: STEP reader (own, read-only)
- vector
- reader_test.cpp
- gen_step_fixtures.py
- brick_engine.cu
- Extent
- ROADMAP.md
- native.cpp
- brick_kernel.h
- VoteWhy
- engine.cpp
- OnCard
- Program
- PEdge
- brick_score.h
- package.json
- reader_test.cpp
- measure
- BrickOptions
- JsonValue
- Viewport
- Leaf
- Dump
- sqr
- XFile
- Elements
- TriangleMesh
- P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`
- CurveT
- data.ts
- Ring
- express_attrs.py
- Parser
- brick_score.h
- browser.mjs
- KindRule
- reader_assembly.cpp
- Status
- Control
- check
- Sample
- probe
- Anchors
- Surface
- impl_
- Tally
- TEST
- Checker
- C1: cusp test and sweep tests
- FaceCheck
- TEST
- Diagnostics
- Closest
- Formula
- Engine
- View
- Box3
- FileInfo
- Writer
- JobContext
- expect_part
- FaceSet::Data
- V3
- parse_json
- CardBudget
- __init__.py
- view_slices.cpp
- Cutter
- TEST
- FG_HOT
- FormulaEvaluator
- Inst
- load_model
- face_set_build.cpp
- compile.cpp
- PatchSolver
- OwnVectors
- PatchTracer
- shape_test.cpp
- Filler
- PatchRay
- Edge
- FaceSum
- TEST
- run
- prim/formula.h
- XSolid
- first
- Share
- Job
- The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces
- part21.cpp
- Part
- map_pack
- Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?
- Process decisions (P1 to P9)
- Nearest
- TEST
- Kind
- shell_test.cpp
- scene_support.h
- Builder
- RayHit
- .range_of
- Fine
- Scene
- harness.cpp
- ivec.h
- check
- Ref
- Leaf
- LeftBy
- patch.cpp
- check_view.sh
- compilerOptions
- Found
- SimulationResult
- Quick
- Sha256
- Serialization: one canonical JSON document that always produces the same bytes
- NearT
- write_parts
- GpuEvaluator
- Profile
- BrickEngine
- Kind
- TEST
- Span
- Step 5: the engine on the GPU
- .get
- Flag
- Why
- PatchExport
- SlowOnOneSide
- ByteSource
- Line
- Step
- FileSource
- ValueKind
- .run
- TEST
- bezier_test.cpp
- Step 4: the GPU speed check
- DesignEvaluator
- TEST
- Answer
- Term
- algorithm
- Side
- Vote
- engine_race.cpp
- Maker
- IAffine
- State
- Level
- Fingerprint
- string
- Tables
- string
- XDiag
- Loaded
- ExchangeFile
- Timings
- GpuUse
- Frustum
- fingerprint_text.cpp
- Part
- Box3
- Instr
- data.ts
- Type
- SurfaceOptions
- Header
- Workspace
- Hint
- TEST
- History
- run_benchmarks
- run.ps1
- CurveT
- brep/fingerprint.cpp
- Pieces
- Curve
- TestImporter
- Field
- FaceSetInfo
- time
- Options
- interval_test.cpp
- Refused
- FaceT
- Range
- V
- Phase 2: cuts, and CAM for the shop floor
- Op
- The items
- P6 report: hardening on real files
- to_json
- View
- Curve
- view
- References: prior art, what fieldgeom takes from it, and where it differs
- Piece
- Reader::unit_factor
- State
- search
- Plan: the eleven fixes from the test of the web viewer
- View
- Ran
- ToModel
- State
- Roadmap: every phase and step of the plan
- MemoryUse
- vector
- Ran
- Answer
- random_part
- Crossing
- Table
- Damage
- SurfaceTimes
- Look
- Answer
- probe_model
- .guard
- Runbook: the web viewer
- E7: a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered
- FootF
- JobContext
- Result
- real_files_test.cpp
- Freeform faces (item 3, P5)
- Phase 3: deeper engine
- Phase 4: the CAD/CAM product, built last
- TEST
- Cell
- gen_step_fixtures.py
- FootT
- PatchFootF
- Frame3
- Hand
- Interval
- Fate
- Radial
- impl_
- TEST
- walk
- Outline
- Spot
- TrimNode
- Answer
- build
- The formula of a design on the GPU
- LeafKind
- ShortArc
- bytes_of
- State
- OnPatch
- Axial
- Reason
- PatchSpot
- evaluate
- Arc
- feature.h
- Foot
- Told
- Sample
- The eleven fixes from the test of the web viewer
- is_exact
- Kind
- Freeform faces on the GPU
- Tally
- fg/main.cpp
- TEST
- The benchmark harness is a library so that it can be unit tested
- E7: a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered
- Placement
- Fact
- Nearest
- Kind
- pick
- .place
- Fault
- Range
- BuildInfo
- EdgeKind
- Turn
- E13: on a torus the probes are twelve fixed places and a short step to either side of the middle of every edge; found by four public NIST files where 10 small patches stayed unevaluated
- Sheet
- ExchangeFile::find
- Seen

## God Nodes (most connected - your core abstractions)
1. `Vec3` - 377 edges
2. `Reader` - 176 edges
3. `Attrs` - 99 edges
4. `Graph` - 99 edges
5. `Engine` - 97 edges
6. `IVec3` - 96 edges
7. `JsonWriter` - 87 edges
8. `Box3` - 85 edges
9. `Interval` - 84 edges
10. `Program` - 80 edges

## Surprising Connections (you probably didn't know these)
- `All steps in order` --references--> `PatchId`  [INFERRED]
  docs/ROADMAP.md → include/fieldgeom/eval/evaluator.h
- `#19. Exact Euclidean distance through Boolean cuts, by intersection-curve witnesses` --references--> `Exact`  [INFERRED]
  docs/ROADMAP.md → tests/interval_test.cpp
- `R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable` --rationale_for--> `Diagnostics`  [INFERRED]
  docs/DECISIONS.md → include/fieldgeom/core/diagnostic.h
- `H5: a shape file is told by its content (it starts with a brace), not by its name` --rationale_for--> `Engine::load()`  [INFERRED]
  docs/DECISIONS.md → src/api/engine.cpp
- `check()` --implements--> `P1.7: validation and measured tolerance`  [INFERRED]
  src/brep/check.cpp → docs/TASKS.md

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel** — apps_fg_view_page_offline_page, apps_fg_view_page_edge_layers, apps_fg_view_page_colour_modes, apps_fg_view_page_picking, apps_fg_view_page_report_panel [EXTRACTED 1.00]
- **Product-ready mechanisms: facade, jobs, commands, project model, importers** — docs_architecture_facade, docs_architecture_jobs, docs_architecture_commands, docs_architecture_project_model, docs_architecture_importers [EXTRACTED 1.00]
- **The same value-preserving pruning rule at three levels: leaves, faces of a face set, moves of a stock** — docs_architecture_pruning_rule, docs_architecture_per_cell_face_list, docs_architecture_stock_provenance [EXTRACTED 1.00]
- **The cost plan's four steps and the hard gate between the first two** — docs_cost_plan_step1, docs_cost_plan_gate_s1, docs_cost_plan_step2, docs_cost_plan_step3, docs_cost_plan_step4 [EXTRACTED 1.00]
- **Part one tells B-rep versus field with one plate with a hole: the two stacks, 2D, the face set, the box hierarchy, 3D** — docs_interactives_w01_stack, docs_interactives_w02_plate_2d, docs_interactives_w03_face_set, docs_interactives_w04_bvh, docs_interactives_w05_plate_3d [EXTRACTED 1.00]
- **Part two models CPU versus GPU from peak specs: one race, the B-rep pipeline, head to head, generations, two chips** — docs_interactives_w06_cpu_gpu_fields, docs_interactives_w07_brep_pipeline, docs_interactives_w08_brep_vs_field, docs_interactives_w09_gpu_generations, docs_interactives_w10_two_chip_race [EXTRACTED 1.00]
- **Phase 1 pipeline: STEP reader, B-rep to field, GPU evaluation, viewer** — docs_project_brief_p1, docs_project_brief_p2, docs_project_brief_p3, docs_project_brief_p4 [EXTRACTED 1.00]
- **Feature-free process planning (PARC), the baseline for M6** — docs_refs_reading_list_behandish_2018, docs_refs_reading_list_behandish_2019, docs_refs_reading_list_harabin_2022, docs_refs_reading_list_harabin_2024, docs_project_brief_m6 [EXTRACTED 1.00]
- **Sign and containment of an imported solid: pseudo-normals first, ray parity and winding numbers as checks** — docs_refs_reading_list_baerentzen_2005, docs_refs_reading_list_bao_2025, docs_refs_reading_list_jacobson_2013, docs_refs_reading_list_spainhour_2025, docs_refs_reading_list_spainhour_2026, docs_architecture_sign_rule [EXTRACTED 1.00]
- **The voxel and sampled-field baselines that gate G1 compares against** — docs_refs_reading_list_schnoes_2021, docs_refs_reading_list_kurfess_2018, docs_refs_reading_list_miers_2021, docs_refs_reading_list_hasegawa_2018, docs_project_brief_gate_g1 [EXTRACTED 1.00]
- **The three layers of the STEP reader: exchange file, entity meaning, B-rep building and checking** — docs_specs_p1_layer1, docs_specs_p1_layer2, docs_specs_p1_layer3 [EXTRACTED 1.00]
- **P2 results are checked against independent references, never against the same code** — docs_specs_p2_references, docs_specs_p2_c07, docs_specs_p2_c08_09, docs_specs_p2_c11, docs_specs_p2_c13_14 [EXTRACTED 1.00]
- **How the build is wired: one library, the command library, the harness library, GoogleTest and the CMake-script tests** — cmakelists_one_library, apps_cmakelists_cli_library, bench_cmakelists_harness_library, tests_cmakelists_googletest_fetch, tests_cmakelists_layering_test, tests_cmakelists_inspect_tests [EXTRACTED 1.00]
- **How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals** — docs_architecture_face_set_leaf, docs_architecture_witness_check, docs_architecture_file_tolerance, docs_architecture_floating_point, docs_architecture_status_promises [INFERRED 0.85]
- **The brief's lineage: version 1, the step-first draft, version 2** — docs_archive_project_brief_v1, docs_archive_project_brief_v2_step_first_draft, docs_project_brief [INFERRED 0.85]
- **Nothing is dropped or guessed: S8, N12 and R1 keep every fault and every unevaluated face visible** — docs_decisions_s8, docs_decisions_n12, docs_decisions_r1, docs_project_brief_never_fail_silently [INFERRED 0.85]
- **How an imported solid answers a probe: the nearest face, the sign from its normal, boxes skipped, the face named** — docs_interactives_w03_face_set_nearest_face, docs_interactives_w03_face_set_sign_from_normal, docs_interactives_w04_bvh_skip_rule, docs_interactives_w03_face_set_face_from_step [INFERRED 0.85]
- **The evidence chain: a spec with criteria, tests first, independent references, a report with measured numbers** — docs_decisions_p5, docs_specs_test_plan_rule_tests_first, docs_specs_test_plan_rule_independent, docs_specs_test_plan_rule_measured, docs_specs_test_plan_report_contents [INFERRED 0.85]

## Communities (372 total, 24 thin omitted)

### Community 0 - "Parser"
Cohesion: 0.08
Nodes (22): NameHash, Parser, begin_, end_, eof_, error_, error_line_, failed_ (+14 more)

### Community 1 - "Parser"
Cohesion: 0.02
Nodes (97): Attrs, axis, axis1, axis_position, basis_curve, bound, bound_orientation, cfs_faces (+89 more)

### Community 2 - "P3: GPU evaluation"
Cohesion: 0.05
Nodes (103): Composition rules for distance classes: union, intersection, difference, offset, sweep, Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992, Inverted trajectory: the swept field is the smallest tool distance over the motion, Mass properties as enclosures computed from ranges, Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle, Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell, What the reading changed, and what each source contributed (section 15), Not given yet: a stable face name across re-imports, and names for the pieces of a split face (+95 more)

### Community 3 - "P4: upload and viewer, the first client of the engine API"
Cohesion: 0.07
Nodes (43): Engine API (section 12): what product-ready from day one means in code, Field graph (section 3): nodes, parameters and ids, Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult, Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core, Layers and modules (kernel, import, product, client) and their dependency order, Module api (fg::api): engine facade, job system, importer and exporter registry, Client bindings (Python fieldgeom, P2): nanobind wrappers over the facade, Module brep (fg::brep): neutral B-rep data, topology validation, the face-set kernel (+35 more)

### Community 4 - "workspace.tsx"
Cohesion: 0.10
Nodes (40): FaceNumbers, Instance, Sample, BOUND, bound(), CAP, faceLines(), len() (+32 more)

### Community 5 - "Obtained: 53 documents, sorted by first author, each title linked to where it can be read"
Cohesion: 0.07
Nodes (29): Node kinds: primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep, Caution: any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for, Each page sits in an iframe whose height follows a message (fgH) posted through shim.js, Part one: B-rep versus field (w01 to w05), Part three: fields through the whole stack (w11), Part two: CPU versus GPU (w06 to w10), Eleven explainer pages, one line each on what it shows, Served by GitHub Pages from docs/ on main (docs/.nojekyll) (+21 more)

### Community 6 - "interactives/index.html"
Cohesion: 0.06
Nodes (47): PieceCurve, box, pieces, w, xyz, PieceTangent, only, way (+39 more)

### Community 7 - "Inst"
Cohesion: 0.09
Nodes (23): P1.6: geometry and topology into brep::Model, Reader::not_a_representation(), Reader::placement_frame(), Reader::remove_cycles(), Reader::resolve_usage(), Reader::scan_items(), Reader::curve_at(), Reader::direction3() (+15 more)

### Community 8 - "report_test.cpp"
Cohesion: 0.05
Nodes (29): Reader::curve(), Reader, built_as_, built_stamp_, cancelled_, component_group_, component_of_product_, contexts_ (+21 more)

### Community 9 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.04
Nodes (53): Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token, Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU, Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash, Deliberately left open (section 16), The web application (section 13), Question for the user: parametric feature history, API-first, or both?, Kill criterion after M3: stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, Version 1: a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7 (+45 more)

### Community 10 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.06
Nodes (34): Attrs::Attrs(), Schema::get(), Ent, None, role, EntityInfo, ancestors, attrs (+26 more)

### Community 11 - "brick_parts.h"
Cohesion: 0.21
Nodes (31): across(), away(), axial(), beaten(), Corners, anchors, at, upper (+23 more)

### Community 12 - "PFace"
Cohesion: 0.06
Nodes (65): edge(), As built in part 2d: edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three rings test a torus face of any outline, Criterion 31 passes: 269,621 points on the faces of 20 models, no confident wrong answer, 0 "cannot tell", P2 criterion 31, in-trim: a surface point is on the right side of such an edge; "cannot tell" is allowed, a confident wrong answer fails, Tri, Maybe, No, Yes (+57 more)

### Community 13 - "TEST"
Cohesion: 0.10
Nodes (10): block_with_hole(), compiled(), data(), must(), plate_with_two_holes(), same_bits(), status_of(), stored() (+2 more)

### Community 14 - "between"
Cohesion: 0.10
Nodes (23): at(), ball(), Case, k, shape, size, cases(), Cloud (+15 more)

### Community 16 - "Decisions made by the user (U1 to U17)"
Cohesion: 0.07
Nodes (20): Stock = base minus the union of sweeps: exact inside, lower bound outside, M1 was the closed-form cusp test, 0.6251 um, C1: cusp test and sweep tests, Expected cusp height 0.6251 um for R = 2 mm and s = 100 um, Brute-force reference: surface samples are kept only where the composite field changes sign, What C1 builds: tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark, C1 proposed pass criteria: the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism, The cusp test: a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart (+12 more)

### Community 17 - "cstdint"
Cohesion: 0.06
Nodes (49): A6: inside or outside by rays in a file with large gaps: a known limit, not a question for the user, FaceSet, FaceSetQuery, gaps_here, hierarchy, rays_only, walk, inflate() (+41 more)

### Community 18 - "JsonValue"
Cohesion: 0.17
Nodes (8): from_json(), hex_to(), known_kinds(), looks_like_shape(), Reader, node_lines_, ok_, type_name()

### Community 19 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.07
Nodes (29): put(), view_json(), JsonWriter, after_key_, Level, empty, one_line, levels_ (+21 more)

### Community 20 - "Builder"
Cohesion: 0.05
Nodes (42): Builder, carriers_, cells_, corners_, edges_, Face, carrier, loops (+34 more)

### Community 21 - "SourceRef"
Cohesion: 0.04
Nodes (61): P1.1: core additions, B-rep data model, byte sources, CoEdge, edge, reversed, Curve, frame, kind, params (+53 more)

### Community 22 - "Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties"
Cohesion: 0.10
Nodes (38): clamp(), cross(), hull(), IVec3, x, y, z, Params (+30 more)

### Community 23 - "string"
Cohesion: 0.16
Nodes (20): box_solid(), bracket_solid(), cone_apex_solid(), cone_bare_apex_solid(), cross_hole_solid(), slope(), cut_cone_solid(), cut_cylinder_solid() (+12 more)

### Community 24 - "OnThreads"
Cohesion: 0.08
Nodes (13): OnThreads, Array, v_, busy_, done_, job_, kFaces, mutex_ (+5 more)

### Community 25 - "Plates"
Cohesion: 0.21
Nodes (10): Group, leaf, shape, used, Plates, kSame, Plate, faces (+2 more)

### Community 26 - "PatchExport"
Cohesion: 0.04
Nodes (46): PatchExport, at_side_, at_u_, at_v_, boxes_, budget_, control_, Cubic (+38 more)

### Community 27 - "Lowering"
Cohesion: 0.16
Nodes (12): Resources, Context, identity, path, scale, describe(), intersection(), Lowering (+4 more)

### Community 28 - "Finder"
Cohesion: 0.05
Nodes (44): cross(), dot(), is_finite(), norm(), operator+(), to_local(), Vec3, x (+36 more)

### Community 29 - "Score"
Cohesion: 0.07
Nodes (26): Ball, radius, x, y, z, Go, Open, floor (+18 more)

### Community 30 - "TEST"
Cohesion: 0.06
Nodes (28): SurfaceGeom, big, frame, k, kind, r, prepare(), at() (+20 more)

### Community 31 - "oracle_test.cpp"
Cohesion: 0.05
Nodes (39): Later, as their own steps: commands that design features, recognising features on imported parts, fillets, shells, patterns, drafts and threads, Criterion 23 passes: the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused, Criterion 24 passes: 9,348 and 7,503 slice samples of the two example shapes equal their probes in every bit, Criterion 25 passes: on the wall at most 2.6e-15 mm before and 5.3e-15 mm after the edit, 17,300 far points with 0 differing in any bit, undo gives the first file back byte for byte, Criterion 26 passes: the 35 mm hole reports changed (open on 24 of 72 sides) with where and remedy; 60 mm reports broken, Criterion 27 passes: waiting, missing and not found as stated; "wall" still resolves after the rebuild as a counterbored hole; 16 references, 0 by a guess, Criterion 28 passes: on eight models every face is in a feature or unrecognised, none in both and none in neither, Criterion 29 passes: thirteen SolidCraft parts at 1,000,000 points each, all within four standard errors, the worst 2.47 (+31 more)

### Community 32 - "__init__.py"
Cohesion: 0.09
Nodes (8): ball_nose(), Error, _find(), _frame(), Motions, Result, Tool, turns_to()

### Community 33 - "docs/ARCHITECTURE.md"
Cohesion: 0.08
Nodes (35): Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact, Machine models: a chain of axes with solids that are fields; collision is query::clearance, Post-processors: one per target controller behind one interface; the G-code reader is the inverse, Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties, Controller-neutral toolpath format: moves with the tool axis as a direction; arcs stay arcs, C4: the Mazak machine: control options and sample programs are needed for Q3, Hook C3: the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame, Hook C4: a strategy is a function registered by name that returns a toolpath (+27 more)

### Community 34 - "Extent"
Cohesion: 0.07
Nodes (26): as_splines(), ask_refused(), at(), Case, box, cloud, diagnostics, model (+18 more)

### Community 35 - "Graph"
Cohesion: 0.07
Nodes (33): Graph, next_node_, next_param_, Param, id, name, value, ParamId (+25 more)

### Community 36 - "Tooling decisions (T1 to T12)"
Cohesion: 0.07
Nodes (25): C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH, Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft, Milestones M0 to M7, fg probe (planned): distance, sign, face and instance id, bound and status at a point, TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4), cpp-httplib (MIT, planned for the service in P4), GoogleTest 1.18.0 (BSD-3-Clause, tests only), Mongoose was checked and excluded (GPL version 2 or commercial) (+17 more)

### Community 37 - "Interval"
Cohesion: 0.13
Nodes (27): Root, simple, x, abs(), certainly_less(), hull(), Interval, is() (+19 more)

### Community 38 - "Config"
Cohesion: 0.07
Nodes (13): Config, gpu, gpu_memory, listen, most_bytes, overlap_check, port, threads (+5 more)

### Community 39 - "Batch"
Cohesion: 0.07
Nodes (42): Batch, cell, exact, face, face0, fate, item, item0 (+34 more)

### Community 40 - "Features"
Cohesion: 0.07
Nodes (26): Datum, args, id, kind, name, DatumId, v, Features (+18 more)

### Community 41 - "Counter"
Cohesion: 0.18
Nodes (8): is_conic(), Counter, edges_, frame_, reach_, to_, has_data(), Numbers

### Community 42 - "Diagnostics Counts"
Cohesion: 0.07
Nodes (19): both(), compare(), load(), only(), Pair, leaf, solid, twin (+11 more)

### Community 43 - "TEST_F"
Cohesion: 0.07
Nodes (18): bits(), bricks_of(), crossings(), number(), parse(), ServiceCardTest, ServiceFreeformCheckTest, ServiceTest (+10 more)

### Community 44 - "Bricks"
Cohesion: 0.11
Nodes (18): Bricks, cells, fine, grid, nodes, set, shape, slack (+10 more)

### Community 45 - "Feature"
Cohesion: 0.06
Nodes (39): Face, face, owner, FaceName, number, origin, role, FaceOrigin (+31 more)

### Community 46 - "mesh_test.cpp"
Cohesion: 0.09
Nodes (20): names(), distance_to_triangle(), distance_to_true(), draw(), Drawn, engine, scene, surface (+12 more)

### Community 47 - "Persistent identity (patch_id): each surface patch maps back to its face and assembly instance"
Cohesion: 0.10
Nodes (20): Face table of an imported solid: STEP entity id, name, surface kind and geometric signature, STEP, DWG, PDF and STL import were out of scope, fieldgeom column: STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a certified bound, queries on the field itself, Every answer names the STEP face that produced it, C2: no STEP export in the product; a design leaves only as a mesh, a drawing or a toolpath, Hook P2: every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph, A design made in Q1 cannot be exported as STEP, Not decided and not needed before Phase 4: constraint solver, order of Q1 to Q5, STEP export, controller formats, multi-user editing (+12 more)

### Community 48 - "TEST"
Cohesion: 0.06
Nodes (27): bricks_of(), frame(), Group, most_left, name, One, at, file (+19 more)

### Community 49 - "Fixture Part Writers"
Cohesion: 0.07
Nodes (33): DatumKind, Axis, Frame, Plane, Point, Expect, None, Ring (+25 more)

### Community 50 - "report.cpp"
Cohesion: 0.08
Nodes (43): The inspection tool: fg inspect <file> [--json], ImportResult, accounting, assembly, cancelled, census, diagnostics, file (+35 more)

### Community 51 - "reference.cpp"
Cohesion: 0.14
Nodes (24): away_from(), evaluate(), evaluate_with(), farther(), field_range(), max_of(), min_of(), neg_of() (+16 more)

### Community 52 - "Mapped"
Cohesion: 0.07
Nodes (27): built_, Group, component, part, products, reps, usage_only, Mapped (+19 more)

### Community 53 - "TEST"
Cohesion: 0.14
Nodes (18): count_of(), expect_key(), face_text(), feature_text(), features(), finding(), joined(), label() (+10 more)

### Community 54 - "Job::Core"
Cohesion: 0.07
Nodes (24): JobProgress, fraction, stage, state, JobState, Cancelled, Failed, Queued (+16 more)

### Community 55 - "BSplineCurve"
Cohesion: 0.37
Nodes (14): conic_polyline(), cut(), distance_to_chord(), edge_polyline(), high(), is_closed(), low(), parameter_of() (+6 more)

### Community 56 - "PatchFace"
Cohesion: 0.06
Nodes (30): PatchFace, ends_, nodes_, points_, reach_, scale_, side_nodes_, side_order_ (+22 more)

### Community 57 - "PatchId"
Cohesion: 0.06
Nodes (29): PatchTable, Slice, at, axis, request, samples, PatchTable::index(), #1. Face ID and tool-role provenance record (+21 more)

### Community 58 - "PFace"
Cohesion: 0.07
Nodes (14): How a design is answered, Parts designed here: exact distances, on the GPU, Result, What it does not do, Scalar, Graph::value(), bits(), block_with_hole() (+6 more)

### Community 59 - "TEST"
Cohesion: 0.05
Nodes (16): all_messages(), codes(), dump(), first(), many_instances(), parse(), Parsed, diags (+8 more)

### Community 60 - "Patches"
Cohesion: 0.08
Nodes (40): larger(), smaller(), cross2(), each_piece(), in_piece(), inside_trim(), least_form(), patch_foot() (+32 more)

### Community 61 - "write_parts"
Cohesion: 0.06
Nodes (34): ModelCheck, edge_gap, extent_max, extent_min, has_extent, measured_tolerance, solids, vertex_gap (+26 more)

### Community 62 - "CensusEntry"
Cohesion: 0.10
Nodes (20): P1.9: census, accounting, diagnostics, Accounting, ignored, instances, reported, used, CensusEntry, count (+12 more)

### Community 63 - "Diagnostic Severity"
Cohesion: 0.05
Nodes (4): data(), report_of(), some_points(), TEST()

### Community 64 - "P1: STEP reader (own, read-only)"
Cohesion: 0.21
Nodes (4): main(), fetch(), main(), read_manifest()

### Community 66 - "Plan"
Cohesion: 0.08
Nodes (33): build_all(), build_tree(), chunks(), fine_of(), grow(), lay_out(), owners(), Plan (+25 more)

### Community 67 - "TEST"
Cohesion: 0.09
Nodes (26): chart(), face_cloud(), face_loops(), FaceCloud, cover, points, FacePoint, face (+18 more)

### Community 68 - "race.py"
Cohesion: 0.08
Nodes (13): cq_ask(), cq_join(), cq_make(), document(), middle(), occt_ask(), occt_join(), occt_make() (+5 more)

### Community 69 - "design_speed.cpp"
Cohesion: 0.11
Nodes (20): Case, formula, name, poses, shape, table, check(), compare() (+12 more)

### Community 70 - "TEST"
Cohesion: 0.07
Nodes (14): BSplineCurve, degree, knots, points, weights, by_definition(), cubic(), distance_to_polyline() (+6 more)

### Community 71 - "job.cpp"
Cohesion: 0.10
Nodes (3): random_vec(), TEST(), uniform()

### Community 72 - "The items"
Cohesion: 0.18
Nodes (11): 10 (F). The numbers of a picked face, 11. Sharing on the local network, done properly, 1. A box far too large around a part with slightly sloped walls, 2. "Outline after" shows the time since the page opened, 3 (A). The page says what the GPU did, 4 (B). A part never loses the whole GPU for lack of memory, 5 (E). An error bound for each place, not one for the whole part, 6. The fingerprint covers freeform faces (+3 more)

### Community 74 - "Box3"
Cohesion: 0.11
Nodes (47): Box3, hi, lo, add_line(), add_round(), Carrier, big, f (+39 more)

### Community 75 - "TEST"
Cohesion: 0.08
Nodes (16): assembly_points(), box_of(), reference(), RefPart, part, path, program, TEST() (+8 more)

### Community 76 - "ModelExtent"
Cohesion: 0.16
Nodes (13): html_text(), matrix(), The page writes its counts and status into data attributes of the body for checks from outside, Placeholders for the title, the report and the model that fg view fills in, view_model_json(), view_page(), ViewStats, chord_tolerance (+5 more)

### Community 77 - "Builder"
Cohesion: 0.20
Nodes (7): add_capped(), Builder, options_, part_nodes_, part_used_, placed_, rank_

### Community 78 - "P1: STEP reader (own, read-only)"
Cohesion: 0.05
Nodes (34): The page of fg view is embedded in the tool as bytes at build time, The executable fg, from main.cpp, linked to the command library, html_text(), index_page(), inspect(), run(), view(), Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind (+26 more)

### Community 79 - "vector"
Cohesion: 0.16
Nodes (15): bound_at_best(), DistanceClass, complete, inside, lipschitz, outside, DistanceKind, Exact (+7 more)

### Community 80 - "reader_test.cpp"
Cohesion: 0.13
Nodes (16): 10,000 corrupted copies: no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s, P1 criterion 1: exchange-file parsing, P1 criterion 2: damaged input (10,000 randomly corrupted copies, no crash and no hang), P1 criterion 3: geometry within one unit in the last place, P1 criterion 4: units (the mm, inch and metre models agree), P1 criterion 5: topology checks (closed, oriented, genus; damaged models report their defect), P1 criterion 6: assemblies (tree and transforms, both mechanisms), P1 criterion 8: the measured tolerance equals the constructed displacement (+8 more)

### Community 81 - "gen_step_fixtures.py"
Cohesion: 0.14
Nodes (22): add(), box_void_solid(), check_solid(), circle_as_spline(), cross(), curve_param(), curve_point(), curve_tangent() (+14 more)

### Community 82 - "brick_engine.cu"
Cohesion: 0.05
Nodes (54): add_pose(), Score, at_least, ball, bound, clearance, face, gouging (+46 more)

### Community 83 - "Extent"
Cohesion: 0.10
Nodes (18): Two defects were found by the check on real files and fixed, each with a test of its own, Extent, edges_not_measured, faces_beyond_edges, max, min, valid, Reach (+10 more)

### Community 84 - "ROADMAP.md"
Cohesion: 0.03
Nodes (63): The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges, Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId, Product readiness (section 14): how each part of the Phase 4 product fits the core without redesign, Reader, report and view decisions as built in P1 (R1 to R9), Measured on the 37 public files: 9.2% of the edges are B-splines and 1,478 of 7,987 faces (18.5%) are not exact yet, Unverified: the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves, Roadmap status: a proposal, plan only; nothing in Phase 4 is built before approval, Phase 4: the CAD/CAM product, built last (+55 more)

### Community 85 - "native.cpp"
Cohesion: 0.12
Nodes (24): ended_well(), fg_abi(), fg_changed(), fg_distances(), fg_engine(), fg_engine_free(), fg_load(), fg_motions() (+16 more)

### Community 86 - "brick_kernel.h"
Cohesion: 0.27
Nodes (20): along(), evaluate(), finish_radial(), foot_of(), is_patch(), lookup(), loosened(), nearby() (+12 more)

### Community 87 - "VoteWhy"
Cohesion: 0.25
Nodes (8): VoteWhy, kVoteArc, kVoteBox, kVoteCorner, kVoteFoot, kVoteLine, kVoteLink, kVoteWhys

### Community 88 - "engine.cpp"
Cohesion: 0.06
Nodes (46): SurfaceJob, Chosen, before, card, evaluator, Engine::create(), Engine::evaluate(), Engine::forget() (+38 more)

### Community 89 - "OnCard"
Cohesion: 0.06
Nodes (28): Driver, access, create, kind, map, release, reserve, step (+20 more)

### Community 90 - "Program"
Cohesion: 0.10
Nodes (18): Compiled, diagnostics, program, FaceSet, InstanceInfo, path, Program, bounds (+10 more)

### Community 91 - "PEdge"
Cohesion: 0.05
Nodes (41): FaceSet::Data, boxes, curves, edges, exact, faces, flip, info (+33 more)

### Community 92 - "brick_score.h"
Cohesion: 0.07
Nodes (17): Clock, main(), since(), Clock, Clock, Key, key(), main() (+9 more)

### Community 93 - "package.json"
Cohesion: 0.08
Nodes (29): packages, texts, dependencies, react@19.3.1, react-dom@19.3.1, three@0.187.0, devDependencies, esbuild@* (+21 more)

### Community 94 - "reader_test.cpp"
Cohesion: 0.10
Nodes (21): CurveKind, BSpline, Circle, Ellipse, Hyperbola, Line, Parabola, Unsupported (+13 more)

### Community 95 - "measure"
Cohesion: 0.13
Nodes (15): Foot, hi, lo, side, main(), measure(), nearest(), Query (+7 more)

### Community 96 - "BrickOptions"
Cohesion: 0.11
Nodes (15): BrickOptions, allow, cells, deepest, entries, far_error, margin, most_error (+7 more)

### Community 97 - "JsonValue"
Cohesion: 0.10
Nodes (22): add_motion(), list(), number(), number_or(), numbers(), Place, at, axis (+14 more)

### Community 98 - "Viewport"
Cohesion: 0.15
Nodes (4): Unpacked, Vec, glsl(), Viewport

### Community 99 - "Leaf"
Cohesion: 0.10
Nodes (22): FaceFrom, face, instance, source, Leaf, bounds, from, instance (+14 more)

### Community 100 - "Dump"
Cohesion: 0.22
Nodes (7): Dump, bytes_, edge_numbers_, hash_, next_edge_, next_vertex_, vertex_numbers_

### Community 101 - "sqr"
Cohesion: 0.06
Nodes (30): Kind, Box, Capsule, Complement, Cone, Cylinder, Difference, FaceSet (+22 more)

### Community 102 - "XFile"
Cohesion: 0.14
Nodes (16): add_file(), all_files(), expect_accounting(), expect_assembly(), expect_diagnostics(), expected_files(), GeneratedFile, TEST_P() (+8 more)

### Community 103 - "Elements"
Cohesion: 0.11
Nodes (15): Element, flipped, place, side, v, Elements, list_, Place (+7 more)

### Community 104 - "TriangleMesh"
Cohesion: 0.11
Nodes (14): TriangleMesh, points, triangles, Corners, seen_, finite(), read_binary(), read_stl() (+6 more)

### Community 105 - "P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`"
Cohesion: 0.29
Nodes (7): P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`, Pass criteria, Real files (criterion 22), Reported without a gate, Seeds, What exists, Where the tests are weaker than the spec asked, and what is not built

### Community 106 - "CurveT"
Cohesion: 0.13
Nodes (14): PartsT, curves, ends, faces, uses, Sink, size, to (+6 more)

### Community 107 - "data.ts"
Cohesion: 0.15
Nodes (27): Fingerprint, Issue, Patch, View, Branch, groupsOf(), hidden(), isOff() (+19 more)

### Community 108 - "Ring"
Cohesion: 0.12
Nodes (17): all_diagnostics(), Box, a, b, curve, text, circle(), count_at() (+9 more)

### Community 109 - "express_attrs.py"
Cohesion: 0.26
Nodes (9): cmd_check(), table_full(), cmd_show(), describe(), Entity, full_order(), main(), parse_schema() (+1 more)

### Community 110 - "Parser"
Cohesion: 0.27
Nodes (5): Parser, at_, line_, line_start_, text_

### Community 111 - "brick_score.h"
Cohesion: 0.07
Nodes (38): pose_of(), ask(), full_score(), is_open(), Later, ball, count, floor (+30 more)

### Community 112 - "browser.mjs"
Cohesion: 0.12
Nodes (24): choose(), click(), complaints, cutDone(), data, gpuShares(), has(), mouse() (+16 more)

### Community 113 - "KindRule"
Cohesion: 0.12
Nodes (15): Totals, closed_solids, edges, edges_by_kind, edges_not_measured, faces, faces_beyond_edges, faces_by_kind (+7 more)

### Community 114 - "reader_assembly.cpp"
Cohesion: 0.13
Nodes (13): inverse(), pair_key(), Reader::add_occurrence(), Reader::adopt(), Reader::build_part(), Reader::component_for_group(), Reader::component_for_product(), Reader::loose_solids() (+5 more)

### Community 115 - "Status"
Cohesion: 0.06
Nodes (29): Coverage, in_features, unrecognised, FaceCheck, bound_only, checked, covered, expect (+21 more)

### Community 116 - "Control"
Cohesion: 0.09
Nodes (30): Control, w, x, y, z, SurfacePoint, at, u (+22 more)

### Community 117 - "check"
Cohesion: 0.13
Nodes (20): any_same_way(), check(), check_shell(), distance_to(), join_vertices(), number(), parameter_of(), planar_area() (+12 more)

### Community 118 - "Sample"
Cohesion: 0.12
Nodes (17): Detail, closest, distance, field, has_closest, sample, Sample, error_bound (+9 more)

### Community 119 - "probe"
Cohesion: 0.31
Nodes (4): As built in step 2: probe, closest_point, slice_points and slice, all taking the compiled program, probe(), slice(), slice_points()

### Community 120 - "Anchors"
Cohesion: 0.12
Nodes (16): Anchors, count, err, far, kMost, x, CellSum, near (+8 more)

### Community 121 - "Surface"
Cohesion: 0.11
Nodes (16): Surface, farthest, limited, no_bound, normals, note, open, patch (+8 more)

### Community 122 - "impl_"
Cohesion: 0.08
Nodes (32): body_of(), id_json(), Model, bytes, id, load, mutex, name (+24 more)

### Community 123 - "Tally"
Cohesion: 0.18
Nodes (11): compare(), report(), Tally, in_gaps, points, redone, unknown, used (+3 more)

### Community 124 - "TEST"
Cohesion: 0.07
Nodes (14): Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census, P1.11: fg inspect and its stored reports, with bounding boxes in mm, fg inspect run as a user starts it on four test models: the output equals the stored report byte for byte and the exit code says whether there are errors, below(), corrupt(), read_file(), TEST(), model_names() (+6 more)

### Community 125 - "Checker"
Cohesion: 0.15
Nodes (12): same_cycle(), XCoEdge, edge, reversed, XFace, id, loops, same (+4 more)

### Community 126 - "C1: cusp test and sweep tests"
Cohesion: 0.13
Nodes (15): XPart, angle, curves, edges, faces, length, measured, name (+7 more)

### Community 127 - "FaceCheck"
Cohesion: 0.14
Nodes (12): basis(), Form, degree, knots, name, points, same_sense, t0 (+4 more)

### Community 128 - "TEST"
Cohesion: 0.13
Nodes (6): file_label(), import(), read_file(), spline_surface(), TEST(), with_spline_surface()

### Community 129 - "Diagnostics"
Cohesion: 0.06
Nodes (28): Diagnostic, code, effect, entity_id, entity_type, line, message, severity (+20 more)

### Community 130 - "Closest"
Cohesion: 0.07
Nodes (27): name(), Named, face, feature, info, node, occurrence, owner (+19 more)

### Community 131 - "Formula"
Cohesion: 0.10
Nodes (20): Formula, cell, centre, edges, From, face, leaf, grown (+12 more)

### Community 132 - "Engine"
Cohesion: 0.04
Nodes (56): BrickTimes, kernel, total, TakePoses, BrickEngine::build(), BrickEngine::create(), BrickEngine::empty(), BrickEngine::join() (+48 more)

### Community 133 - "View"
Cohesion: 0.09
Nodes (23): Cell, count, error, first, side, x, y, z (+15 more)

### Community 134 - "Box3"
Cohesion: 0.14
Nodes (14): XShell, boundary, closed, e, f, faces, genus, id (+6 more)

### Community 135 - "FileInfo"
Cohesion: 0.06
Nodes (35): Assembly, components, roots, Component, children, name, part, source (+27 more)

### Community 136 - "Writer"
Cohesion: 0.20
Nodes (4): real(), extrusion(), rational_curve(), Writer

### Community 137 - "JobContext"
Cohesion: 0.07
Nodes (20): frame_of(), Simulator, cards_, gpu_, lost_, motions_, mutex_, Solid (+12 more)

### Community 138 - "expect_part"
Cohesion: 0.21
Nodes (11): by_entity(), expect_geometry(), expect_part(), expect_vec(), is_zero(), scale_of(), within_ulp(), XV3 (+3 more)

### Community 139 - "FaceSet::Data"
Cohesion: 0.15
Nodes (12): XGeo, id, kind, o, params, x, y, z (+4 more)

### Community 140 - "V3"
Cohesion: 0.21
Nodes (15): Near, dist, w, y, cross(), dot(), norm(), operator+() (+7 more)

### Community 141 - "parse_json"
Cohesion: 0.16
Nodes (9): JsonError, column, line, message, JsonLimits, max_bytes, max_depth, JsonValue::get() (+1 more)

### Community 142 - "CardBudget"
Cohesion: 0.06
Nodes (30): CardBudget, allowed_, building, from_, mutex_, taken_, DesignBricks, budget_ (+22 more)

### Community 143 - "__init__.py"
Cohesion: 0.16
Nodes (4): _doubles(), Engine, _said(), Scene

### Community 144 - "view_slices.cpp"
Cohesion: 0.13
Nodes (17): Slices, A distance is drawn only between four certified samples; a value that is not certified is the engine's guess and is drawn chequered, A slice has four layers: distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown), The read-out under the pointer: point, distance, error bound, status, and the part and face or the graph node that is nearest, Slices: cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them, base64(), evaluate_slices(), list (+9 more)

### Community 145 - "Cutter"
Cohesion: 0.17
Nodes (10): Key, Cutter, index_, kNone, labels_, place_of_, places_, split_ (+2 more)

### Community 146 - "TEST"
Cohesion: 0.12
Nodes (7): box(), codes(), has(), kinds(), sides(), sphere(), TEST()

### Community 147 - "FG_HOT"
Cohesion: 0.31
Nodes (20): abs_of(), active_in(), along_cone(), around_low_end(), beside(), beyond(), distance(), foot_on() (+12 more)

### Community 148 - "FormulaEvaluator"
Cohesion: 0.07
Nodes (14): FormulaEvaluator::use(), FormulaEvaluator, card_, exact_, faces_, formula_, id_, mutex_ (+6 more)

### Community 149 - "Inst"
Cohesion: 0.11
Nodes (23): Reader::rep_has_item(), Inst, read(), Reader::diag(), Reader::enum_text(), Reader::follow(), Reader::follow_item(), Reader::follow_optional() (+15 more)

### Community 150 - "load_model"
Cohesion: 0.14
Nodes (13): edited(), load_model(), overlap_check(), text_of(), EngineConfig, gpu, gpu_memory, overlap_check (+5 more)

### Community 151 - "face_set_build.cpp"
Cohesion: 0.06
Nodes (40): Dir2, c, s, apex_side(), ApexSide, in, arc_between(), Builder (+32 more)

### Community 152 - "compile.cpp"
Cohesion: 0.13
Nodes (15): LeafRange, lower_ok, upper_ok, value, finish_placement(), is_primitive(), leaf_eval(), leaf_range() (+7 more)

### Community 153 - "PatchSolver"
Cohesion: 0.06
Nodes (35): Item 5. Every public file with today's engine, PatchFoot, at, hi, lo, normal, side, u (+27 more)

### Community 154 - "OwnVectors"
Cohesion: 0.10
Nodes (16): OwnVectors, origin, pointers, reach, spare, Pointer, tag, v (+8 more)

### Community 155 - "PatchTracer"
Cohesion: 0.11
Nodes (19): BoundaryRun, at, steps, PatchTracer, closed_, hi_, lo_, near_ (+11 more)

### Community 156 - "shape_test.cpp"
Cohesion: 0.18
Nodes (4): brute(), sample_files(), TEST(), top_folder()

### Community 157 - "Filler"
Cohesion: 0.09
Nodes (31): bend(), chain_of(), Corner, left, corners_of(), cusp_side(), Filler, chains_ (+23 more)

### Community 158 - "PatchRay"
Cohesion: 0.07
Nodes (28): PatchCrossing, at, in, side, t, PatchFace::crossings(), PatchRay, budget_ (+20 more)

### Community 159 - "Edge"
Cohesion: 0.14
Nodes (22): dot(), Edge, at, edge_at(), axis, cos, face, into (+14 more)

### Community 160 - "FaceSum"
Cohesion: 0.20
Nodes (10): FaceSum, limit, lower, lowest, ok, own, q, told (+2 more)

### Community 161 - "TEST"
Cohesion: 0.10
Nodes (7): import_step(), loaded(), code_of(), mirrored(), model_of(), stretched(), TEST()

### Community 162 - "run"
Cohesion: 0.08
Nodes (25): dump(), main(), make_points(), make_runs(), near_points(), run(), Runs, body (+17 more)

### Community 163 - "prim/formula.h"
Cohesion: 0.21
Nodes (29): at_least(), close_look(), evaluate(), exact_sum(), finish(), in_space(), inside(), into() (+21 more)

### Community 164 - "XSolid"
Cohesion: 0.25
Nodes (8): Shape, Box, Capsule, Cone, Cylinder, Plane, Sphere, Torus

### Community 165 - "first"
Cohesion: 0.25
Nodes (8): XEdge, curve, id, same, t0, t1, v0, v1

### Community 166 - "Share"
Cohesion: 0.29
Nodes (3): Model, edits, scene

### Community 167 - "Job"
Cohesion: 0.10
Nodes (9): As built in step 2: the facade is interface 0.2.0 and there is no Project yet, EvalJob, Job, core_, LoadJob, SimulateJob, EvalJob::gpu(), Job::cancel() (+1 more)

### Community 168 - "The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces"
Cohesion: 0.04
Nodes (73): Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins), Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only, Certify::Exact: a failed check escalates to a branch-and-bound closest-point search, Distance classes (section 3.2): EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound, Closest point on an edge curve: line and circle in closed form, ellipse by an interval-isolated quartic, Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status, Distance to one trimmed face: the interior term (foot points) and the boundary term (edges), Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box (+65 more)

### Community 169 - "part21.cpp"
Cohesion: 0.23
Nodes (8): is_digit(), is_ignored(), is_letter(), is_lower(), is_upper(), NameEq, parse_exchange_file(), to_upper()

### Community 170 - "Part"
Cohesion: 0.14
Nodes (13): Part, check, model, name, source, stated_tolerance, units, Units (+5 more)

### Community 171 - "map_pack"
Cohesion: 0.19
Nodes (9): Pack, arrays_, data_, add_samples(), gpu_json(), map_pack(), singles(), slice_pack() (+1 more)

### Community 172 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.29
Nodes (7): XSolid, box_max, box_min, has_box, id, name, shells

### Community 173 - "Process decisions (P1 to P9)"
Cohesion: 0.15
Nodes (8): Process decisions (P1 to P9), D1: the text of the ISO STEP standards was not obtained; what could not be verified, Legal and licensing rules (brief section 7), Koch et al. 2019: ABC, a big CAD model dataset, P1 criterion 12: every real file under samples/ loads, Sources for the format: public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files, Layer 2: what the entities mean, a table of entity types and attribute orders, The tests are told where samples/ and the test data live

### Community 175 - "TEST"
Cohesion: 0.06
Nodes (10): expect_honest(), half_width(), magnitude(), refit_edges(), Star, corner, hole, kHalf (+2 more)

### Community 176 - "Kind"
Cohesion: 0.22
Nodes (7): Kind, count, files, ignored, reported, treatment, used

### Community 177 - "shell_test.cpp"
Cohesion: 0.09
Nodes (11): expect_distance(), in_box(), in_disc(), same(), TEST(), Touching, touching(), at (+3 more)

### Community 178 - "scene_support.h"
Cohesion: 0.04
Nodes (45): NodeId, v, Shape, features, graph, root, compile(), Graph::without_node() (+37 more)

### Community 179 - "Builder"
Cohesion: 0.07
Nodes (27): Builder, asks_, cell_of_, cells_, corner_of_, corners_, crossings_, elements_ (+19 more)

### Community 180 - "RayHit"
Cohesion: 0.12
Nodes (15): RayHit, certain, hit, point, sample, started_inside, steps, t (+7 more)

### Community 181 - ".range_of"
Cohesion: 0.40
Nodes (4): Answer, Outcome, Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?, Source Nodes

### Community 182 - "Fine"
Cohesion: 0.15
Nodes (11): Fine, error, face_at, mid, names, parts, FineVote, fine (+3 more)

### Community 183 - "Scene"
Cohesion: 0.04
Nodes (45): As built in step 2: an import becomes one field, api::Scene, DesignFaces, design_, made_, mutex_, tried_, why_, Memory (+37 more)

### Community 184 - "harness.cpp"
Cohesion: 0.10
Nodes (9): main(), open_browser(), Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document, M0 pass criteria: a clean build and passing tests on both presets, an empty benchmark document, the format check, Version, major_version, minor_version, patch_version (+1 more)

### Community 185 - "ivec.h"
Cohesion: 0.20
Nodes (4): Clock, Basis, b, cell()

### Community 186 - "check"
Cohesion: 0.25
Nodes (4): check(), fingerprint(), shape(), short_number()

### Community 187 - "Ref"
Cohesion: 0.11
Nodes (13): Brute, distance, brute_nearest(), t, Ref, at, first, pieces (+5 more)

### Community 188 - "Leaf"
Cohesion: 0.07
Nodes (26): Leaf, box, cut, first, u0, u1, v0, v1 (+18 more)

### Community 189 - "LeftBy"
Cohesion: 0.13
Nodes (15): LeftBy, box, dark, exact, failed, no_list, nothing, outside (+7 more)

### Community 190 - "patch.cpp"
Cohesion: 0.16
Nodes (24): boundary_corners(), boundary_points(), cuts_of(), ellipse(), from_extrusion(), from_revolution(), from_spline(), keep_one_stretch() (+16 more)

### Community 192 - "compilerOptions"
Cohesion: 0.12
Nodes (15): compilerOptions, allowImportingTsExtensions, jsx, lib, module, moduleResolution, noEmit, noUncheckedIndexedAccess (+7 more)

### Community 193 - "Found"
Cohesion: 0.28
Nodes (6): Found, curve, edge, model, one_edge(), one_spline_edge()

### Community 194 - "SimulationResult"
Cohesion: 0.05
Nodes (38): Motions, body, poses, runs, MotionScore, patch, score, what (+30 more)

### Community 195 - "Quick"
Cohesion: 0.12
Nodes (11): Quick, asked, exact, exact_by_edges, formula, map, most, other_bits (+3 more)

### Community 196 - "Sha256"
Cohesion: 0.11
Nodes (11): Digest, Sha256, buffer_, bytes_, filled_, state_, clear, sha256() (+3 more)

### Community 197 - "Serialization: one canonical JSON document that always produces the same bytes"
Cohesion: 0.29
Nodes (6): As built in step 2b: the canonical JSON document is the shape file; diff and the store for imported data are not built yet, Serialization: one canonical JSON document that always produces the same bytes, Part 2b: fields without STEP, the shape file; 321 of 321 tests pass on both compilers, Added to step 2 on 2026-12-05: part 2a (slimmed P2 with slices), 2b (fields without STEP), 2c (the feature layer), Part 2b, fields without STEP: a shape file that fg probe and fg view accept; it is the graph's own canonical JSON, Part 2b is done: a shape can be written as a file without STEP; fg probe and fg view take a shape file

### Community 198 - "NearT"
Cohesion: 0.40
Nodes (5): NearT, dist, on, w, x

### Community 199 - "write_parts"
Cohesion: 0.11
Nodes (10): overlapping_boxes_solid(), Shape, single(), Units, write_assembly(), write_parts(), bspline_surface(), single_unbalanced() (+2 more)

### Community 201 - "Profile"
Cohesion: 0.18
Nodes (17): along(), arc_frame(), draw_out(), drawn_out(), in_plane(), Profile, corners, inside (+9 more)

### Community 202 - "BrickEngine"
Cohesion: 0.18
Nodes (7): BrickEngine::build(), BrickEngine::create(), BrickEngine::empty(), BrickEngine::join(), free_memory(), pinned(), short_of_memory()

### Community 203 - "Kind"
Cohesion: 0.17
Nodes (12): Kind, kCircle, kCone, kCylinder, kDark, kLine, kPatch, kPlane (+4 more)

### Community 205 - "Span"
Cohesion: 0.50
Nodes (4): Span, kNone, kSome, kWhole

### Community 206 - "Step 5: the engine on the GPU"
Cohesion: 0.33
Nodes (6): Review of all three stages, Stage 1: preparing a part, Stage 2: simulations on the GPU, Stage 3: the commands, and every solid of a file, Step 5: the engine on the GPU, Where the time goes

### Community 207 - ".get"
Cohesion: 0.18
Nodes (8): CardBudget::CardBudget(), Clock, GpuEvaluator::batch(), use, megabytes(), room_in_process(), room_on_card(), table_bytes()

### Community 208 - "Flag"
Cohesion: 0.22
Nodes (9): Flag, kArcHalf, kArcMajor, kArcMask, kArcMinor, kDirect, kLoose, kPastEnd (+1 more)

### Community 209 - "Why"
Cohesion: 0.20
Nodes (10): Why, kBoxNear, kDarkNear, kNoList, kNoSide, kNothing, kOutsideCube, kTogether (+2 more)

### Community 210 - "PatchExport"
Cohesion: 0.16
Nodes (11): dot(), PatchExport, Box, hi, lo, Cubic, c, kDeepest (+3 more)

### Community 211 - "SlowOnOneSide"
Cohesion: 0.08
Nodes (13): Watch, last, patches, points, seconds, Evaluator, cut_at_faces(), SlowOnOneSide (+5 more)

### Community 212 - "ByteSource"
Cohesion: 0.06
Nodes (24): P1.10: engine facade, importer registry, import as a job, Engine, config_, keeper_, simulator_, GpuKeeper, ImporterRegistry, importers_ (+16 more)

### Community 214 - "Step"
Cohesion: 0.14
Nodes (13): Step, at, flip, k, off, op, open, rest (+5 more)

### Community 215 - "FileSource"
Cohesion: 0.14
Nodes (6): FileSource, file_, MemorySource, bytes_, FileSource::read_at(), MemorySource::read_at()

### Community 216 - "ValueKind"
Cohesion: 0.17
Nodes (12): ValueKind, Binary, Derived, Enum, Integer, List, Omitted, Other (+4 more)

### Community 217 - ".run"
Cohesion: 0.17
Nodes (4): part_of(), size, meet(), unit()

### Community 218 - "TEST"
Cohesion: 0.12
Nodes (3): design(), points_around(), TEST()

### Community 219 - "bezier_test.cpp"
Cohesion: 0.17
Nodes (18): circle_spline(), curve(), hyperbola_ref(), parabola_ref(), query_point(), random_direction(), random_frame(), random_spline() (+10 more)

### Community 220 - "Step 4: the GPU speed check"
Cohesion: 0.33
Nodes (5): Not in this step, Pass marks, Points and parts, Step 4: the GPU speed check, What is compared

### Community 221 - "DesignEvaluator"
Cohesion: 0.10
Nodes (15): EvalOptions, certify, every_solid, exact_budget, exact_tolerance_mm, gradient, within_mm, DesignEvaluator (+7 more)

### Community 222 - "TEST"
Cohesion: 0.13
Nodes (3): codes(), ops(), TEST()

### Community 223 - "Answer"
Cohesion: 0.20
Nodes (13): answer_at(), from_box(), into(), lookup(), Placed, hi, lo, more (+5 more)

### Community 224 - "Term"
Cohesion: 0.07
Nodes (39): along(), Builder, pieces, solids, too_many, collect(), Counter, frame (+31 more)

### Community 225 - "algorithm"
Cohesion: 0.16
Nodes (3): A narrow break-out can be missed: holes of 30.01 and 30.05 mm in the 30 mm block are called ok, 30.2 mm is reported as changed, scene_of(), ScenePtr

### Community 226 - "Side"
Cohesion: 0.40
Nodes (5): Side, kAllRedo, kInside, kOpen, kOutside

### Community 227 - "Vote"
Cohesion: 0.40
Nodes (5): Vote, kBeside, kIn, kOut, kUnsure

### Community 228 - "engine_race.cpp"
Cohesion: 0.36
Nodes (7): Clock, main(), make_points(), middle_of_three(), once(), processor(), read_points()

### Community 229 - "Maker"
Cohesion: 0.27
Nodes (4): make_formula(), Maker, bounded_, shape_of()

### Community 230 - "IAffine"
Cohesion: 0.18
Nodes (12): Placement, back, g, identity, stretch, to_local, IAffine, c (+4 more)

### Community 231 - "State"
Cohesion: 0.40
Nodes (5): State, kAskReference, kCertified, kSideOpen, kUnknown

### Community 232 - "Level"
Cohesion: 0.12
Nodes (16): Level, block, cells, face, face0, place, upper, use (+8 more)

### Community 233 - "Fingerprint"
Cohesion: 0.29
Nodes (6): Fingerprint, code, complete, formula, missing, place

### Community 234 - "string"
Cohesion: 0.39
Nodes (6): data(), fresh_folder(), json_number(), read_file(), shape(), without_a_box()

### Community 235 - "Tables"
Cohesion: 0.11
Nodes (16): Tables, curves, curves32, ends, entries, face_at, faces, faces32 (+8 more)

### Community 236 - "string"
Cohesion: 0.28
Nodes (5): load(), load_path(), Loaded, engine, scene

### Community 237 - "XDiag"
Cohesion: 0.40
Nodes (5): XDiag, code, id, line, n

### Community 238 - "Loaded"
Cohesion: 0.15
Nodes (12): at(), Loaded, box, cloud, diagnostics, file, model, program (+4 more)

### Community 239 - "ExchangeFile"
Cohesion: 0.06
Nodes (34): ExchangeFile, cancelled, complete, data_sections, header, header_records, id_index, instances (+26 more)

### Community 241 - "GpuUse"
Cohesion: 0.15
Nodes (12): GpuUse, asking, device, groups, left, left_by, memory, needed (+4 more)

### Community 242 - "Frustum"
Cohesion: 0.23
Nodes (8): Frustum, angle, apex, axis, base, halves, height, name

### Community 243 - "fingerprint_text.cpp"
Cohesion: 0.22
Nodes (22): edge_text(), equation_text(), fine(), knots_ok(), mm(), number(), place(), plain() (+14 more)

### Community 245 - "Part"
Cohesion: 0.06
Nodes (32): Node, child, hi, lo, Part, centre, nodes, pieces (+24 more)

### Community 246 - "Box3"
Cohesion: 0.20
Nodes (5): digest_of(), points_around(), put(), TEST(), update_wanted()

### Community 247 - "Instr"
Cohesion: 0.15
Nodes (13): Instr, a, b, c, op, Op, Leaf, Max (+5 more)

### Community 248 - "data.ts"
Cohesion: 0.10
Nodes (30): App(), close(), api, ask(), CLOSED, finished(), JobStatus, json() (+22 more)

### Community 249 - "Type"
Cohesion: 0.29
Nodes (7): Type, Array, Bool, Null, Number, Object, String

### Community 250 - "SurfaceOptions"
Cohesion: 0.18
Nodes (8): SurfaceOptions, first_picture, max_cells, on_round, picture_every, tolerance, extract(), since()

### Community 251 - "Header"
Cohesion: 0.15
Nodes (11): Header, author, authorization, description, implementation_level, name, organization, originating_system (+3 more)

### Community 252 - "Workspace"
Cohesion: 0.13
Nodes (14): css(), niceStep(), readPoint(), drawingOf(), reason(), Scale(), Swatch(), Workspace() (+6 more)

### Community 253 - "Hint"
Cohesion: 0.14
Nodes (14): grown(), Hint, e, has, line, lo, main, other (+6 more)

### Community 254 - "TEST"
Cohesion: 0.09
Nodes (12): everything(), Formula, i_, p_, text_, Part, graph, part_of() (+4 more)

### Community 255 - "History"
Cohesion: 0.05
Nodes (36): AddDatum, datum, AddNode, node, Command, DeclareFeature, feature, History (+28 more)

### Community 256 - "run_benchmarks"
Cohesion: 0.27
Nodes (8): Benchmark, body, name, is_selected(), Registry, benchmarks_, run(), run_benchmarks()

### Community 257 - "run.ps1"
Cohesion: 0.28
Nodes (13): Average(), Get-Lead(), Limit-Processor(), Measure-Gpu(), Measure-Processor(), Measure-Race(), Num(), Rate() (+5 more)

### Community 258 - "CurveT"
Cohesion: 0.12
Nodes (16): CurveT, err, fat, flags, hi, kind, len, lo (+8 more)

### Community 259 - "brep/fingerprint.cpp"
Cohesion: 0.33
Nodes (7): code_of(), fingerprint(), in_frame(), pointers_of(), seams_of(), seen_from(), upper_half()

### Community 260 - "Pieces"
Cohesion: 0.12
Nodes (12): cut_into_pieces(), PartOfFace, box, error, tree, Pieces, all, nodes (+4 more)

### Community 261 - "Curve"
Cohesion: 0.17
Nodes (10): Curve, a, b, bezier, closed, f, hi, kind (+2 more)

### Community 262 - "TestImporter"
Cohesion: 0.20
Nodes (6): Seen, cancelled, finished, started, TestImporter, seen_

### Community 263 - "Field"
Cohesion: 0.10
Nodes (16): Certify, Exact, None, Witness, Field, certified_, Hash, kFirst (+8 more)

### Community 264 - "FaceSetInfo"
Cohesion: 0.06
Nodes (30): FaceSetInfo, bound_only, bounds, closed, crossing, exact, faces, freeform (+22 more)

### Community 265 - "time"
Cohesion: 0.24
Nodes (4): ask(), occt_open(), worker(), main()

### Community 266 - "Options"
Cohesion: 0.18
Nodes (11): Options, commit, filter, list, out_path, repetitions, parse_arguments(), ParseOutcome (+3 more)

### Community 267 - "interval_test.cpp"
Cohesion: 0.35
Nodes (9): encloses(), Exact, err_sign, exact_product(), exact_quotient(), rounded, exact_sqrt(), exact_sum() (+1 more)

### Community 269 - "FaceT"
Cohesion: 0.12
Nodes (16): FaceT, big, c1, count, err, first, hi, kind (+8 more)

### Community 270 - "Range"
Cohesion: 0.67
Nodes (3): Range, hi, lo

### Community 271 - "V"
Cohesion: 0.14
Nodes (14): Foot, at, face, out, Near, e, face, hair (+6 more)

### Community 272 - "Phase 2: cuts, and CAM for the shop floor"
Cohesion: 0.18
Nodes (11): #13. Calibrated tool twin with two envelopes, #14. G-code certifier before cycle start, with crash attribution, #15. Cutter offsets for general cutters, by convex support functions, #16. CAD and CAM integrals with bounds, #17. Tools that do not spin, and force waves per flute, C1. Cusp test and the tool-sweep tests, C2. Guaranteed interval culling for tool sweeps, C3. Cut playback, 3-axis and 3+2 (+3 more)

### Community 273 - "Op"
Cohesion: 0.29
Nodes (7): Op, kLoad, kMaxLeaf, kMaxTop, kMinLeaf, kMinTop, kOffset

### Community 274 - "The items"
Cohesion: 0.17
Nodes (11): 1. The viewer shares its memory fairly, and says how much it has, 2. Freeform points left to the processor, 3. Large parts reach the GPU, 4. The overlap check on every solid (A7), with the old way kept, 5. One run over all sample files with today's engine, 6. Larger assemblies, 7. Loose ends from the viewer fixes, 8. Report and documents (+3 more)

### Community 275 - "P6 report: hardening on real files"
Cohesion: 0.25
Nodes (7): Item 1. The viewer shares its memory, and says how much it has, Item 2. Freeform points left to the processor, Item 3. Large parts reach the GPU, Item 4. The overlap check on every solid, Item 6. Larger assemblies, Item 7. Loose ends, P6 report: hardening on real files

### Community 276 - "to_json"
Cohesion: 0.29
Nodes (5): append_key(), append_number(), append_string(), peak_memory_bytes(), to_json()

### Community 277 - "View"
Cohesion: 0.10
Nodes (19): ask(), cross(), cross2(), answer(), Clock, evaluate(), In, kMaybe (+11 more)

### Community 278 - "Curve"
Cohesion: 0.14
Nodes (12): Split, slope, t, add(), key_of(), Memory::Impl, cuts, Kept (+4 more)

### Community 280 - "view"
Cohesion: 0.13
Nodes (14): Viewed, edges, errors, faces, faces_not_exact, file, not_drawn, note (+6 more)

### Community 282 - "References: prior art, what fieldgeom takes from it, and where it differs"
Cohesion: 0.20
Nodes (10): 1. Interval and affine evaluation of implicit surfaces, and proofs about topology, 2. Implicit compilers, pruning of tapes over space, and tracing a surface directly, 3. Rays through CSG in closed form: spans and single hits, 4. Occupancy structures on the GPU, and oriented surface primitives, 5. Geometry as code, relations between bodies, and differentiable function representation, 6. Calculus for CAD and CAM, contouring, baselines for measuring, and tool standards, Citations corrected, Credit, and what is fieldgeom's own (+2 more)

### Community 283 - "Piece"
Cohesion: 0.20
Nodes (9): Crossing, at, certain, piece, Piece, box, degree, first (+1 more)

### Community 284 - "Reader::unit_factor"
Cohesion: 0.24
Nodes (6): Context, stated, units, lower(), Reader::unit_factor(), si_exponent()

### Community 285 - "State"
Cohesion: 0.50
Nodes (4): State, kExact, kNothing, kSide

### Community 286 - "search"
Cohesion: 0.19
Nodes (5): Memory, all, bad, search(), since()

### Community 287 - "Plan: the eleven fixes from the test of the web viewer"
Cohesion: 0.33
Nodes (5): Commands, Plan: the eleven fixes from the test of the web viewer, Rules for the run, The table after each item, What to leave for the owner in the morning

### Community 288 - "View"
Cohesion: 0.11
Nodes (20): Active, load, run, all_steps(), Edge, map_cell(), map_end(), point() (+12 more)

### Community 289 - "Ran"
Cohesion: 0.32
Nodes (5): count(), next_text(), number_at(), run(), unbase64()

### Community 290 - "ToModel"
Cohesion: 0.14
Nodes (14): axis_json(), cone_ends(), curve_of(), edge_json(), face_json(), put(), surface_json(), sweep() (+6 more)

### Community 291 - "State"
Cohesion: 0.25
Nodes (7): State, best, count, hi, lo, open, side

### Community 292 - "Roadmap: every phase and step of the plan"
Cohesion: 0.20
Nodes (10): #10. Principal curvature on the winning leaf, and crease checks by Face ID, #11. Relations between bodies, and DFM queries, #12. Dual contouring with sharp edges from Face IDs (for utility and export meshes only), #8. Zero-mesh live surface: Plan A against Plan B, #9. Scan read-outs by status, and coverage per face in both directions, All steps in order, Phase 1.5: live surface without a mesh, inspection and DFM, Roadmap: every phase and step of the plan (+2 more)

### Community 293 - "MemoryUse"
Cohesion: 0.33
Nodes (4): MemoryUse, allowed, from, used

### Community 294 - "vector"
Cohesion: 0.13
Nodes (5): Clock, main(), since(), Clock, Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one

### Community 295 - "Ran"
Cohesion: 0.50
Nodes (4): Ran, code, err, out

### Community 296 - "Answer"
Cohesion: 0.22
Nodes (9): Answer, bound, face, gx, gy, gz, solid, state (+1 more)

### Community 297 - "random_part"
Cohesion: 0.29
Nodes (9): random_frame(), random_part(), random_scene(), random_tree(), SceneOptions, complements, offsets, planes (+1 more)

### Community 298 - "Crossing"
Cohesion: 0.20
Nodes (9): Triangle, c, crossing, suspect, Crossing, cells, n, p (+1 more)

### Community 299 - "Table"
Cohesion: 0.22
Nodes (6): Table, model, program, seconds, solid, why

### Community 300 - "Damage"
Cohesion: 0.22
Nodes (7): Damage, code, data, id, line, name, remain

### Community 301 - "SurfaceTimes"
Cohesion: 0.22
Nodes (9): SurfaceTimes, check, corners, crossings, field, grow, rounds, triangles (+1 more)

### Community 302 - "Look"
Cohesion: 0.50
Nodes (4): Look, kAll, kEdges, kQuick

### Community 303 - "Answer"
Cohesion: 0.22
Nodes (9): Answer, face, gx, gy, gz, hi, lo, state (+1 more)

### Community 306 - "Runbook: the web viewer"
Cohesion: 0.25
Nodes (7): Build it, Runbook: the web viewer, Share it on the local network, Start it, Two more options, What to try, When something is wrong

### Community 307 - "E7: a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered"
Cohesion: 0.29
Nodes (5): As built in part 2d: a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered, The widest certified bound comes from the files' own gaps: one NIST file's fitted edge misses its sphere by 0.0506 mm, and the whole solid then has a bound of 0.101 mm, Criterion 34 passes: four spoiled files leave two faces bound-only with the reason named; on a flat face a curve without sound numbers leaves the whole solid unanswered, Part 2d, weaker than asked and not built: a refused curve can cost the whole solid, one tolerance for a solid, the torus rule is my own argument, a near-degenerate hyperbola is refused, nothing compared with another CAD system, P2 criterion 34, refusals: a negative weight, decreasing knots, a degree above the limit or missing data leave the faces bound-only with the reason named

### Community 308 - "FootF"
Cohesion: 0.29
Nodes (7): FootF, n, off, s, sense, stretch, valid

### Community 309 - "JobContext"
Cohesion: 0.06
Nodes (21): FaceSetOptions, overlap, JobContext, Share, from_, to_, build_scene(), describe() (+13 more)

### Community 310 - "Result"
Cohesion: 0.13
Nodes (16): Accuracy, bound_mm, error_mm, Context, Metric, name, unit, value (+8 more)

### Community 311 - "real_files_test.cpp"
Cohesion: 0.36
Nodes (4): A7: a closed shell that is not the boundary of a solid (faces cross or overlap) is still answered as certified: a known gap, found in three files of the BenchCAD edit set, Criterion 33 passes: 0 disagreements at 3,158,380 points; certified points on the 1,588 public files from 81.8% to 90.3%, fully certified files from 1,248 to 1,399, none lost, Why the remaining faces are not evaluated: 8,312 for their surface kind, 49 for an open boundary, 6 for a hyperbola that is all but two lines, 2 for an edge without a curve; none only for a B-spline curve or a parabola, P2 criterion 33, real files: 0 sign disagreements, every fully certified file still is, no face left out only because of an edge of these kinds

### Community 312 - "Freeform faces (item 3, P5)"
Cohesion: 0.25
Nodes (8): Freeform faces (item 3, P5), Later the same day, Speed, Springs that run through themselves, The checks, The three marks, The top of a dome, What is refused, with a reason

### Community 313 - "Phase 3: deeper engine"
Cohesion: 0.25
Nodes (8): #18. Interval-valued gradients for topological certification, #19. Exact Euclidean distance through Boolean cuts, by intersection-curve witnesses, #20. Composable Python layer: geometry as code, M4. Continuous 5-axis swept volumes, M5. Curve tracing and 3D constant engagement, M6. Accessibility and sequencing, M7. CAD modelling layer, Phase 3: deeper engine

### Community 314 - "Phase 4: the CAD/CAM product, built last"
Cohesion: 0.25
Nodes (8): #21. Derivatives by parameter, and Reynolds transport boundary integrals, #22. Meshes with a certified tolerance, and selective analytic STEP export, Phase 4: the CAD/CAM product, built last, Q1. CAD application, Q2. CAM application, Q3. Output: post-processors and G-code, Q4. Drawings and import, Q5. Inspection (CMM)

### Community 315 - "TEST"
Cohesion: 0.09
Nodes (17): Kind, Arc, Ray, Rim, Ruling, Tube, box(), Formula (+9 more)

### Community 316 - "Cell"
Cohesion: 0.25
Nodes (8): Cell, child, live, near, near_count, x, y, z

### Community 317 - "gen_step_fixtures.py"
Cohesion: 0.08
Nodes (23): compose(), cstr(), dump_geo(), dump_part(), edge_range(), emit_solid(), lengths(), flag() (+15 more)

### Community 318 - "FootT"
Cohesion: 0.33
Nodes (6): FootT, dist, ok, q, rho, stretch

### Community 319 - "PatchFootF"
Cohesion: 0.33
Nodes (6): PatchFootF, far, low, n, told, y

### Community 320 - "Frame3"
Cohesion: 0.07
Nodes (27): any_place(), placed(), Fingerprint, code, complete, equation, frame, missing (+19 more)

### Community 321 - "Hand"
Cohesion: 0.33
Nodes (5): Hand, k, p, shape, value

### Community 322 - "Interval"
Cohesion: 0.09
Nodes (54): Stretch, a, b, d0, d1, frame, kind, sweep (+46 more)

### Community 323 - "Fate"
Cohesion: 0.33
Nodes (6): Fate, count, error, side, split, words

### Community 324 - "Radial"
Cohesion: 0.40
Nodes (5): Radial, m, r, rho, up

### Community 325 - "impl_"
Cohesion: 0.10
Nodes (15): impl_, alone, alone_at, card, leaf, level, limit, mutex (+7 more)

### Community 327 - "walk"
Cohesion: 0.25
Nodes (5): Box, max, min, placed, walk()

### Community 328 - "Outline"
Cohesion: 0.29
Nodes (7): Outline, dp, dz, p, r, round, z

### Community 329 - "Spot"
Cohesion: 0.29
Nodes (7): Spot, at, u, uu, uv, v, vv

### Community 330 - "TrimNode"
Cohesion: 0.29
Nodes (7): TrimNode, band, child, count, first, hi, lo

### Community 331 - "Answer"
Cohesion: 0.14
Nodes (10): hi, lo, looks, open, side, Answer, ApiVersion, major (+2 more)

### Community 333 - "The formula of a design on the GPU"
Cohesion: 0.25
Nodes (8): Both methods, 2026-12-08, How it works, Simulated toolpaths, Single distances, The formula of a design on the GPU, The last 1%, 2026-12-08, The same test on an RTX 5070, What it does not do

### Community 334 - "LeafKind"
Cohesion: 0.05
Nodes (47): LeafKind, Box, Capsule, Cone, Cylinder, FaceSet, Plane, Revolve (+39 more)

### Community 335 - "ShortArc"
Cohesion: 0.20
Nodes (10): ShortArc, axis, box, centre, from, off, radius, to (+2 more)

### Community 337 - "State"
Cohesion: 0.40
Nodes (5): State, Ignored, Reported, Unseen, Used

### Community 338 - "OnPatch"
Cohesion: 0.67
Nodes (3): OnPatch, far, x

### Community 339 - "Axial"
Cohesion: 0.50
Nodes (4): Axial, flat, rho, up

### Community 340 - "Reason"
Cohesion: 0.67
Nodes (3): Reason, kTooCoarse, kTooLong

### Community 341 - "PatchSpot"
Cohesion: 0.29
Nodes (7): PatchSpot, at, u, uu, uv, v, vv

### Community 343 - "Arc"
Cohesion: 0.33
Nodes (6): Arc, a, b, frame, t0, t1

### Community 344 - "feature.h"
Cohesion: 0.10
Nodes (6): Commands as built in step 2c: eleven typed commands applied all or none, History holds whole shapes, no branches yet; the JSON command record comes with the service (P4), Features as built in step 2c: Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fg::graph, stored in the shape file; owner_of and resolve by name only; not built: recognition, datums from faces, names for split faces, the feature tree in the view, DesignFaces::DesignFaces(), FileSource::FileSource(), MemorySource::MemorySource(), Clock

### Community 345 - "Foot"
Cohesion: 0.33
Nodes (6): Foot, apex, distance, normal, point, side

### Community 346 - "Told"
Cohesion: 0.33
Nodes (6): Told, kAtEdge, kEdgeOpen, kHere, kNotHere, kOpenPiece

### Community 347 - "Sample"
Cohesion: 0.33
Nodes (5): Sample, closest, face, gradient, value

### Community 348 - "The eleven fixes from the test of the web viewer"
Cohesion: 0.33
Nodes (5): Item 9: why points go to the processor, The eleven fixes from the test of the web viewer, The table after each item, Where a drawing's time goes (item 8), Why `tests/data/determinism/field.txt` changed (items 1 and 5)

### Community 350 - "Kind"
Cohesion: 0.33
Nodes (6): Kind, Arc, Blob, BoxPart, Plane, Segment

### Community 351 - "Freeform faces on the GPU"
Cohesion: 0.33
Nodes (5): Freeform faces on the GPU, Result, 2026-12-08, Result, 2026-12-09 (viewer fixes, item 9), The search in the engine, The trial

### Community 352 - "Tally"
Cohesion: 0.33
Nodes (6): Tally, certified, failures, points, twin_certified, widest

### Community 354 - "TEST"
Cohesion: 0.05
Nodes (32): BSplineSurface, degree_u, degree_v, knots_u, knots_v, points, rows, weights (+24 more)

### Community 356 - "E7: a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered"
Cohesion: 0.12
Nodes (13): As built in step 2: the volume of a bound-only face is one box, A8: what is not evaluated yet besides B-splines, measured on 1,588 public files: hyperbola and parabola edges (36 files, in no plan item), surfaces of revolution (18, P5), faulty shells (66, P6), and nothing else: 1,195 of 1,195 clean files fully certified, Criterion 30 passes on both compilers with the same numbers: 100,000 points on 1,000 curves, widest distance interval 1.24e-9 mm; 104,072 certain crossings, 20.45% of planes with a place left unsure, Criterion 32 passes: 20 models at 100,000 points each; the cross hole's bound is 6.16e-5 mm for a measured gap of 1.54e-5 mm, the cut cone's 1.87e-12 mm, Criterion 35 passes: the digests of five new models written by MSVC are what clang-cl computes, Part 2d: edges on B-spline curves, hyperbolas and parabolas; 364 of 364 tests pass on both compilers; criteria 30 to 35 pass, P2 criterion 30, the curve kernel: the nearest point of such a curve and its crossings with a plane are enclosed, at 100,000 seeded points against a slow dense search, P2 criterion 32, twins: a cylinder with a cross hole and a cone cut by two planes give the same field as the same shapes made of primitives (+5 more)

### Community 357 - "Placement"
Cohesion: 0.50
Nodes (4): Placement, Failed, Ok, Unsupported

### Community 358 - "Fact"
Cohesion: 0.67
Nodes (3): Fact, kLower, kUpper

### Community 359 - "Nearest"
Cohesion: 0.40
Nodes (4): Nearest, distance, point, where

### Community 360 - "Kind"
Cohesion: 0.33
Nodes (6): Kind, kBall, kCone, kCylinder, kPlane, kRing

### Community 361 - "pick"
Cohesion: 0.70
Nodes (4): pick(), random_interval(), random_value(), unit()

### Community 362 - ".place"
Cohesion: 0.13
Nodes (14): BallNoseTool, holder_length, holder_miss, holder_radius, length, miss, radius, ToolBalls (+6 more)

### Community 363 - "Fault"
Cohesion: 0.40
Nodes (5): Fault, at, code, name, written

### Community 364 - "Range"
Cohesion: 0.50
Nodes (4): Range, middle, off, with

### Community 365 - "BuildInfo"
Cohesion: 0.50
Nodes (4): BuildInfo, build_type, compiler, library_version

### Community 366 - "EdgeKind"
Cohesion: 0.50
Nodes (4): EdgeKind, kArc, kLine, kSpace

### Community 367 - "Turn"
Cohesion: 0.50
Nodes (4): Turn, angle, st, u0

### Community 369 - "Sheet"
Cohesion: 0.33
Nodes (6): Sheet, count, flat, n, p, patch

### Community 373 - "Seen"
Cohesion: 0.33
Nodes (6): Seen, distance, normal, point, radius, toward

## Knowledge Gaps
- **2861 isolated node(s):** `max_nesting`, `begin_`, `end_`, `eof_`, `error_` (+2856 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 4298 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **24 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Finder` to `interactives/index.html`, `Inst`, `PFace`, `between`, `cstdint`, `docs/OPEN_QUESTIONS.md`, `Builder`, `SourceRef`, `Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties`, `PatchExport`, `TEST`, `Extent`, `Interval`, `Counter`, `Diagnostics Counts`, `mesh_test.cpp`, `TEST`, `report.cpp`, `reference.cpp`, `BSplineCurve`, `PatchFace`, `PFace`, `write_parts`, `Diagnostic Severity`, `TEST`, `TEST`, `job.cpp`, `Box3`, `TEST`, `reader_test.cpp`, `Extent`, `engine.cpp`, `Program`, `PEdge`, `brick_score.h`, `measure`, `BrickOptions`, `JsonValue`, `Leaf`, `Dump`, `Elements`, `TriangleMesh`, `Ring`, `brick_score.h`, `Control`, `check`, `Sample`, `probe`, `Surface`, `impl_`, `Tally`, `FaceCheck`, `Closest`, `Engine`, `expect_part`, `view_slices.cpp`, `Cutter`, `face_set_build.cpp`, `compile.cpp`, `PatchSolver`, `OwnVectors`, `PatchTracer`, `shape_test.cpp`, `Filler`, `PatchRay`, `TEST`, `run`, `map_pack`, `TEST`, `shell_test.cpp`, `scene_support.h`, `Builder`, `RayHit`, `Ref`, `patch.cpp`, `Quick`, `GpuEvaluator`, `Profile`, `PatchExport`, `SlowOnOneSide`, `Line`, `.run`, `TEST`, `bezier_test.cpp`, `DesignEvaluator`, `Term`, `engine_race.cpp`, `Loaded`, `Frustum`, `fingerprint_text.cpp`, `Box3`, `TEST`, `brep/fingerprint.cpp`, `Pieces`, `Curve`, `Field`, `FaceSetInfo`, `View`, `Curve`, `ToModel`, `Crossing`, `TEST`, `Frame3`, `Hand`, `Interval`, `walk`, `ShortArc`, `evaluate`, `Sample`, `TEST`, `Sheet`, `Seen`?**
  _High betweenness centrality (0.225) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Reader` (e.g. with `R3: a saved view (draughting model) places nothing` and `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields`) actually correct?**
  _`Reader` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `max_nesting`, `begin_`, `end_` to the rest of the system?**
  _2861 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.0812807881773399 - nodes in this community are weakly interconnected._
- **Why does `Engine` connect `Engine` to `View`, `CurveT`, `Plan`, `design_speed.cpp`, `CurveT`, `TrimNode`, `FaceT`, `Finder`, `brick_score.h`, `brick_engine.cu`, `face_set_build.cpp`, `OnCard`, `Patches`, `Score`?**
  _High betweenness centrality (0.053) - this node is a cross-community bridge._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.020618556701030927 - nodes in this community are weakly interconnected._
- **Why does `Reader` connect `report_test.cpp` to `Diagnostics`, `Parser`, `P4: upload and viewer, the first client of the engine API`, `Placement`, `Inst`, `The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces`, `Field`, `docs/OPEN_QUESTIONS.md`, `ExchangeFile`, `State`, `report.cpp`, `reader_assembly.cpp`, `ROADMAP.md`, `JobContext`, `Inst`, `Mapped`, `feature.h`, `Reader::unit_factor`?**
  _High betweenness centrality (0.048) - this node is a cross-community bridge._
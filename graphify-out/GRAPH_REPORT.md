# Graph Report - fieldgeom  (2026-12-07)

## Corpus Check
- 261 files · ~420,951 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 62 file(s) not represented in the graph (top: .stp 51, .cmake 6, (none) 4)

## Summary
- 6223 nodes · 15016 edges · 253 communities (241 shown, 12 thin omitted)
- Extraction: 89% EXTRACTED · 11% INFERRED · 0% AMBIGUOUS · INFERRED: 1667 edges (avg confidence: 0.87)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `8a668d4e`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Parser
- Parser
- P3: GPU evaluation
- Layers and modules (kernel, import, product, client) and their dependency order
- Exchange-File Records
- Obtained: 53 documents, sorted by first author, each title linked to where it can be read
- interactives/index.html
- Inst
- report_test.cpp
- Builder
- docs/OPEN_QUESTIONS.md
- brick_parts.h
- .hi
- TEST
- Graph
- B-rep Topology Types
- docs/ARCHITECTURE.md
- cstdint
- JsonValue
- docs/OPEN_QUESTIONS.md
- Fixture Solid Builders
- SourceRef
- Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties
- string
- graph/fingerprint.cpp
- PFace
- The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces
- Lowering
- Engine
- Score
- reader_test.cpp
- Part 2c: the feature layer; 335 of 335 tests pass on both compilers at the quick tier
- Reference documents and reading rules (brief section 11)
- KindInfo
- Extent
- TEST
- Tooling decisions (T1 to T12)
- Diagnostics Test Helpers
- express_attrs.py
- Batch
- Counter
- Diagnostics Counts
- C1: cusp test and sweep tests
- Scene
- Schema
- TEST
- M7: CAD modeling layer
- TEST
- Fixture Part Writers
- TEST
- reference.cpp
- FaceSetInfo
- TEST
- feature/check.cpp
- TEST
- Plan
- TEST
- PFace
- TEST
- Edge
- write_parts
- CensusEntry
- Diagnostic Severity
- P1: STEP reader (own, read-only)
- B-spline Forms
- Tables
- Ring
- JobContext
- Case
- TEST
- job.cpp
- brep/model.h
- LeafSample
- Job
- ImportResult
- TEST
- fg/main.cpp
- Line
- vector
- Dump
- Expected Geometry Data
- harness.cpp
- Box3
- Diagnostics
- TEST
- brick_kernel.h
- vector
- Engine
- OnThreads
- FaceName
- Dump
- TEST
- to_json
- reader_test.cpp
- grow
- docs/OPEN_QUESTIONS.md
- C3: cut playback, 3-axis and 3+2
- Damage Records
- Vec3
- plain_field
- sqr
- XFile
- Elements
- brick_engine.cu
- Real Files Tests
- PartsT
- Occurrence
- sqr
- harness.cpp
- string
- part21.cpp
- Occurrence
- KindRule
- Program
- Viewed
- PatchId
- check
- Sample
- .parse_param
- Anchors
- Surface
- Sha256
- History
- impl_
- Checker
- C1: cusp test and sweep tests
- FaceCheck
- TEST
- Level
- emit_solid
- Engine
- EvalOptions
- P1: STEP reader (own, read-only)
- Box3
- ImportResult
- Formula
- reader_test.cpp
- Named
- FaceSet::Data
- FaceT
- TEST
- Share
- FaceSetInfo
- .items
- Truth
- Field
- view_slices.cpp
- reader.cpp
- ByteSource
- Dump
- BrickEngine
- Result
- Vec3
- OwnVectors
- shape_test.cpp
- Point
- Severity
- engine.cpp
- FaceSum
- Damage
- run
- TEST
- XSolid
- first
- Share
- E7: a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered
- One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which
- Filler
- View
- PEdge
- Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?
- oracle_test.cpp
- Nearest
- run_benchmarks
- SignBy
- Hand
- .solve
- bricks_build.cpp
- vector
- .range_of
- Fine
- FootF
- Bricks
- State
- check
- Cell
- Shape
- Named
- Closest
- check_view.sh
- FileInfo
- FootT
- Fate
- Part 2c, the feature layer: records over the graph that say what a piece of geometry is; field-native, no B-rep
- NearT
- Step 3: the view, finished
- Curve
- Axial
- BrickEngine
- Kind
- Scratch
- Span
- Step 5: the engine on the GPU
- ShortArc
- Flag
- Why
- Reason
- Seen
- Slices
- VoteWhy
- CMakeLists.txt
- Options
- .run
- Hand
- Criterion 29 passes: thirteen SolidCraft parts at 1,000,000 points each, all within four standard errors, the worst 2.47
- load_model
- Step 4: the GPU speed check
- Crossing
- Diagnostic
- Answer
- Step 4: the GPU speed check
- Tally
- Side
- Vote
- plan_slices
- The fingerprint of a part
- Edge
- State
- Path
- Fingerprint
- Context
- E13: on a torus the probes are twelve fixed places and a short step to either side of the middle of every edge; found by four public NIST files where 10 small patches stayed unevaluated
- Link
- XDiag
- dump_part
- As built in part 2d: edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three rings test a torus face of any outline
- ScoreReport
- Placement
- source.cpp
- Radial
- Place
- BuildInfo
- LeafRange
- append_value
- .report_failure
- Parsed
- Level
- BrickTimes

## God Nodes (most connected - your core abstractions)
1. `Vec3` - 223 edges
2. `Reader` - 169 edges
3. `Graph` - 99 edges
4. `IVec3` - 93 edges
5. `Attrs` - 90 edges
6. `Interval` - 84 edges
7. `Parser` - 74 edges
8. `Frame3` - 66 edges
9. `NodeId` - 65 edges
10. `JsonWriter` - 64 edges

## Surprising Connections (you probably didn't know these)
- `H5: a shape file is told by its content (it starts with a brace), not by its name` --rationale_for--> `Engine::load()`  [INFERRED]
  docs/DECISIONS.md → src/api/engine.cpp
- `R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable` --rationale_for--> `Diagnostics`  [INFERRED]
  docs/DECISIONS.md → include/fieldgeom/core/diagnostic.h
- `check()` --implements--> `P1.7: validation and measured tolerance`  [INFERRED]
  src/brep/check.cpp → docs/TASKS.md
- `Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings` --semantically_similar_to--> `The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn`  [INFERRED] [semantically similar]
  README.md → docs/reports/P1.md
- `inspect()` --implements--> `Step 1: finish P1, with the edge view (fg inspect and fg view)`  [INFERRED]
  apps/fg/cli.cpp → docs/COST_PLAN.md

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

## Communities (253 total, 12 thin omitted)

### Community 0 - "Parser"
Cohesion: 0.08
Nodes (21): NameHash, Parser, begin_, end_, eof_, error_, error_line_, failed_ (+13 more)

### Community 1 - "Parser"
Cohesion: 0.02
Nodes (88): Attrs, axis, basis_curve, bound, bound_orientation, cfs_faces, circle_radius, closed_shell_element (+80 more)

### Community 2 - "P3: GPU evaluation"
Cohesion: 0.05
Nodes (87): Composition rules for distance classes: union, intersection, difference, offset, sweep, Distance classes (section 3.2): EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound, Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992, Inverted trajectory: the swept field is the smallest tool distance over the motion, Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle, Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell, What the reading changed, and what each source contributed (section 15), Fallback and independent check: ray crossing parity; the generalized winding number is the replacement (+79 more)

### Community 3 - "Layers and modules (kernel, import, product, client) and their dependency order"
Cohesion: 0.07
Nodes (40): Engine API (section 12): what product-ready from day one means in code, Field graph (section 3): nodes, parameters and ids, Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult, Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core, Layers and modules (kernel, import, product, client) and their dependency order, Module api (fg::api): engine facade, job system, importer and exporter registry, Client bindings (Python fieldgeom, P2): nanobind wrappers over the facade, Module brep (fg::brep): neutral B-rep data, topology validation, the face-set kernel (+32 more)

### Community 4 - "Exchange-File Records"
Cohesion: 0.05
Nodes (35): ExchangeFile, cancelled, complete, data_sections, header, header_records, id_index, instances (+27 more)

### Community 5 - "Obtained: 53 documents, sorted by first author, each title linked to where it can be read"
Cohesion: 0.06
Nodes (34): Node kinds: primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep, fg probe (planned): distance, sign, face and instance id, bound and status at a point, Step 4: GPU speed check at equal error bound, Caution: any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for, Each page sits in an iframe whose height follows a message (fgH) posted through shim.js, Part one: B-rep versus field (w01 to w05), Part three: fields through the whole stack (w11), Part two: CPU versus GPU (w06 to w10) (+26 more)

### Community 6 - "interactives/index.html"
Cohesion: 0.07
Nodes (48): Piece, box, degree, first, rational, PieceCurve, box, pieces (+40 more)

### Community 7 - "Inst"
Cohesion: 0.11
Nodes (32): P1.6: geometry and topology into brep::Model, Reader::add_occurrence(), Reader::build_part(), Reader::loose_solids(), Reader::not_a_representation(), Reader::placement_frame(), Reader::placement_from_mapped_item(), Reader::placement_from_relationship() (+24 more)

### Community 8 - "report_test.cpp"
Cohesion: 0.04
Nodes (31): pair_key(), Reader::adopt(), Reader::component_for_group(), Reader::component_for_product(), Reader, built_as_, built_stamp_, cancelled_ (+23 more)

### Community 9 - "Builder"
Cohesion: 0.08
Nodes (32): cross(), dot(), norm(), placed(), reach_of(), travel(), own_frame(), Builder (+24 more)

### Community 10 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.06
Nodes (35): Attrs::Attrs(), Reader::is(), Schema::get(), Ent, None, role, EntityInfo, ancestors (+27 more)

### Community 11 - "brick_parts.h"
Cohesion: 0.21
Nodes (31): across(), away(), axial(), beaten(), Corners, anchors, at, upper (+23 more)

### Community 12 - ".hi"
Cohesion: 0.12
Nodes (42): crossings(), point_at(), sign_of(), arc_between(), prepare_torus(), to_frame(), foot(), from_frame() (+34 more)

### Community 13 - "TEST"
Cohesion: 0.10
Nodes (10): block_with_hole(), compiled(), data(), must(), plate_with_two_holes(), same_bits(), status_of(), stored() (+2 more)

### Community 14 - "Graph"
Cohesion: 0.05
Nodes (46): Graph, next_node_, next_param_, NodeId, v, Param, id, name (+38 more)

### Community 15 - "B-rep Topology Types"
Cohesion: 0.05
Nodes (20): count(), data(), fresh_folder(), json_number(), load(), load_path(), Loaded, engine (+12 more)

### Community 16 - "docs/ARCHITECTURE.md"
Cohesion: 0.04
Nodes (51): Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token, GPU bricks and local frames (P3): data is re-expressed relative to the brick origin in float64, then rounded to FP32, Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU, Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash, The web application (section 13), Kill criterion after M3: stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, Milestones M0 to M7, Version 1: a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7 (+43 more)

### Community 17 - "cstdint"
Cohesion: 0.06
Nodes (42): A6: inside or outside by rays in a file with large gaps: a known limit, not a question for the user, Two defects were found by the check on real files and fixed, each with a test of its own, FaceSet, FaceSetQuery, hierarchy, rays_only, box_distance(), by_rays() (+34 more)

### Community 18 - "JsonValue"
Cohesion: 0.06
Nodes (38): JsonError, column, line, message, JsonLimits, max_bytes, max_depth, JsonValue (+30 more)

### Community 19 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.08
Nodes (24): JsonWriter, after_key_, levels_, out_, append_string(), json_string(), JsonWriter::before_value(), JsonWriter::begin_array() (+16 more)

### Community 20 - "Fixture Solid Builders"
Cohesion: 0.09
Nodes (28): CheckOptions, imported_samples, samples, sectors, seed, check(), Checker, leaves_ (+20 more)

### Community 21 - "SourceRef"
Cohesion: 0.09
Nodes (25): CoEdge, edge, reversed, Face, complete, loops, name, same_sense (+17 more)

### Community 22 - "Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties"
Cohesion: 0.09
Nodes (50): Tri, Maybe, No, Yes, clamp(), cross(), direction(), IVec3 (+42 more)

### Community 23 - "string"
Cohesion: 0.16
Nodes (19): box_solid(), bracket_solid(), cone_apex_solid(), cone_bare_apex_solid(), cross_hole_solid(), cut_cone_solid(), cut_cylinder_solid(), cylinder_solid() (+11 more)

### Community 24 - "graph/fingerprint.cpp"
Cohesion: 0.07
Nodes (40): along(), Builder, pieces, solids, too_many, collect(), Counter, frame (+32 more)

### Community 25 - "PFace"
Cohesion: 0.05
Nodes (39): FaceSet::Data, boxes, curves, edges, exact, faces, flip, info (+31 more)

### Community 26 - "The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces"
Cohesion: 0.05
Nodes (51): Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins), Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only, Certify::Exact: a failed check escalates to a branch-and-bound closest-point search, Closest point on an edge curve: line and circle in closed form, ellipse by an interval-isolated quartic, Distance to one trimmed face: the interior term (foot points) and the boundary term (edges), Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box, What a result from a face set promises: certified, with rounding, in-trim and tolerance terms, What the tests must show before the face set is relied on (section 4.11) (+43 more)

### Community 27 - "Lowering"
Cohesion: 0.10
Nodes (26): Resources, IAffine, c, m, then(), then_divide(), world_to_frame(), Context (+18 more)

### Community 28 - "Engine"
Cohesion: 0.11
Nodes (7): TakePoses, OnCard, Array, run_, kept_, kKept, since()

### Community 29 - "Score"
Cohesion: 0.05
Nodes (49): add_pose(), Ball, radius, x, y, z, full_score(), is_open() (+41 more)

### Community 30 - "reader_test.cpp"
Cohesion: 0.04
Nodes (53): Dir2, c, s, Stretch, a, b, d0, d1 (+45 more)

### Community 31 - "Part 2c: the feature layer; 335 of 335 tests pass on both compilers at the quick tier"
Cohesion: 0.12
Nodes (17): Criterion 24 passes: 9,348 and 7,503 slice samples of the two example shapes equal their probes in every bit, Criterion 25 passes: on the wall at most 2.6e-15 mm before and 5.3e-15 mm after the edit, 17,300 far points with 0 differing in any bit, undo gives the first file back byte for byte, Criterion 26 passes: the 35 mm hole reports changed (open on 24 of 72 sides) with where and remedy; 60 mm reports broken, Criterion 27 passes: waiting, missing and not found as stated; "wall" still resolves after the rebuild as a counterbored hole; 16 references, 0 by a guess, Criterion 28 passes: on eight models every face is in a feature or unrecognised, none in both and none in neither, Sign on two public cone-band STEP files (local): 102.881 mm3 against the known 102.625, 1.14 standard errors off, every answer certified, What exists after part 2c: features and datums in the shape file, eleven commands with undo, a state for every feature, coverage, fg features and --set, A narrow break-out can be missed: holes of 30.01 and 30.05 mm in the 30 mm block are called ok, 30.2 mm is reported as changed (+9 more)

### Community 32 - "Reference documents and reading rules (brief section 11)"
Cohesion: 0.08
Nodes (13): real(), Shape, single(), Units, write_assembly(), write_parts(), extrusion(), rational_curve() (+5 more)

### Community 33 - "KindInfo"
Cohesion: 0.33
Nodes (6): KindInfo, args, max_inputs, min_inputs, name, supported

### Community 34 - "Extent"
Cohesion: 0.06
Nodes (30): on_twin_surface(), Twin, g, root, as_splines(), ask_refused(), at(), Case (+22 more)

### Community 35 - "TEST"
Cohesion: 0.06
Nodes (22): Block, block, g, hole, part, block_with_hole(), TEST(), changes_sign_near() (+14 more)

### Community 36 - "Tooling decisions (T1 to T12)"
Cohesion: 0.09
Nodes (20): C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH, Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft, TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4), cpp-httplib (MIT, planned for the service in P4), GoogleTest 1.18.0 (BSD-3-Clause, tests only), Mongoose was checked and excluded (GPL version 2 or commercial), nanobind (BSD-3-Clause, planned for the Python bindings in P2), nlohmann/json (MIT, planned for the service and the project file) (+12 more)

### Community 37 - "Diagnostics Test Helpers"
Cohesion: 0.15
Nodes (24): add(), box_void_solid(), check_solid(), circle_as_spline(), cross(), slope(), curve_param(), curve_point() (+16 more)

### Community 38 - "express_attrs.py"
Cohesion: 0.07
Nodes (19): Process decisions (P1 to P9), D1: the text of the ISO STEP standards was not obtained; what could not be verified, Legal and licensing rules (brief section 7), Koch et al. 2019: ABC, a big CAD model dataset, P1 criterion 12: every real file under samples/ loads, Sources for the format: public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files, Layer 2: what the entities mean, a table of entity types and attribute orders, What an item's report contains (+11 more)

### Community 39 - "Batch"
Cohesion: 0.06
Nodes (36): Batch, cell, exact, face, face0, fate, item, item0 (+28 more)

### Community 41 - "Counter"
Cohesion: 0.10
Nodes (17): is_conic(), code_of(), Counter, edges_, frame_, reach_, to_, fingerprint() (+9 more)

### Community 42 - "Diagnostics Counts"
Cohesion: 0.06
Nodes (24): both(), compare(), load(), only(), Pair, leaf, solid, twin (+16 more)

### Community 43 - "C1: cusp test and sweep tests"
Cohesion: 0.14
Nodes (14): M1 was the closed-form cusp test, 0.6251 um, Hook C1 and C2: a sweep is a leaf with the move index as its instance; cells record the first move that cut them, C1: cusp test and sweep tests, Expected cusp height 0.6251 um for R = 2 mm and s = 100 um, Brute-force reference: surface samples are kept only where the composite field changes sign, What C1 builds: tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark, C1 proposed pass criteria: the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism, Expected cusp height: R - sqrt(R^2 - (s/2)^2) = 0.000625097686779504 mm (+6 more)

### Community 44 - "Scene"
Cohesion: 0.06
Nodes (28): As built in step 2: an import becomes one field, api::Scene, PatchInfo, face, has_face, known, part, path, root (+20 more)

### Community 45 - "Schema"
Cohesion: 0.06
Nodes (39): Face, face, owner, FaceName, number, origin, role, FaceOrigin (+31 more)

### Community 46 - "TEST"
Cohesion: 0.11
Nodes (19): distance_to_triangle(), distance_to_true(), draw(), Drawn, engine, scene, surface, farthest_drawn_point() (+11 more)

### Community 47 - "M7: CAD modeling layer"
Cohesion: 0.07
Nodes (32): Not given yet: a stable face name across re-imports, and names for the pieces of a split face, Question for the user: parametric feature history, API-first, or both?, Decisions made by the user (U1 to U17), C2: no STEP export in the product; a design leaves only as a mesh, a drawing or a toolpath, D2: four reference papers are still missing; none blocks a decision in Phase 1 or 2, D3: the review of libfive and nTop is still owed before M7, Hook M7: feature history as a view, sketch profiles, blends, mass properties, meshing, names for split faces, A design made in Q1 cannot be exported as STEP (+24 more)

### Community 48 - "TEST"
Cohesion: 0.07
Nodes (25): bricks_of(), Group, name, One, at, file, turn, solids (+17 more)

### Community 49 - "Fixture Part Writers"
Cohesion: 0.07
Nodes (33): DatumKind, Axis, Frame, Plane, Point, Expect, None, Ring (+25 more)

### Community 50 - "TEST"
Cohesion: 0.17
Nodes (25): to_string(), box(), box_text(), closed(), curve_kinds(), edges_by_kind(), faces_by_kind(), kinds() (+17 more)

### Community 51 - "reference.cpp"
Cohesion: 0.11
Nodes (26): Detail, closest, distance, field, has_closest, sample, evaluate(), evaluate_with() (+18 more)

### Community 52 - "FaceSetInfo"
Cohesion: 0.07
Nodes (27): built_, Group, component, part, products, reps, usage_only, Mapped (+19 more)

### Community 53 - "TEST"
Cohesion: 0.15
Nodes (18): count_of(), expect_key(), face_text(), feature_text(), features(), finding(), joined(), label() (+10 more)

### Community 54 - "feature/check.cpp"
Cohesion: 0.09
Nodes (16): JobProgress, fraction, stage, state, JobState, Cancelled, Failed, Queued (+8 more)

### Community 55 - "TEST"
Cohesion: 0.10
Nodes (19): Extent, edges_not_measured, faces_beyond_edges, max, min, valid, Reach, Arc (+11 more)

### Community 56 - "Plan"
Cohesion: 0.15
Nodes (13): Plan, deepest, entries, eps, far_error, half, mid, most_cells (+5 more)

### Community 57 - "TEST"
Cohesion: 0.10
Nodes (25): AddDatum, datum, AddNode, node, DeclareFeature, feature, RemoveDatum, id (+17 more)

### Community 58 - "PFace"
Cohesion: 0.10
Nodes (9): Scalar, bits(), block_with_hole(), edited(), one_of_everything(), points(), same_bits(), stored() (+1 more)

### Community 60 - "Edge"
Cohesion: 0.10
Nodes (19): P1.1: core additions, B-rep data model, byte sources, Model, curves, edges, faces, solids, splines, surfaces (+11 more)

### Community 61 - "write_parts"
Cohesion: 0.08
Nodes (25): ModelCheck, extent_max, extent_min, has_extent, measured_tolerance, solids, ShellCheck, boundary_edges (+17 more)

### Community 62 - "CensusEntry"
Cohesion: 0.09
Nodes (21): P1.9: census, accounting, diagnostics, Accounting, ignored, instances, reported, used, CensusEntry, count (+13 more)

### Community 63 - "Diagnostic Severity"
Cohesion: 0.07
Nodes (4): data(), report_of(), some_points(), TEST()

### Community 64 - "P1: STEP reader (own, read-only)"
Cohesion: 0.11
Nodes (7): main(), fetch(), main(), read_manifest(), main(), Out, main()

### Community 65 - "B-spline Forms"
Cohesion: 0.14
Nodes (15): encloses(), Exact, err_sign, exact_product(), exact_quotient(), rounded, exact_sqrt(), exact_sum() (+7 more)

### Community 66 - "Tables"
Cohesion: 0.13
Nodes (13): fine_of(), Tables, curves, curves32, ends, entries, face_at, faces (+5 more)

### Community 67 - "Ring"
Cohesion: 0.09
Nodes (22): all_diagnostics(), Box, a, b, curve, text, circle(), count_at() (+14 more)

### Community 68 - "JobContext"
Cohesion: 0.10
Nodes (11): JobContext, Share, from_, to_, build_scene(), describe(), occurrence(), path_text() (+3 more)

### Community 69 - "Case"
Cohesion: 0.07
Nodes (18): ball(), Case, k, shape, size, cases(), inside(), label() (+10 more)

### Community 70 - "TEST"
Cohesion: 0.07
Nodes (14): BSplineCurve, degree, knots, points, weights, by_definition(), cubic(), distance_to_polyline() (+6 more)

### Community 71 - "job.cpp"
Cohesion: 0.08
Nodes (4): bytes_of(), random_vec(), TEST(), uniform()

### Community 72 - "brep/model.h"
Cohesion: 0.26
Nodes (16): conic_polyline(), cut(), distance_to_chord(), edge_polyline(), extent_of(), high(), holds_apex(), is_closed() (+8 more)

### Community 73 - "LeafSample"
Cohesion: 0.08
Nodes (23): Instr, a, b, c, op, LeafSample, closest, face (+15 more)

### Community 74 - "Job"
Cohesion: 0.05
Nodes (23): full_tier(), at(), expect_honest(), half_width(), Loaded, box, cloud, diagnostics (+15 more)

### Community 75 - "ImportResult"
Cohesion: 0.07
Nodes (20): assembly_points(), box_of(), names(), reference(), RefPart, part, path, program (+12 more)

### Community 76 - "TEST"
Cohesion: 0.09
Nodes (20): html_text(), matrix(), The page writes its counts and status into data attributes of the body for checks from outside, Placeholders for the title, the report and the model that fg view fills in, view_model_json(), view_page(), ViewStats, chord_tolerance (+12 more)

### Community 77 - "fg/main.cpp"
Cohesion: 0.20
Nodes (7): add_capped(), Builder, part_nodes_, part_used_, placed_, rank_, resources()

### Community 78 - "Line"
Cohesion: 0.15
Nodes (15): edge_text(), equation_text(), fine(), Line, s_, mm(), number(), place() (+7 more)

### Community 79 - "vector"
Cohesion: 0.16
Nodes (15): bound_at_best(), DistanceClass, complete, inside, lipschitz, outside, DistanceKind, Exact (+7 more)

### Community 80 - "Dump"
Cohesion: 0.07
Nodes (26): Datum, args, id, kind, name, DatumId, v, Features (+18 more)

### Community 81 - "Expected Geometry Data"
Cohesion: 0.09
Nodes (14): compose(), edge_range(), emit_solid(), frame_of(), lengths(), flag(), reversed_loop(), rotate() (+6 more)

### Community 82 - "harness.cpp"
Cohesion: 0.11
Nodes (7): Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document, M0 pass criteria: a clean build and passing tests on both presets, an empty benchmark document, the format check, Version, major_version, minor_version, patch_version, TEST()

### Community 83 - "Box3"
Cohesion: 0.07
Nodes (24): As built in step 2: the facade is interface 0.2.0 and there is no Project yet, EvalJob, ImportJob, Job, core_, LoadJob, ImportOptions, max_bytes (+16 more)

### Community 84 - "Diagnostics"
Cohesion: 0.12
Nodes (11): Diagnostics, CodeCount, code, kept, total, Counts, kept, total (+3 more)

### Community 85 - "TEST"
Cohesion: 0.12
Nodes (7): box(), codes(), has(), kinds(), sides(), sphere(), TEST()

### Community 86 - "brick_kernel.h"
Cohesion: 0.17
Nodes (34): along(), evaluate(), finish_radial(), foot_of(), larger(), lookup(), loosened(), Near (+26 more)

### Community 88 - "Engine"
Cohesion: 0.07
Nodes (16): P1.10: engine facade, importer registry, import as a job, ApiVersion, major, minor, patch, Engine, config_, keeper_ (+8 more)

### Community 89 - "OnThreads"
Cohesion: 0.10
Nodes (10): OnThreads, busy_, done_, job_, mutex_, pool_, round_, start_ (+2 more)

### Community 90 - "FaceName"
Cohesion: 0.11
Nodes (17): Coverage, in_features, unrecognised, State, Broken, Changed, Missing, NotChecked (+9 more)

### Community 91 - "Dump"
Cohesion: 0.08
Nodes (26): inflate(), Builder, edge_of, edge_why, vertex_bad, Dump, bytes_, edge_numbers_ (+18 more)

### Community 92 - "TEST"
Cohesion: 0.11
Nodes (6): model_names(), read_file(), read_model(), TEST(), TEST_P(), update_wanted()

### Community 93 - "to_json"
Cohesion: 0.16
Nodes (7): append_key(), append_number(), append_string(), peak_memory_bytes(), to_json(), main(), probe_model()

### Community 94 - "reader_test.cpp"
Cohesion: 0.11
Nodes (20): CurveKind, BSpline, Circle, Ellipse, Hyperbola, Line, Parabola, Unsupported (+12 more)

### Community 95 - "grow"
Cohesion: 0.24
Nodes (10): centre_of(), chunks(), corner_of(), grow(), half_of(), low(), owners(), scan() (+2 more)

### Community 96 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.07
Nodes (36): Deliberately left open (section 16), P4 as drafted: orbit view of GPU meshes, sections, click-to-probe, error-bound heat map, deviation against an uploaded STL, a runbook, Deferred until the user says go: P4, P5, P6 and the Python bindings, Estimated total of the four steps: 14.5 to 26 hours, about $377 to $676 (estimates, not measurements), GATE S1 (hard): step 2 starts only when the user explicitly says so, An independent check against Open CASCADE in tests only: discussed and deferred, Step 1: finish P1, with the edge view (fg inspect and fg view), Step 2: P2 slimmed, with slices (fg probe) (+28 more)

### Community 97 - "C3: cut playback, 3-axis and 3+2"
Cohesion: 0.06
Nodes (46): Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model, Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact, Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId, Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status, Face table of an imported solid: STEP entity id, name, surface kind and geometric signature, Machine models: a chain of axes with solids that are fields; collision is query::clearance, Mass properties as enclosures computed from ranges, Post-processors: one per target controller behind one interface; the G-code reader is the inverse (+38 more)

### Community 98 - "Damage Records"
Cohesion: 0.14
Nodes (6): FileSource, file_, MemorySource, bytes_, FileSource::read_at(), MemorySource::read_at()

### Community 99 - "Vec3"
Cohesion: 0.08
Nodes (25): Leaf, bounds, instance, kind, params, place, resource, source (+17 more)

### Community 100 - "plain_field"
Cohesion: 0.17
Nodes (12): FaceCheck, bound_only, checked, covered, expect, name, resolved, samples (+4 more)

### Community 101 - "sqr"
Cohesion: 0.06
Nodes (30): Kind, Box, Capsule, Complement, Cone, Cylinder, Difference, FaceSet (+22 more)

### Community 102 - "XFile"
Cohesion: 0.12
Nodes (15): expect_accounting(), expect_assembly(), expect_diagnostics(), expected_files(), file_label(), GeneratedFile, TEST_P(), XFile (+7 more)

### Community 103 - "Elements"
Cohesion: 0.08
Nodes (21): Element, flipped, Kind, Arc, Blob, BoxPart, Plane, Segment (+13 more)

### Community 104 - "brick_engine.cu"
Cohesion: 0.10
Nodes (25): Again, count, list, ask(), Board, best, gouging, low (+17 more)

### Community 105 - "Real Files Tests"
Cohesion: 0.12
Nodes (16): P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`, Part 2b: fields without STEP, the shape file, Pass criteria, Pass criteria, Real files (criterion 22), Reported without a gate, Reported without a gate, Seeds (+8 more)

### Community 106 - "PartsT"
Cohesion: 0.07
Nodes (30): CurveT, err, fat, flags, hi, kind, len, lo (+22 more)

### Community 107 - "Occurrence"
Cohesion: 0.12
Nodes (15): Transform, Occurrence, component, name, source, to_parent, Placed, component (+7 more)

### Community 108 - "sqr"
Cohesion: 0.11
Nodes (34): Nearest, distance, point, where, Root, simple, x, abs() (+26 more)

### Community 109 - "harness.cpp"
Cohesion: 0.12
Nodes (22): chart(), face_cloud(), face_loops(), FaceCloud, cover, points, FacePoint, face (+14 more)

### Community 110 - "string"
Cohesion: 0.13
Nodes (5): Commands as built in step 2c: eleven typed commands applied all or none, History holds whole shapes, no branches yet; the JSON command record comes with the service (P4), Features as built in step 2c: Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fg::graph, stored in the shape file; owner_of and resolve by name only; not built: recognition, datums from faces, names for split faces, the feature tree in the view, Criterion 23 passes: the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused, Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one, P2 criterion 23: a saved shape reads back as the same shape

### Community 111 - "part21.cpp"
Cohesion: 0.29
Nodes (8): append_utf8(), hex_value(), is_digit(), is_letter(), is_lower(), is_upper(), to_upper(), utf8_sequence()

### Community 112 - "Occurrence"
Cohesion: 0.12
Nodes (16): Part, check, model, name, source, stated_tolerance, units, Probe (+8 more)

### Community 113 - "KindRule"
Cohesion: 0.12
Nodes (15): Totals, closed_solids, edges, edges_by_kind, edges_not_measured, faces, faces_beyond_edges, faces_by_kind (+7 more)

### Community 114 - "Program"
Cohesion: 0.09
Nodes (19): Compiled, diagnostics, program, FaceSet, InstanceInfo, path, Program, bounds (+11 more)

### Community 115 - "Viewed"
Cohesion: 0.11
Nodes (19): html_text(), index_page(), run(), view(), Viewed, edges, errors, faces (+11 more)

### Community 116 - "PatchId"
Cohesion: 0.09
Nodes (19): PatchId, face, instance, node, Triangle, c, crossing, suspect (+11 more)

### Community 117 - "check"
Cohesion: 0.29
Nodes (8): check(), check_shell(), distance_to(), number(), planar_area(), ref(), valid(), steps_along()

### Community 118 - "Sample"
Cohesion: 0.18
Nodes (11): Sample, error_bound, gradient, patch, status, value, Status, BoundOnly (+3 more)

### Community 119 - ".parse_param"
Cohesion: 0.16
Nodes (10): As built in step 2: probe, closest_point, slice_points and slice, all taking the compiled program, SliceRequest, height, nx, ny, plane, width, probe() (+2 more)

### Community 120 - "Anchors"
Cohesion: 0.12
Nodes (16): Anchors, count, err, far, kMost, x, CellSum, near (+8 more)

### Community 121 - "Surface"
Cohesion: 0.09
Nodes (18): Surface, farthest, limited, no_bound, normals, note, open, patch (+10 more)

### Community 122 - "Sha256"
Cohesion: 0.08
Nodes (25): FaceSetInfo, bound_only, bounds, closed, exact, faces, id, inside_out (+17 more)

### Community 123 - "History"
Cohesion: 0.11
Nodes (11): Command, History, labels_, revisions_, Apply, apply(), History::apply(), History::History() (+3 more)

### Community 124 - "impl_"
Cohesion: 0.07
Nodes (16): GpuEvaluator::batch(), frame_of(), GpuEvaluator, impl_, card, leaf, mutex, program (+8 more)

### Community 125 - "Checker"
Cohesion: 0.16
Nodes (12): same_cycle(), XCoEdge, edge, reversed, XFace, id, loops, same (+4 more)

### Community 126 - "C1: cusp test and sweep tests"
Cohesion: 0.13
Nodes (15): XPart, angle, curves, edges, faces, length, measured, name (+7 more)

### Community 127 - "FaceCheck"
Cohesion: 0.14
Nodes (12): basis(), Form, degree, knots, name, points, same_sense, t0 (+4 more)

### Community 128 - "TEST"
Cohesion: 0.19
Nodes (5): import(), read_file(), spline_surface(), TEST(), with_spline_surface()

### Community 129 - "Level"
Cohesion: 0.07
Nodes (30): build_all(), build_tree(), lay_out(), Level, block, cells, face, face0 (+22 more)

### Community 130 - "emit_solid"
Cohesion: 0.26
Nodes (9): name(), number(), probe(), read_points(), side_of(), text_of(), vector(), write_json() (+1 more)

### Community 131 - "Engine"
Cohesion: 0.07
Nodes (26): Engine, again_, again_count_, alone_, answers_, best_, body_, counts_ (+18 more)

### Community 132 - "EvalOptions"
Cohesion: 0.09
Nodes (13): EvalOptions, certify, exact_budget, exact_tolerance_mm, gradient, within_mm, Range, hi (+5 more)

### Community 133 - "P1: STEP reader (own, read-only)"
Cohesion: 0.04
Nodes (41): The page of fg view is embedded in the tool as bytes at build time, The executable fg, from main.cpp, linked to the command library, inspect(), The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges, Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind, Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends, A link can open the page on one colouring and one picked edge, Not converted: deferred, unsupported and unknown entity types, each with its count (+33 more)

### Community 134 - "Box3"
Cohesion: 0.14
Nodes (14): XShell, boundary, closed, e, f, faces, genus, id (+6 more)

### Community 135 - "ImportResult"
Cohesion: 0.09
Nodes (22): Assembly, components, roots, Component, children, name, part, source (+14 more)

### Community 136 - "Formula"
Cohesion: 0.15
Nodes (10): everything(), Formula, i_, p_, text_, Part, graph, part_of() (+2 more)

### Community 137 - "reader_test.cpp"
Cohesion: 0.08
Nodes (23): Clock, A7: a closed shell that is not the boundary of a solid (faces cross or overlap) is still answered as certified: a known gap, found in three files of the BenchCAD edit set, P1 pass criteria results: all twelve pass (184 of 184 tests on each compiler), 10,000 corrupted copies: no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s, Criterion 33 passes: 0 disagreements at 3,158,380 points; certified points on the 1,588 public files from 81.8% to 90.3%, fully certified files from 1,248 to 1,399, none lost, Why the remaining faces are not evaluated: 8,312 for their surface kind, 49 for an open boundary, 6 for a hyperbola that is all but two lines, 2 for an edge without a curve; none only for a B-spline curve or a parabola, P1 criterion 1: exchange-file parsing, P1 criterion 2: damaged input (10,000 randomly corrupted copies, no crash and no hang) (+15 more)

### Community 138 - "Named"
Cohesion: 0.23
Nodes (11): by_entity(), expect_geometry(), expect_part(), expect_vec(), is_zero(), scale_of(), within_ulp(), XV3 (+3 more)

### Community 139 - "FaceSet::Data"
Cohesion: 0.15
Nodes (12): XGeo, id, kind, o, params, x, y, z (+4 more)

### Community 140 - "FaceT"
Cohesion: 0.12
Nodes (16): FaceT, big, c1, count, err, first, hi, kind (+8 more)

### Community 141 - "TEST"
Cohesion: 0.07
Nodes (39): Brute, distance, brute_nearest(), t, circle_spline(), curve(), hyperbola_ref(), parabola_ref() (+31 more)

### Community 143 - "Share"
Cohesion: 0.17
Nodes (12): ValueKind, Binary, Derived, Enum, Integer, List, Omitted, Other (+4 more)

### Community 144 - "FaceSetInfo"
Cohesion: 0.20
Nodes (6): Seen, cancelled, finished, started, TestImporter, seen_

### Community 145 - ".items"
Cohesion: 0.13
Nodes (11): all_messages(), codes(), dump(), first(), many_instances(), RecordingJob, cancel_after_, fractions (+3 more)

### Community 146 - "Truth"
Cohesion: 0.11
Nodes (10): TEST(), random_frame(), random_part(), random_scene(), random_tree(), SceneOptions, complements, offsets (+2 more)

### Community 147 - "Field"
Cohesion: 0.13
Nodes (11): Certify, Exact, None, Witness, Field, certified_, Hash, Memory (+3 more)

### Community 148 - "view_slices.cpp"
Cohesion: 0.24
Nodes (8): base64(), evaluate_slices(), put(), put_f32(), put_f32_up(), put_f64(), vector(), view_slices_json()

### Community 149 - "reader.cpp"
Cohesion: 0.07
Nodes (26): Value, aux, kind, Reader::rep_has_item(), read(), Reader::diag(), Reader::enum_text(), Reader::flag() (+18 more)

### Community 150 - "ByteSource"
Cohesion: 0.16
Nodes (8): Importer, ByteSource, Engine::load(), ImporterRegistry::add(), ImporterRegistry::find(), read_all(), make_importer(), StepImporter

### Community 151 - "Dump"
Cohesion: 0.08
Nodes (16): Digest, Sha256, buffer_, bytes_, filled_, state_, sha256(), Sha256::block() (+8 more)

### Community 152 - "BrickEngine"
Cohesion: 0.18
Nodes (6): BrickEngine, BrickEngine::build(), BrickEngine::create(), BrickEngine::join(), card_there(), devices()

### Community 153 - "Result"
Cohesion: 0.13
Nodes (16): Accuracy, bound_mm, error_mm, Context, Metric, name, unit, value (+8 more)

### Community 154 - "Vec3"
Cohesion: 0.06
Nodes (41): any_place(), compose(), cross(), dot(), Frame3, origin, x, y (+33 more)

### Community 155 - "OwnVectors"
Cohesion: 0.12
Nodes (12): OwnVectors, origin, pointers, reach, spare, Pointer, tag, v (+4 more)

### Community 156 - "shape_test.cpp"
Cohesion: 0.24
Nodes (3): sample_files(), TEST(), top_folder()

### Community 157 - "Point"
Cohesion: 0.19
Nodes (9): Point, by, name, normal, x, Points, all, at (+1 more)

### Community 158 - "Severity"
Cohesion: 0.18
Nodes (9): Severity, Error, Info, Warning, Diagnostics::add(), Diagnostics::add_once(), Diagnostics::count(), Diagnostics::Diagnostics() (+1 more)

### Community 159 - "engine.cpp"
Cohesion: 0.05
Nodes (40): GpuUse, asking, device, left, points, preparing, used, why (+32 more)

### Community 160 - "FaceSum"
Cohesion: 0.20
Nodes (10): FaceSum, limit, lower, lowest, ok, own, q, told (+2 more)

### Community 161 - "Damage"
Cohesion: 0.22
Nodes (7): Damage, code, data, id, line, name, remain

### Community 162 - "run"
Cohesion: 0.06
Nodes (34): dump(), main(), make_points(), make_runs(), run(), Runs, body, poses (+26 more)

### Community 163 - "TEST"
Cohesion: 0.08
Nodes (13): Fingerprint, code, complete, equation, frame, missing, code_of(), mirrored() (+5 more)

### Community 164 - "XSolid"
Cohesion: 0.25
Nodes (8): Shape, Box, Capsule, Cone, Cylinder, Plane, Sphere, Torus

### Community 165 - "first"
Cohesion: 0.25
Nodes (8): XEdge, curve, id, same, t0, t1, v0, v1

### Community 166 - "Share"
Cohesion: 0.29
Nodes (3): Model, edits, scene

### Community 167 - "E7: a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered"
Cohesion: 0.08
Nodes (18): As built in step 2: the volume of a bound-only face is one box, As built in part 2d: a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered, A8: what is not evaluated yet besides B-splines, measured on 1,588 public files: hyperbola and parabola edges (36 files, in no plan item), surfaces of revolution (18, P5), faulty shells (66, P6), and nothing else: 1,195 of 1,195 clean files fully certified, The widest certified bound comes from the files' own gaps: one NIST file's fitted edge misses its sphere by 0.0506 mm, and the whole solid then has a bound of 0.101 mm, Criterion 30 passes on both compilers with the same numbers: 100,000 points on 1,000 curves, widest distance interval 1.24e-9 mm; 104,072 certain crossings, 20.45% of planes with a place left unsure, Criterion 32 passes: 20 models at 100,000 points each; the cross hole's bound is 6.16e-5 mm for a measured gap of 1.54e-5 mm, the cut cone's 1.87e-12 mm, Criterion 34 passes: four spoiled files leave two faces bound-only with the reason named; on a flat face a curve without sound numbers leaves the whole solid unanswered, Criterion 35 passes: the digests of five new models written by MSVC are what clang-cl computes (+10 more)

### Community 168 - "One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which"
Cohesion: 0.33
Nodes (3): P1.5: units and contexts, lower(), si_exponent()

### Community 169 - "Filler"
Cohesion: 0.28
Nodes (4): Filler, chains_, first_, mid_

### Community 170 - "View"
Cohesion: 0.09
Nodes (22): Cell, count, error, first, side, x, y, z (+14 more)

### Community 171 - "PEdge"
Cohesion: 0.12
Nodes (14): KnownPoint, inside, point, ring, nearest_on(), PEdge, box, face (+6 more)

### Community 172 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.29
Nodes (7): XSolid, box_max, box_min, has_box, id, name, shells

### Community 173 - "oracle_test.cpp"
Cohesion: 0.19
Nodes (8): Case, hi, id, lo, volume, file_of(), read_file(), TEST()

### Community 175 - "run_benchmarks"
Cohesion: 0.27
Nodes (8): Benchmark, body, name, is_selected(), Registry, benchmarks_, run(), run_benchmarks()

### Community 176 - "SignBy"
Cohesion: 0.33
Nodes (6): Foot, apex, distance, normal, point, side

### Community 177 - "Hand"
Cohesion: 0.33
Nodes (5): Sample, closest, face, gradient, value

### Community 178 - ".solve"
Cohesion: 0.21
Nodes (9): isolate(), Isolator, budget_, value(), Zero, bound, hi, lo (+1 more)

### Community 179 - "bricks_build.cpp"
Cohesion: 0.28
Nodes (10): bend(), chain_of(), Corner, left, corners_of(), cusp_side(), grows_at(), left_of() (+2 more)

### Community 180 - "vector"
Cohesion: 0.22
Nodes (4): Bricks::bytes(), Bricks::view(), Array, v_

### Community 181 - ".range_of"
Cohesion: 0.40
Nodes (4): Answer, Outcome, Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?, Source Nodes

### Community 182 - "Fine"
Cohesion: 0.20
Nodes (9): Fine, error, face_at, mid, names, parts, FineVote, fine (+1 more)

### Community 183 - "FootF"
Cohesion: 0.29
Nodes (7): FootF, n, off, s, sense, stretch, valid

### Community 184 - "Bricks"
Cohesion: 0.07
Nodes (22): Bricks, cells, fine, grid, nodes, set, shape, slack (+14 more)

### Community 185 - "State"
Cohesion: 0.40
Nodes (5): State, Ignored, Reported, Unseen, Used

### Community 186 - "check"
Cohesion: 0.25
Nodes (4): check(), fingerprint(), shape(), short_number()

### Community 187 - "Cell"
Cohesion: 0.25
Nodes (8): Cell, child, live, near, near_count, x, y, z

### Community 188 - "Shape"
Cohesion: 0.18
Nodes (10): As built in step 2b: the canonical JSON document is the shape file; diff and the store for imported data are not built yet, Serialization: one canonical JSON document that always produces the same bytes, Part 2b: fields without STEP, the shape file; 321 of 321 tests pass on both compilers, Added to step 2 on 2026-12-05: part 2a (slimmed P2 with slices), 2b (fields without STEP), 2c (the feature layer), Part 2b, fields without STEP: a shape file that fg probe and fg view accept; it is the graph's own canonical JSON, Part 2b is done: a shape can be written as a file without STEP; fg probe and fg view take a shape file, Shape, features (+2 more)

### Community 189 - "Named"
Cohesion: 0.17
Nodes (9): Named, face, feature, info, node, occurrence, owner, part (+1 more)

### Community 190 - "Closest"
Cohesion: 0.20
Nodes (9): Closest, distance, error_bound, found, patch, point, point_error, status (+1 more)

### Community 194 - "FileInfo"
Cohesion: 0.18
Nodes (11): FileInfo, application_protocol, bytes, complete, format, lines, name, originating_system (+3 more)

### Community 195 - "FootT"
Cohesion: 0.33
Nodes (6): FootT, dist, ok, q, rho, stretch

### Community 196 - "Fate"
Cohesion: 0.33
Nodes (6): Fate, count, error, side, split, words

### Community 197 - "Part 2c, the feature layer: records over the graph that say what a piece of geometry is; field-native, no B-rep"
Cohesion: 0.20
Nodes (7): Later, as their own steps: commands that design features, recognising features on imported parts, fillets, shells, patterns, drafts and threads, Declaring, not designing: a feature is declared on nodes or faces that exist; building and recognising features are later steps, Face names are stored as data; a name that cannot be found never falls back to the nearest face, The feature catalogue: holes, pockets, slots, steps, bosses, ribs, chamfers, fillets, patterns, shells, drafts, threads and more, Every feature has a status after every edit: ok, changed, broken, not checked, waiting or missing, Part 2c, the feature layer: records over the graph that say what a piece of geometry is; field-native, no B-rep, Part 2c is done: a shape file says what its geometry is (features, named faces, datums), every feature has a state worked out from the field, edits are commands with undo; criteria 25 to 29 pass

### Community 198 - "NearT"
Cohesion: 0.40
Nodes (5): NearT, dist, on, w, x

### Community 199 - "Step 3: the view, finished"
Cohesion: 0.50
Nodes (3): Criterion 38: the numbers, Criterion 39: the numbers, Step 3: the view, finished

### Community 200 - "Curve"
Cohesion: 0.15
Nodes (14): Curve, frame, kind, params, source, spline, parameter_of(), point_at() (+6 more)

### Community 201 - "Axial"
Cohesion: 0.50
Nodes (4): Axial, flat, rho, up

### Community 202 - "BrickEngine"
Cohesion: 0.17
Nodes (4): BrickEngine::build(), BrickEngine::create(), BrickEngine::join(), pinned()

### Community 203 - "Kind"
Cohesion: 0.18
Nodes (11): Kind, kCircle, kCone, kCylinder, kDark, kLine, kPlane, kPoint (+3 more)

### Community 204 - "Scratch"
Cohesion: 0.18
Nodes (8): Scratch, first_face, forward, parent, touched_edges, touched_vertices, uses, vertex_seen

### Community 205 - "Span"
Cohesion: 0.50
Nodes (4): Span, kNone, kSome, kWhole

### Community 206 - "Step 5: the engine on the GPU"
Cohesion: 0.40
Nodes (4): Stage 1: preparing a part, Stage 2: simulations on the GPU, Stage 3: the commands, and every solid of a file, Step 5: the engine on the GPU

### Community 207 - "ShortArc"
Cohesion: 0.22
Nodes (9): ShortArc, axis, box, centre, from, off, radius, to (+1 more)

### Community 208 - "Flag"
Cohesion: 0.22
Nodes (9): Flag, kArcHalf, kArcMajor, kArcMask, kArcMinor, kDirect, kLoose, kPastEnd (+1 more)

### Community 209 - "Why"
Cohesion: 0.22
Nodes (9): Why, kBoxNear, kDarkNear, kNoList, kNoSide, kNothing, kOutsideCube, kTrimUnsure (+1 more)

### Community 210 - "Reason"
Cohesion: 0.67
Nodes (3): Reason, kTooCoarse, kTooLong

### Community 211 - "Seen"
Cohesion: 0.33
Nodes (6): Seen, distance, normal, point, radius, toward

### Community 212 - "Slices"
Cohesion: 0.20
Nodes (8): Slices, Slice, at, axis, request, samples, list, note

### Community 213 - "VoteWhy"
Cohesion: 0.25
Nodes (8): VoteWhy, kVoteArc, kVoteBox, kVoteCorner, kVoteFoot, kVoteLine, kVoteLink, kVoteWhys

### Community 214 - "CMakeLists.txt"
Cohesion: 0.24
Nodes (4): The harness records the compiler and the build type with every run, The bench folder comes before the tests, because the harness has unit tests of its own, Project version 0.0.1, passed to the library as definitions, version_string()

### Community 215 - "Options"
Cohesion: 0.18
Nodes (11): Options, commit, filter, list, out_path, repetitions, parse_arguments(), ParseOutcome (+3 more)

### Community 216 - ".run"
Cohesion: 0.19
Nodes (5): ParseLimits, max_nesting, is_ignored(), NameEq, parse_exchange_file()

### Community 217 - "Hand"
Cohesion: 0.33
Nodes (5): Hand, k, p, shape, value

### Community 218 - "Criterion 29 passes: thirteen SolidCraft parts at 1,000,000 points each, all within four standard errors, the worst 2.47"
Cohesion: 0.28
Nodes (6): Criterion 29 passes: thirteen SolidCraft parts at 1,000,000 points each, all within four standard errors, the worst 2.47, P2 criterion 29, the outside check: volumes of about a dozen SolidCraft reference parts within four standard errors, SolidCraft is licensed MIT OR Apache-2.0 and is used here under the MIT licence; its name and artwork are not covered, Not taken from SolidCraft: its recipe format, its code and its other data; the shape files are written by fieldgeom from parts built again out of its own primitives, The thirteen reference parts and their expected volumes and boxes come from SolidCraft's tests/oracle at commit 7acdfad (cases 01, 02, 03, 10 to 15, 18, 38, 40 and 43), every one marked analytic there, Where these reference parts come from

### Community 219 - "load_model"
Cohesion: 0.70
Nodes (3): edited(), load_model(), text_of()

### Community 220 - "Step 4: the GPU speed check"
Cohesion: 0.33
Nodes (5): Not in this step, Pass marks, Points and parts, Step 4: the GPU speed check, What is compared

### Community 221 - "Crossing"
Cohesion: 0.40
Nodes (4): Crossing, at, certain, piece

### Community 222 - "Diagnostic"
Cohesion: 0.22
Nodes (8): Diagnostic, code, effect, entity_id, entity_type, line, message, severity

### Community 223 - "Answer"
Cohesion: 0.11
Nodes (24): may_look_again(), second_look(), Answer, bound, face, gx, gy, gz (+16 more)

### Community 224 - "Step 4: the GPU speed check"
Cohesion: 0.40
Nodes (4): Limits, Step 4: the GPU speed check, The numbers, What it tells us

### Community 225 - "Tally"
Cohesion: 0.22
Nodes (8): Tally, bound_only, covered, has, samples, shown, shows, unknown

### Community 226 - "Side"
Cohesion: 0.40
Nodes (5): Side, kAllRedo, kInside, kOpen, kOutside

### Community 227 - "Vote"
Cohesion: 0.40
Nodes (5): Vote, kBeside, kIn, kOut, kUnsure

### Community 228 - "plan_slices"
Cohesion: 0.29
Nodes (5): A distance is drawn only between four certified samples; a value that is not certified is the engine's guess and is drawn chequered, A slice has four layers: distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown), The read-out under the pointer: point, distance, error bound, status, and the part and face or the graph node that is nearest, Slices: cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them, plan_slices()

### Community 229 - "The fingerprint of a part"
Cohesion: 0.40
Nodes (4): Parts designed here: one formula, The fingerprint of a part, The four marks, What it does not do

### Community 230 - "Edge"
Cohesion: 0.25
Nodes (8): Edge, curve, same_sense, source, t0, t1, v0, v1

### Community 231 - "State"
Cohesion: 0.40
Nodes (5): State, kAskReference, kCertified, kSideOpen, kUnknown

### Community 232 - "Path"
Cohesion: 0.12
Nodes (16): Path, a, big, d, Kind, Arc, Ray, Rim (+8 more)

### Community 233 - "Fingerprint"
Cohesion: 0.29
Nodes (6): Fingerprint, code, complete, formula, missing, place

### Community 234 - "Context"
Cohesion: 0.50
Nodes (3): Context, stated, units

### Community 236 - "Link"
Cohesion: 0.29
Nodes (7): Link, arc, fat, middle, past_end, past_start, way

### Community 237 - "XDiag"
Cohesion: 0.40
Nodes (5): XDiag, code, id, line, n

### Community 238 - "dump_part"
Cohesion: 0.52
Nodes (6): cstr(), dump_geo(), dump_part(), frame12(), hx(), vec3()

### Community 239 - "As built in part 2d: edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three rings test a torus face of any outline"
Cohesion: 0.33
Nodes (3): As built in part 2d: edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three rings test a torus face of any outline, Criterion 31 passes: 269,621 points on the faces of 20 models, no confident wrong answer, 0 "cannot tell", P2 criterion 31, in-trim: a surface point is on the right side of such an edge; "cannot tell" is allowed, a confident wrong answer fails

### Community 240 - "ScoreReport"
Cohesion: 0.33
Nodes (5): ScoreReport, asked, open, seconds, settling

### Community 241 - "Placement"
Cohesion: 0.50
Nodes (4): Placement, Failed, Ok, Unsupported

### Community 243 - "Radial"
Cohesion: 0.40
Nodes (5): Radial, m, r, rho, up

### Community 245 - "Place"
Cohesion: 0.40
Nodes (4): Place, at, box, solid

### Community 246 - "BuildInfo"
Cohesion: 0.50
Nodes (4): BuildInfo, build_type, compiler, library_version

### Community 247 - "LeafRange"
Cohesion: 0.50
Nodes (4): LeafRange, lower_ok, upper_ok, value

### Community 248 - "append_value"
Cohesion: 0.83
Nodes (3): append_real(), append_value(), to_text()

### Community 250 - "Parsed"
Cohesion: 0.50
Nodes (4): parse(), Parsed, diags, file

### Community 251 - "Level"
Cohesion: 0.67
Nodes (3): Level, empty, one_line

### Community 252 - "BrickTimes"
Cohesion: 0.67
Nodes (3): BrickTimes, kernel, total

## Knowledge Gaps
- **1935 isolated node(s):** `file`, `page`, `status`, `note`, `parts` (+1930 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 2828 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **12 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `emit_solid`, `Engine`, `EvalOptions`, `interactives/index.html`, `Inst`, `Formula`, `Builder`, `Named`, `.hi`, `TEST`, `Graph`, `cstdint`, `Field`, `view_slices.cpp`, `Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties`, `Dump`, `graph/fingerprint.cpp`, `PFace`, `OwnVectors`, `Lowering`, `Point`, `reader_test.cpp`, `engine.cpp`, `Engine`, `run`, `Extent`, `TEST`, `TEST`, `Filler`, `Counter`, `PEdge`, `Diagnostics Counts`, `TEST`, `TEST`, `Hand`, `TEST`, `bricks_build.cpp`, `reference.cpp`, `TEST`, `Bricks`, `PFace`, `Edge`, `write_parts`, `Closest`, `Diagnostic Severity`, `Ring`, `Case`, `TEST`, `job.cpp`, `Curve`, `LeafSample`, `brep/model.h`, `ImportResult`, `Job`, `Line`, `ShortArc`, `Seen`, `vector`, `Hand`, `Dump`, `Elements`, `Occurrence`, `sqr`, `Link`, `harness.cpp`, `PatchId`, `check`, `Sample`, `.parse_param`, `Surface`, `Sha256`, `FaceCheck`?**
  _High betweenness centrality (0.154) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Reader` (e.g. with `R3: a saved view (draughting model) places nothing` and `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields`) actually correct?**
  _`Reader` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `file`, `page`, `status` to the rest of the system?**
  _1935 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.08374384236453201 - nodes in this community are weakly interconnected._
- **Why does `Reader` connect `report_test.cpp` to `Parser`, `Layers and modules (kernel, import, product, client) and their dependency order`, `JobContext`, `P1: STEP reader (own, read-only)`, `Exchange-File Records`, `ImportResult`, `Inst`, `Context`, `docs/OPEN_QUESTIONS.md`, `Occurrence`, `Placement`, `Diagnostics`, `reader.cpp`, `FaceSetInfo`, `vector`, `State`?**
  _High betweenness centrality (0.056) - this node is a cross-community bridge._
- **Are the 11 inferred relationships involving `Graph` (e.g. with `write_json()` and `write_text()`) actually correct?**
  _`Graph` has 11 INFERRED edges - model-reasoned connections that need verification._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.022727272727272728 - nodes in this community are weakly interconnected._
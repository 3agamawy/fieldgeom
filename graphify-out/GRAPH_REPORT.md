# Graph Report - fieldgeom  (2026-12-07)

## Corpus Check
- 252 files · ~407,181 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 62 file(s) not represented in the graph (top: .stp 51, .cmake 6, (none) 4)

## Summary
- 5902 nodes · 14237 edges · 239 communities (227 shown, 12 thin omitted)
- Extraction: 89% EXTRACTED · 11% INFERRED · 0% AMBIGUOUS · INFERRED: 1565 edges (avg confidence: 0.87)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `bd8d11b1`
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
- Reference documents and reading rules (brief section 11)
- report_test.cpp
- Builder
- docs/OPEN_QUESTIONS.md
- brick_parts.h
- Brief, Phases and Plan
- TEST
- TEST
- B-rep Topology Types
- docs/PROJECT_BRIEF.md
- cstdint
- JsonValue
- docs/OPEN_QUESTIONS.md
- Fixture Solid Builders
- SourceRef
- Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties
- string
- Decisions made by the user (U1 to U17)
- PFace
- The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces
- Lowering
- Engine
- Pose
- reader_test.cpp
- Part 2c: the feature layer; 335 of 335 tests pass on both compilers at the quick tier
- Reference documents and reading rules (brief section 11)
- vector
- Extent
- TEST
- Tooling decisions (T1 to T12)
- Diagnostics Test Helpers
- express_attrs.py
- Batch
- cmath
- Counter
- Diagnostics Counts
- C1: cusp test and sweep tests
- Scene
- Schema
- TEST
- M7: CAD modeling layer
- shape_test.cpp
- Fixture Part Writers
- TEST
- reference.cpp
- FaceSetInfo
- TEST
- feature/check.cpp
- TEST
- brick_tree.h
- TEST
- PFace
- TEST
- Edge
- write_parts
- CensusEntry
- Diagnostic Severity
- P1: STEP reader (own, read-only)
- B-spline Forms
- CurveT
- Ring
- ByteSource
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
- cstdint
- Engine
- bricks_build.cpp
- FaceName
- Dump
- TEST
- to_json
- reader_test.cpp
- grow
- specs/P1.md
- C3: cut playback, 3-axis and 3+2
- Damage Records
- Vec3
- plain_field
- sqr
- XFile
- Elements
- Score
- Real Files Tests
- PartsT
- FileInfo
- sqr
- harness.cpp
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
- Parser
- Checker
- C1: cusp test and sweep tests
- FaceCheck
- ImportResult
- Level
- emit_solid
- Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?
- compile.cpp
- fg/view_page.html
- Box3
- reader_assembly.cpp
- string
- reader_test.cpp
- Named
- FaceSet::Data
- FaceT
- TEST
- Share
- FaceSetInfo
- vec.h
- Truth
- Field
- view_slices.cpp
- reader.cpp
- ImporterRegistry
- Dump
- view
- Result
- Frame3
- between
- shape_test.cpp
- CodeCount
- Loaded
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
- P1.11: fg inspect and its stored reports, with bounding boxes in mm
- Cell
- Evaluator
- Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?
- One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which
- Nearest
- run_benchmarks
- SignBy
- Hand
- Crossing
- Solid
- Kind
- .range_of
- Found
- FootF
- Bricks
- State
- check
- Cell
- Shape
- Named
- Closest
- check_view.sh
- face_cloud
- FootT
- Fate
- Surface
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
- string_view
- Hand
- Placed
- load_model
- Step 4: the GPU speed check
- Crossing
- Sweep
- Answer
- Step 4: the GPU speed check
- R5: bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed
- Side
- Vote
- plan_slices
- The fingerprint of a part
- Star
- State
- dot
- is_exact
- Context
- E13: on a torus the probes are twelve fixed places and a short step to either side of the middle of every edge; found by four public NIST files where 10 small patches stayed unevaluated
- XDiag
- Placement

## God Nodes (most connected - your core abstractions)
1. `Vec3` - 213 edges
2. `Reader` - 169 edges
3. `IVec3` - 93 edges
4. `Graph` - 93 edges
5. `Attrs` - 90 edges
6. `Interval` - 84 edges
7. `Parser` - 74 edges
8. `JsonWriter` - 64 edges
9. `NodeId` - 61 edges
10. `Batch` - 61 edges

## Surprising Connections (you probably didn't know these)
- `R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable` --rationale_for--> `Diagnostics`  [INFERRED]
  docs/DECISIONS.md → include/fieldgeom/core/diagnostic.h
- `check()` --implements--> `P1.7: validation and measured tolerance`  [INFERRED]
  src/brep/check.cpp → docs/TASKS.md
- `Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings` --semantically_similar_to--> `The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn`  [INFERRED] [semantically similar]
  README.md → docs/reports/P1.md
- `inspect()` --implements--> `Step 1: finish P1, with the edge view (fg inspect and fg view)`  [INFERRED]
  apps/fg/cli.cpp → docs/COST_PLAN.md
- `inspect()` --implements--> `P1.11: fg inspect and its stored reports, with bounding boxes in mm`  [INFERRED]
  apps/fg/cli.cpp → docs/TASKS.md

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

## Communities (239 total, 12 thin omitted)

### Community 0 - "Parser"
Cohesion: 0.07
Nodes (23): Layer 1: the exchange file (ISO 10303-21) read into a table of instances, NameHash, Parser, begin_, end_, eof_, error_, error_line_ (+15 more)

### Community 1 - "Parser"
Cohesion: 0.02
Nodes (88): Attrs, axis, basis_curve, bound, bound_orientation, cfs_faces, circle_radius, closed_shell_element (+80 more)

### Community 2 - "P3: GPU evaluation"
Cohesion: 0.05
Nodes (93): Composition rules for distance classes: union, intersection, difference, offset, sweep, Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992, Checks at import: every edge used twice, Euler characteristic, outward normals, Inverted trajectory: the swept field is the smallest tool distance over the motion, What the reading changed, and what each source contributed (section 15), Fallback and independent check: ray crossing parity; the generalized winding number is the replacement, Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals), Spatial cache (section 7): the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU (+85 more)

### Community 3 - "Layers and modules (kernel, import, product, client) and their dependency order"
Cohesion: 0.05
Nodes (53): Engine API (section 12): what product-ready from day one means in code, Field graph (section 3): nodes, parameters and ids, Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult, Layers and modules (kernel, import, product, client) and their dependency order, Module api (fg::api): engine facade, job system, importer and exporter registry, Client bindings (Python fieldgeom, P2): nanobind wrappers over the facade, Module brep (fg::brep): neutral B-rep data, topology validation, the face-set kernel, Module cache (fg::cache): spatial index interface and implementations (+45 more)

### Community 4 - "Exchange-File Records"
Cohesion: 0.07
Nodes (32): ExchangeFile, cancelled, complete, data_sections, header, header_records, id_index, instances (+24 more)

### Community 5 - "Obtained: 53 documents, sorted by first author, each title linked to where it can be read"
Cohesion: 0.07
Nodes (30): Node kinds: primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep, Each page sits in an iframe whose height follows a message (fgH) posted through shim.js, Part one: B-rep versus field (w01 to w05), Part three: fields through the whole stack (w11), Part two: CPU versus GPU (w06 to w10), Eleven explainer pages, one line each on what it shows, Served by GitHub Pages from docs/ on main (docs/.nojekyll), The pictures in img/ are what the top README shows, taken from the pages in a headless browser (+22 more)

### Community 6 - "interactives/index.html"
Cohesion: 0.06
Nodes (49): Piece, box, degree, first, rational, PieceCurve, box, pieces (+41 more)

### Community 7 - "Reference documents and reading rules (brief section 11)"
Cohesion: 0.16
Nodes (22): Reader::loose_solids(), Reader::not_a_representation(), Reader::placement_frame(), Reader::remove_cycles(), Reader::rep_has_item(), Reader::scan_items(), Reader::curve(), Reader::direction3() (+14 more)

### Community 8 - "report_test.cpp"
Cohesion: 0.05
Nodes (28): Reader, built_as_, built_stamp_, cancelled_, component_group_, component_of_product_, contexts_, ctx_ (+20 more)

### Community 9 - "Builder"
Cohesion: 0.11
Nodes (20): steps(), Builder, cell_of_, cells_, corner_of_, corners_, crossings_, elements_ (+12 more)

### Community 10 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.06
Nodes (39): Attrs::Attrs(), Reader::is(), Reader::role(), Attr, index, owner, Schema::get(), Ent (+31 more)

### Community 11 - "brick_parts.h"
Cohesion: 0.21
Nodes (31): across(), away(), axial(), beaten(), Corners, anchors, at, upper (+23 more)

### Community 12 - "Brief, Phases and Plan"
Cohesion: 0.09
Nodes (53): Root, simple, x, Stretch, a, b, d0, d1 (+45 more)

### Community 13 - "TEST"
Cohesion: 0.10
Nodes (10): block_with_hole(), compiled(), data(), must(), plate_with_two_holes(), same_bits(), status_of(), stored() (+2 more)

### Community 14 - "TEST"
Cohesion: 0.08
Nodes (26): Graph, next_node_, next_param_, NodeId, v, compile(), Graph::without_node(), part_twin() (+18 more)

### Community 15 - "B-rep Topology Types"
Cohesion: 0.05
Nodes (20): count(), data(), fresh_folder(), json_number(), load(), load_path(), Loaded, engine (+12 more)

### Community 16 - "docs/PROJECT_BRIEF.md"
Cohesion: 0.06
Nodes (35): Kill criterion after M3: stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, Milestones M0 to M7, Version 1: a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7, Reading list in priority A (read fully) and B (skim), Step-first draft: Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it, Reading split by phase: Phase 1 papers read now, the rest when their phase begins, Plan: Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5), How to build: tools/build.ps1 (default and clang-cl presets, -Bench, -Format, -Clean) (+27 more)

### Community 17 - "cstdint"
Cohesion: 0.06
Nodes (46): A6: inside or outside by rays in a file with large gaps: a known limit, not a question for the user, Two defects were found by the check on real files and fixed, each with a test of its own, FaceSet, FaceSetQuery, hierarchy, rays_only, operator+(), Vec3 (+38 more)

### Community 18 - "JsonValue"
Cohesion: 0.05
Nodes (42): JsonError, column, line, message, JsonLimits, max_bytes, max_depth, JsonValue (+34 more)

### Community 19 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.07
Nodes (27): JsonWriter, after_key_, Level, empty, one_line, levels_, out_, append_string() (+19 more)

### Community 20 - "Fixture Solid Builders"
Cohesion: 0.05
Nodes (47): LeafKind, Box, Capsule, Cone, Cylinder, FaceSet, Plane, Revolve (+39 more)

### Community 21 - "SourceRef"
Cohesion: 0.09
Nodes (25): CoEdge, edge, reversed, Face, complete, loops, name, same_sense (+17 more)

### Community 22 - "Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties"
Cohesion: 0.10
Nodes (39): clamp(), cross(), direction(), dot(), IVec3, x, y, z (+31 more)

### Community 23 - "string"
Cohesion: 0.16
Nodes (20): box_solid(), bracket_solid(), cone_apex_solid(), cone_bare_apex_solid(), cross_hole_solid(), slope(), cut_cone_solid(), cut_cylinder_solid() (+12 more)

### Community 24 - "Decisions made by the user (U1 to U17)"
Cohesion: 0.06
Nodes (29): Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token, GPU bricks and local frames (P3): data is re-expressed relative to the brick origin in float64, then rounded to FP32, Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU, Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash, Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell, The web application (section 13), Question for the user: parametric feature history, API-first, or both?, Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE (+21 more)

### Community 25 - "PFace"
Cohesion: 0.04
Nodes (53): FaceSet::Data, boxes, curves, edges, exact, faces, flip, info (+45 more)

### Community 26 - "The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces"
Cohesion: 0.05
Nodes (56): Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins), Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only, Certify::Exact: a failed check escalates to a branch-and-bound closest-point search, Distance classes (section 3.2): EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound, Closest point on an edge curve: line and circle in closed form, ellipse by an interval-isolated quartic, Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status, Distance to one trimmed face: the interior term (foot points) and the boundary term (edges), Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box (+48 more)

### Community 27 - "Lowering"
Cohesion: 0.18
Nodes (12): Resources, Context, identity, path, scale, to_local, describe(), Lowering (+4 more)

### Community 28 - "Engine"
Cohesion: 0.06
Nodes (29): BrickTimes, kernel, total, TakePoses, BrickEngine::build(), BrickEngine::create(), card_there(), Engine (+21 more)

### Community 29 - "Pose"
Cohesion: 0.07
Nodes (28): Ball, radius, x, y, z, Open, floor, gouging (+20 more)

### Community 30 - "reader_test.cpp"
Cohesion: 0.06
Nodes (23): SurfaceGeom, big, frame, k, kind, r, prepare(), ring_point() (+15 more)

### Community 31 - "Part 2c: the feature layer; 335 of 335 tests pass on both compilers at the quick tier"
Cohesion: 0.05
Nodes (40): Commands as built in step 2c: eleven typed commands applied all or none, History holds whole shapes, no branches yet; the JSON command record comes with the service (P4), Features as built in step 2c: Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fg::graph, stored in the shape file; owner_of and resolve by name only; not built: recognition, datums from faces, names for split faces, the feature tree in the view, Later, as their own steps: commands that design features, recognising features on imported parts, fillets, shells, patterns, drafts and threads, Criterion 24 passes: 9,348 and 7,503 slice samples of the two example shapes equal their probes in every bit, Criterion 25 passes: on the wall at most 2.6e-15 mm before and 5.3e-15 mm after the edit, 17,300 far points with 0 differing in any bit, undo gives the first file back byte for byte, Criterion 26 passes: the 35 mm hole reports changed (open on 24 of 72 sides) with where and remedy; 60 mm reports broken, Criterion 27 passes: waiting, missing and not found as stated; "wall" still resolves after the rebuild as a counterbored hole; 16 references, 0 by a guess, Criterion 28 passes: on eight models every face is in a feature or unrecognised, none in both and none in neither (+32 more)

### Community 32 - "Reference documents and reading rules (brief section 11)"
Cohesion: 0.09
Nodes (12): real(), Shape, single(), Units, write_assembly(), write_parts(), extrusion(), rational_curve() (+4 more)

### Community 33 - "vector"
Cohesion: 0.13
Nodes (20): check_node(), describe(), error(), Graph::active_inputs(), Graph::add(), Graph::add_face_set(), Graph::add_param(), Graph::find() (+12 more)

### Community 34 - "Extent"
Cohesion: 0.07
Nodes (26): as_splines(), ask_refused(), at(), Case, box, cloud, diagnostics, model (+18 more)

### Community 35 - "TEST"
Cohesion: 0.11
Nodes (7): Block, block, g, hole, part, block_with_hole(), TEST()

### Community 36 - "Tooling decisions (T1 to T12)"
Cohesion: 0.11
Nodes (18): C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH, Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft, fg probe (planned): distance, sign, face and instance id, bound and status at a point, TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4), cpp-httplib (MIT, planned for the service in P4), GoogleTest 1.18.0 (BSD-3-Clause, tests only), Mongoose was checked and excluded (GPL version 2 or commercial), nanobind (BSD-3-Clause, planned for the Python bindings in P2) (+10 more)

### Community 37 - "Diagnostics Test Helpers"
Cohesion: 0.14
Nodes (23): add(), box_void_solid(), check_solid(), circle_as_spline(), cross(), curve_param(), curve_point(), curve_tangent() (+15 more)

### Community 38 - "express_attrs.py"
Cohesion: 0.09
Nodes (21): Process decisions (P1 to P9), D1: the text of the ISO STEP standards was not obtained; what could not be verified, Measured on the 37 public files: 9.2% of the edges are B-splines and 1,478 of 7,987 faces (18.5%) are not exact yet, Legal and licensing rules (brief section 7), Faces: 46.8% cylinder, 30.3% plane, 11.6% cone, 4.6% torus, 3.9% sphere, 2.9% B-spline. Edges: 50.9% line, 38.7% circle, 9.2% B-spline, 1,478 faces (18.5%) are not exact yet: on a B-spline surface or bounded by a B-spline edge, The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn, One reader fault was found on the real files and fixed: a saved view was read as an assembly placement (+13 more)

### Community 39 - "Batch"
Cohesion: 0.06
Nodes (36): Batch, cell, exact, face, face0, fate, item, item0 (+28 more)

### Community 40 - "cmath"
Cohesion: 0.15
Nodes (5): Clock, A narrow break-out can be missed: holes of 30.01 and 30.05 mm in the 30 mm block are called ok, 30.2 mm is reported as changed, names(), scene_of(), ScenePtr

### Community 41 - "Counter"
Cohesion: 0.09
Nodes (26): is_conic(), code_of(), Counter, edges_, frame_, reach_, to_, fingerprint() (+18 more)

### Community 42 - "Diagnostics Counts"
Cohesion: 0.08
Nodes (12): import_step(), loaded(), compare(), load(), place(), Tally, certified, failures (+4 more)

### Community 43 - "C1: cusp test and sweep tests"
Cohesion: 0.08
Nodes (19): M1 was the closed-form cusp test, 0.6251 um, Hook C1 and C2: a sweep is a leaf with the move index as its instance; cells record the first move that cut them, C1: cusp test and sweep tests, Expected cusp height 0.6251 um for R = 2 mm and s = 100 um, Brute-force reference: surface samples are kept only where the composite field changes sign, What C1 builds: tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark, C1 proposed pass criteria: the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism, The cusp test: a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart (+11 more)

### Community 44 - "Scene"
Cohesion: 0.06
Nodes (28): As built in step 2: an import becomes one field, api::Scene, PatchInfo, face, has_face, known, part, path, root (+20 more)

### Community 45 - "Schema"
Cohesion: 0.07
Nodes (34): Face, face, owner, FaceName, number, origin, role, FaceOrigin (+26 more)

### Community 46 - "TEST"
Cohesion: 0.11
Nodes (19): distance_to_triangle(), distance_to_true(), draw(), Drawn, engine, scene, surface, farthest_drawn_point() (+11 more)

### Community 47 - "M7: CAD modeling layer"
Cohesion: 0.06
Nodes (41): Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId, Face table of an imported solid: STEP entity id, name, surface kind and geometric signature, Deliberately left open (section 16), Mass properties as enclosures computed from ranges, Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle, Product readiness (section 14): how each part of the Phase 4 product fits the core without redesign, Ranges (section 6.3): the leaf's own range intersected with the centre value plus or minus the rate bound, Not given yet: a stable face name across re-imports, and names for the pieces of a split face (+33 more)

### Community 48 - "shape_test.cpp"
Cohesion: 0.22
Nodes (3): Criterion 23 passes: the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused, Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one, P2 criterion 23: a saved shape reads back as the same shape

### Community 49 - "Fixture Part Writers"
Cohesion: 0.09
Nodes (27): DatumKind, Axis, Frame, Plane, Point, Expect, None, Ring (+19 more)

### Community 50 - "TEST"
Cohesion: 0.12
Nodes (32): ModelExtent, chord_tolerance, complete, placed_parts, solids, tight, total, to_string() (+24 more)

### Community 51 - "reference.cpp"
Cohesion: 0.09
Nodes (31): Detail, closest, distance, field, has_closest, sample, EvalOptions, certify (+23 more)

### Community 52 - "FaceSetInfo"
Cohesion: 0.07
Nodes (27): built_, Group, component, part, products, reps, usage_only, Mapped (+19 more)

### Community 53 - "TEST"
Cohesion: 0.15
Nodes (18): count_of(), expect_key(), face_text(), feature_text(), features(), finding(), joined(), label() (+10 more)

### Community 54 - "feature/check.cpp"
Cohesion: 0.08
Nodes (18): JobState, Cancelled, Failed, Queued, Running, Succeeded, Job::Core, cancel (+10 more)

### Community 55 - "TEST"
Cohesion: 0.10
Nodes (19): Extent, edges_not_measured, faces_beyond_edges, max, min, valid, Reach, Arc (+11 more)

### Community 56 - "brick_tree.h"
Cohesion: 0.08
Nodes (29): build_all(), build_tree(), lay_out(), Plan, deepest, entries, eps, far_error (+21 more)

### Community 57 - "TEST"
Cohesion: 0.10
Nodes (25): AddDatum, datum, AddNode, node, DeclareFeature, feature, RemoveDatum, id (+17 more)

### Community 58 - "PFace"
Cohesion: 0.09
Nodes (10): Scalar, Graph::value(), bits(), block_with_hole(), edited(), one_of_everything(), points(), same_bits() (+2 more)

### Community 59 - "TEST"
Cohesion: 0.05
Nodes (18): all_messages(), codes(), dump(), first(), many_instances(), parse(), Parsed, diags (+10 more)

### Community 60 - "Edge"
Cohesion: 0.10
Nodes (20): P1.1: core additions, B-rep data model, byte sources, Edge, curve, same_sense, source, t0, t1, v0 (+12 more)

### Community 61 - "write_parts"
Cohesion: 0.08
Nodes (25): ModelCheck, extent_max, extent_min, has_extent, measured_tolerance, solids, ShellCheck, boundary_edges (+17 more)

### Community 62 - "CensusEntry"
Cohesion: 0.08
Nodes (23): P1.9: census, accounting, diagnostics, Accounting, ignored, instances, reported, used, CensusEntry, count (+15 more)

### Community 63 - "Diagnostic Severity"
Cohesion: 0.08
Nodes (4): data(), report_of(), some_points(), TEST()

### Community 64 - "P1: STEP reader (own, read-only)"
Cohesion: 0.14
Nodes (5): main(), fetch(), main(), read_manifest(), main()

### Community 65 - "B-spline Forms"
Cohesion: 0.14
Nodes (15): encloses(), Exact, err_sign, exact_product(), exact_quotient(), rounded, exact_sqrt(), exact_sum() (+7 more)

### Community 66 - "CurveT"
Cohesion: 0.07
Nodes (27): CurveT, err, fat, flags, hi, kind, len, lo (+19 more)

### Community 67 - "Ring"
Cohesion: 0.10
Nodes (20): Box, a, b, curve, text, circle(), Fault, at (+12 more)

### Community 68 - "ByteSource"
Cohesion: 0.11
Nodes (13): JobContext, ImportOptions, max_bytes, ByteSource, Engine::import(), Engine::load(), ImporterRegistry::find(), build_scene() (+5 more)

### Community 69 - "Case"
Cohesion: 0.05
Nodes (31): at(), ball(), Case, k, shape, size, cases(), Cloud (+23 more)

### Community 70 - "TEST"
Cohesion: 0.07
Nodes (15): BSplineCurve, degree, knots, points, weights, circle_spline(), by_definition(), cubic() (+7 more)

### Community 71 - "job.cpp"
Cohesion: 0.08
Nodes (4): bytes_of(), random_vec(), TEST(), uniform()

### Community 72 - "brep/model.h"
Cohesion: 0.26
Nodes (16): conic_polyline(), cut(), distance_to_chord(), edge_polyline(), extent_of(), high(), holds_apex(), is_closed() (+8 more)

### Community 73 - "LeafSample"
Cohesion: 0.09
Nodes (21): Instr, a, b, c, op, LeafSample, closest, face (+13 more)

### Community 74 - "Job"
Cohesion: 0.09
Nodes (6): full_tier(), expect_honest(), half_width(), magnitude(), refit_edges(), TEST()

### Community 75 - "ImportResult"
Cohesion: 0.08
Nodes (15): assembly_points(), box_of(), reference(), RefPart, part, path, program, TEST() (+7 more)

### Community 76 - "TEST"
Cohesion: 0.15
Nodes (13): html_text(), matrix(), The page writes its counts and status into data attributes of the body for checks from outside, Placeholders for the title, the report and the model that fg view fills in, view_model_json(), view_page(), ViewStats, chord_tolerance (+5 more)

### Community 77 - "fg/main.cpp"
Cohesion: 0.14
Nodes (10): add_capped(), Builder, part_nodes_, part_used_, placed_, rank_, describe(), occurrence() (+2 more)

### Community 78 - "Line"
Cohesion: 0.14
Nodes (15): edge_text(), equation_text(), fine(), Line, s_, mm(), number(), place() (+7 more)

### Community 79 - "vector"
Cohesion: 0.14
Nodes (16): bound_at_best(), DistanceClass, complete, inside, lipschitz, outside, DistanceKind, Exact (+8 more)

### Community 80 - "Dump"
Cohesion: 0.07
Nodes (26): Datum, args, id, kind, name, DatumId, v, Features (+18 more)

### Community 81 - "Expected Geometry Data"
Cohesion: 0.08
Nodes (23): compose(), cstr(), dump_geo(), dump_part(), edge_range(), emit_solid(), lengths(), flag() (+15 more)

### Community 82 - "harness.cpp"
Cohesion: 0.09
Nodes (8): The executable fg, from main.cpp, linked to the command library, Version, major_version, minor_version, patch_version, Trying it: fg inspect and fg view on a generated test model; exit codes 0, 2 and 1, FileSource::FileSource(), MemorySource::MemorySource()

### Community 83 - "Box3"
Cohesion: 0.07
Nodes (17): As built in step 2: the facade is interface 0.2.0 and there is no Project yet, Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core, P1.10: engine facade, importer registry, import as a job, EvalJob, ImportJob, Job, core_, JobProgress (+9 more)

### Community 84 - "Diagnostics"
Cohesion: 0.06
Nodes (28): Diagnostic, code, effect, entity_id, entity_type, line, message, severity (+20 more)

### Community 85 - "TEST"
Cohesion: 0.12
Nodes (7): box(), codes(), has(), kinds(), sides(), sphere(), TEST()

### Community 86 - "brick_kernel.h"
Cohesion: 0.10
Nodes (51): along(), evaluate(), finish_radial(), foot_of(), larger(), lookup(), loosened(), Near (+43 more)

### Community 87 - "cstdint"
Cohesion: 0.17
Nodes (3): 10,000 corrupted copies: no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s, P1 criterion 2: damaged input (10,000 randomly corrupted copies, no crash and no hang), Tables

### Community 88 - "Engine"
Cohesion: 0.12
Nodes (10): ApiVersion, major, minor, patch, Engine, config_, EngineConfig, threads (+2 more)

### Community 89 - "bricks_build.cpp"
Cohesion: 0.05
Nodes (44): bend(), Bricks::bytes(), Bricks::view(), chain_of(), Corner, left, corners_of(), cusp_side() (+36 more)

### Community 90 - "FaceName"
Cohesion: 0.11
Nodes (17): Coverage, in_features, unrecognised, State, Broken, Changed, Missing, NotChecked (+9 more)

### Community 91 - "Dump"
Cohesion: 0.08
Nodes (32): PieceTangent, only, way, Dir2, c, s, Box3, hi (+24 more)

### Community 93 - "to_json"
Cohesion: 0.15
Nodes (10): append_key(), append_number(), append_string(), BuildInfo, build_type, compiler, library_version, to_json() (+2 more)

### Community 94 - "reader_test.cpp"
Cohesion: 0.08
Nodes (26): CurveKind, BSpline, Circle, Ellipse, Hyperbola, Line, Parabola, Unsupported (+18 more)

### Community 95 - "grow"
Cohesion: 0.26
Nodes (8): centre_of(), chunks(), corner_of(), grow(), half_of(), low(), owners(), u32

### Community 96 - "specs/P1.md"
Cohesion: 0.08
Nodes (21): Ask the user for three real files: prismatic, with fillets and chamfers, with freeform surfaces, Estimated total of the four steps: 14.5 to 26 hours, about $377 to $676 (estimates, not measurements), GATE S1 (hard): step 2 starts only when the user explicitly says so, An independent check against Open CASCADE in tests only: discussed and deferred, Step 1: finish P1, with the edge view (fg inspect and fg view), Step 2: P2 slimmed, with slices (fg probe), Changed on 2026-12-05: GATE S1 is open; step 2 is built in parts 2a, 2b and 2c with a cost line after each, and 2d (B-spline edge curves) follows behind its own gate, A stop report of at most 12 lines after each step (+13 more)

### Community 97 - "C3: cut playback, 3-axis and 3+2"
Cohesion: 0.09
Nodes (27): Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model, Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact, Machine models: a chain of axes with solids that are fields; collision is query::clearance, Post-processors: one per target controller behind one interface; the G-code reader is the inverse, Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties, Controller-neutral toolpath format: moves with the tool axis as a direction; arcs stay arcs, C4: the Mazak machine: control options and sample programs are needed for Q3, Hook C3: the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame (+19 more)

### Community 98 - "Damage Records"
Cohesion: 0.14
Nodes (6): FileSource, file_, MemorySource, bytes_, FileSource::read_at(), MemorySource::read_at()

### Community 99 - "Vec3"
Cohesion: 0.10
Nodes (20): Leaf, bounds, instance, kind, params, place, resource, source (+12 more)

### Community 100 - "plain_field"
Cohesion: 0.17
Nodes (12): FaceCheck, bound_only, checked, covered, expect, name, resolved, samples (+4 more)

### Community 101 - "sqr"
Cohesion: 0.11
Nodes (19): Kind, Box, Capsule, Complement, Cone, Cylinder, Difference, FaceSet (+11 more)

### Community 102 - "XFile"
Cohesion: 0.17
Nodes (10): expected_files(), file_label(), XFile, diags, exact_codes, group, instances, name (+2 more)

### Community 103 - "Elements"
Cohesion: 0.07
Nodes (24): at(), Element, flipped, Kind, Arc, Blob, BoxPart, Plane (+16 more)

### Community 104 - "Score"
Cohesion: 0.06
Nodes (37): add_pose(), is_open(), merge(), nearer(), PoseScore, known, open, vague (+29 more)

### Community 105 - "Real Files Tests"
Cohesion: 0.12
Nodes (16): P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`, Part 2b: fields without STEP, the shape file, Pass criteria, Pass criteria, Real files (criterion 22), Reported without a gate, Reported without a gate, Seeds (+8 more)

### Community 106 - "PartsT"
Cohesion: 0.13
Nodes (14): PartsT, curves, ends, faces, uses, Sink, size, to (+6 more)

### Community 107 - "FileInfo"
Cohesion: 0.05
Nodes (41): Transform, Assembly, components, roots, Component, children, name, part (+33 more)

### Community 108 - "sqr"
Cohesion: 0.18
Nodes (23): abs(), down(), max(), min(), operator-(), product(), sqr(), sqrt() (+15 more)

### Community 109 - "harness.cpp"
Cohesion: 0.13
Nodes (14): FaceCloud, cover, points, FacePoint, face, normal, on_edge, point (+6 more)

### Community 111 - "part21.cpp"
Cohesion: 0.20
Nodes (9): append_utf8(), ExchangeFile::find(), hex_value(), is_digit(), is_ignored(), is_letter(), is_lower(), is_upper() (+1 more)

### Community 112 - "Occurrence"
Cohesion: 0.15
Nodes (13): Part, check, model, name, source, stated_tolerance, units, Units (+5 more)

### Community 113 - "KindRule"
Cohesion: 0.12
Nodes (15): Totals, closed_solids, edges, edges_by_kind, edges_not_measured, faces, faces_beyond_edges, faces_by_kind (+7 more)

### Community 114 - "Program"
Cohesion: 0.10
Nodes (19): Compiled, diagnostics, program, FaceSet, InstanceInfo, path, Program, bounds (+11 more)

### Community 115 - "Viewed"
Cohesion: 0.13
Nodes (14): Viewed, edges, errors, faces, faces_not_exact, file, not_drawn, note (+6 more)

### Community 116 - "PatchId"
Cohesion: 0.15
Nodes (11): PatchId, face, instance, node, meet(), Sheet, count, flat (+3 more)

### Community 117 - "check"
Cohesion: 0.27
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
Cohesion: 0.11
Nodes (15): Surface, farthest, limited, no_bound, normals, note, open, patch (+7 more)

### Community 122 - "Sha256"
Cohesion: 0.08
Nodes (25): FaceSetInfo, bound_only, bounds, closed, exact, faces, id, inside_out (+17 more)

### Community 123 - "History"
Cohesion: 0.11
Nodes (11): Command, History, labels_, revisions_, Apply, apply(), History::apply(), History::History() (+3 more)

### Community 124 - "Parser"
Cohesion: 0.11
Nodes (16): Node, args, id, inputs, kind, name, resources, suppressed (+8 more)

### Community 125 - "Checker"
Cohesion: 0.16
Nodes (12): same_cycle(), XCoEdge, edge, reversed, XFace, id, loops, same (+4 more)

### Community 126 - "C1: cusp test and sweep tests"
Cohesion: 0.13
Nodes (15): XPart, angle, curves, edges, faces, length, measured, name (+7 more)

### Community 127 - "FaceCheck"
Cohesion: 0.14
Nodes (12): basis(), Form, degree, knots, name, points, same_sense, t0 (+4 more)

### Community 128 - "ImportResult"
Cohesion: 0.09
Nodes (18): ImportResult, accounting, assembly, cancelled, census, diagnostics, file, parts (+10 more)

### Community 129 - "Level"
Cohesion: 0.12
Nodes (16): Level, block, cells, face, face0, place, upper, use (+8 more)

### Community 130 - "emit_solid"
Cohesion: 0.27
Nodes (9): name(), number(), probe(), read_points(), side_of(), text_of(), vector(), write_json() (+1 more)

### Community 131 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.15
Nodes (11): KindRule, kind, meaning, needs_source, roles, RoleRule, expect, meaning (+3 more)

### Community 132 - "compile.cpp"
Cohesion: 0.13
Nodes (16): LeafRange, lower_ok, upper_ok, value, finish_placement(), intersection(), is_primitive(), leaf_eval() (+8 more)

### Community 133 - "fg/view_page.html"
Cohesion: 0.15
Nodes (11): The page of fg view is embedded in the tool as bytes at build time, Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind, Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends, A link can open the page on one colouring and one picked edge, Not converted: deferred, unsupported and unknown entity types, each with its count, Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part, A link can open the page on one slice, one layer and one probed sample, WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection (+3 more)

### Community 134 - "Box3"
Cohesion: 0.14
Nodes (14): XShell, boundary, closed, e, f, faces, genus, id (+6 more)

### Community 135 - "reader_assembly.cpp"
Cohesion: 0.13
Nodes (14): pair_key(), Reader::add_occurrence(), Reader::adopt(), Reader::build_part(), Reader::component_for_group(), Reader::component_for_product(), Reader::placement_from_mapped_item(), Reader::placement_from_relationship() (+6 more)

### Community 136 - "string"
Cohesion: 0.15
Nodes (11): Header, author, authorization, description, implementation_level, name, organization, originating_system (+3 more)

### Community 137 - "reader_test.cpp"
Cohesion: 0.10
Nodes (20): Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document, P1 pass criteria results: all twelve pass (184 of 184 tests on each compiler), M0 pass criteria: a clean build and passing tests on both presets, an empty benchmark document, the format check, P1 criterion 1: exchange-file parsing, P1 criterion 3: geometry within one unit in the last place, P1 criterion 4: units (the mm, inch and metre models agree), P1 criterion 5: topology checks (closed, oriented, genus; damaged models report their defect), P1 criterion 6: assemblies (tree and transforms, both mechanisms) (+12 more)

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
Cohesion: 0.09
Nodes (32): Brute, distance, brute_nearest(), t, curve(), hyperbola_ref(), parabola_ref(), query_point() (+24 more)

### Community 143 - "Share"
Cohesion: 0.17
Nodes (12): ValueKind, Binary, Derived, Enum, Integer, List, Omitted, Other (+4 more)

### Community 144 - "FaceSetInfo"
Cohesion: 0.20
Nodes (6): Seen, cancelled, finished, started, TestImporter, seen_

### Community 147 - "Field"
Cohesion: 0.13
Nodes (11): Certify, Exact, None, Witness, Field, certified_, Hash, Memory (+3 more)

### Community 148 - "view_slices.cpp"
Cohesion: 0.29
Nodes (8): base64(), evaluate_slices(), put(), put_f32(), put_f32_up(), put_f64(), vector(), view_slices_json()

### Community 149 - "reader.cpp"
Cohesion: 0.16
Nodes (11): read(), Reader::diag(), Reader::enum_text(), Reader::get(), Reader::is_view(), Reader::label(), Reader::Reader(), Reader::src() (+3 more)

### Community 150 - "ImporterRegistry"
Cohesion: 0.13
Nodes (4): ImporterRegistry, importers_, Importer, make_importer()

### Community 151 - "Dump"
Cohesion: 0.07
Nodes (23): Digest, Sha256, buffer_, bytes_, filled_, state_, Dump, bytes_ (+15 more)

### Community 152 - "view"
Cohesion: 0.21
Nodes (10): html_text(), index_page(), inspect(), run(), view(), A shape file has no edges to draw: the slices then give the size of the view, Largest file (5.83 MB): fg inspect --json takes 129 ms and 24.1 MB of peak memory, What exists after P1: the reader, fg inspect, fg view, the engine facade (+2 more)

### Community 153 - "Result"
Cohesion: 0.13
Nodes (16): Accuracy, bound_mm, error_mm, Context, Metric, name, unit, value (+8 more)

### Community 154 - "Frame3"
Cohesion: 0.15
Nodes (20): compose(), cross(), dot(), Frame3, origin, x, y, z (+12 more)

### Community 155 - "between"
Cohesion: 0.21
Nodes (12): random_frame(), random_part(), random_scene(), random_tree(), Scene, graph, root, SceneOptions (+4 more)

### Community 156 - "shape_test.cpp"
Cohesion: 0.16
Nodes (7): A7: a closed shell that is not the boundary of a solid (faces cross or overlap) is still answered as certified: a known gap, found in three files of the BenchCAD edit set, Criterion 33 passes: 0 disagreements at 3,158,380 points; certified points on the 1,588 public files from 81.8% to 90.3%, fully certified files from 1,248 to 1,399, none lost, Why the remaining faces are not evaluated: 8,312 for their surface kind, 49 for an open boundary, 6 for a hyperbola that is all but two lines, 2 for an edge without a curve; none only for a B-spline curve or a parabola, P2 criterion 33, real files: 0 sign disagreements, every fully certified file still is, no face left out only because of an edge of these kinds, sample_files(), TEST(), top_folder()

### Community 157 - "CodeCount"
Cohesion: 0.24
Nodes (4): below(), corrupt(), read_file(), TEST()

### Community 158 - "Loaded"
Cohesion: 0.15
Nodes (12): at(), Loaded, box, cloud, diagnostics, file, model, program (+4 more)

### Community 159 - "engine.cpp"
Cohesion: 0.09
Nodes (29): SurfaceJob, Engine::create(), Engine::evaluate(), Engine::surface(), EvalJob::EvalJob(), EvalJob::Impl, options, points (+21 more)

### Community 160 - "FaceSum"
Cohesion: 0.20
Nodes (10): FaceSum, limit, lower, lowest, ok, own, q, told (+2 more)

### Community 161 - "Damage"
Cohesion: 0.22
Nodes (7): Damage, code, data, id, line, name, remain

### Community 162 - "run"
Cohesion: 0.05
Nodes (35): dump(), main(), make_points(), make_runs(), run(), Runs, body, poses (+27 more)

### Community 163 - "TEST"
Cohesion: 0.15
Nodes (5): code_of(), mirrored(), model_of(), stretched(), TEST()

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
Cohesion: 0.48
Nodes (3): lower(), Reader::unit_factor(), si_exponent()

### Community 169 - "P1.11: fg inspect and its stored reports, with bounding boxes in mm"
Cohesion: 0.24
Nodes (6): Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census, Reader, report and view decisions as built in P1 (R1 to R9), The inspection tool: fg inspect <file> [--json], P1.11: fg inspect and its stored reports, with bounding boxes in mm, fg inspect run as a user starts it on four test models: the output equals the stored report byte for byte and the exit code says whether there are errors, StoredReport

### Community 170 - "Cell"
Cohesion: 0.25
Nodes (8): Cell, count, error, first, side, x, y, z

### Community 171 - "Evaluator"
Cohesion: 0.22
Nodes (5): Evaluator, SurfaceOptions, max_cells, tolerance, extract()

### Community 172 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.29
Nodes (7): XSolid, box_max, box_min, has_box, id, name, shells

### Community 173 - "One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which"
Cohesion: 0.15
Nodes (4): P1.6: geometry and topology into brep::Model, Reader::bound(), Reader::edge(), Reader::shell()

### Community 175 - "run_benchmarks"
Cohesion: 0.24
Nodes (9): Benchmark, body, name, is_selected(), peak_memory_bytes(), Registry, benchmarks_, run() (+1 more)

### Community 176 - "SignBy"
Cohesion: 0.33
Nodes (6): Foot, apex, distance, normal, point, side

### Community 177 - "Hand"
Cohesion: 0.33
Nodes (5): Sample, closest, face, gradient, value

### Community 178 - "Crossing"
Cohesion: 0.20
Nodes (9): Triangle, c, crossing, suspect, Crossing, cells, n, p (+1 more)

### Community 179 - "Solid"
Cohesion: 0.14
Nodes (14): both(), only(), Pair, leaf, solid, twin, Solid, cloud (+6 more)

### Community 180 - "Kind"
Cohesion: 0.33
Nodes (6): Kind, Arc, Ray, Rim, Ruling, Tube

### Community 181 - ".range_of"
Cohesion: 0.40
Nodes (4): Answer, Outcome, Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?, Source Nodes

### Community 182 - "Found"
Cohesion: 0.40
Nodes (4): Nearest, distance, point, where

### Community 183 - "FootF"
Cohesion: 0.29
Nodes (7): FootF, n, off, s, sense, stretch, valid

### Community 184 - "Bricks"
Cohesion: 0.05
Nodes (28): Bricks, cells, grid, nodes, set, shape, slack, words (+20 more)

### Community 185 - "State"
Cohesion: 0.40
Nodes (5): State, Ignored, Reported, Unseen, Used

### Community 186 - "check"
Cohesion: 0.18
Nodes (9): check(), fingerprint(), short_number(), Fingerprint, code, complete, equation, frame (+1 more)

### Community 187 - "Cell"
Cohesion: 0.25
Nodes (8): Cell, child, live, near, near_count, x, y, z

### Community 188 - "Shape"
Cohesion: 0.22
Nodes (9): As built in step 2b: the canonical JSON document is the shape file; diff and the store for imported data are not built yet, Serialization: one canonical JSON document that always produces the same bytes, Part 2b: fields without STEP, the shape file; 321 of 321 tests pass on both compilers, Part 2b, fields without STEP: a shape file that fg probe and fg view accept; it is the graph's own canonical JSON, Part 2b is done: a shape can be written as a file without STEP; fg probe and fg view take a shape file, Shape, features, graph (+1 more)

### Community 189 - "Named"
Cohesion: 0.20
Nodes (9): Named, face, feature, info, node, occurrence, owner, part (+1 more)

### Community 190 - "Closest"
Cohesion: 0.20
Nodes (9): Closest, distance, error_bound, found, patch, point, point_error, status (+1 more)

### Community 194 - "face_cloud"
Cohesion: 0.25
Nodes (12): chart(), face_cloud(), face_loops(), loop_points(), LoopPoints, on_twin_surface(), surface_point(), to_boundary() (+4 more)

### Community 195 - "FootT"
Cohesion: 0.33
Nodes (6): FootT, dist, ok, q, rho, stretch

### Community 196 - "Fate"
Cohesion: 0.33
Nodes (6): Fate, count, error, side, split, words

### Community 197 - "Surface"
Cohesion: 0.25
Nodes (7): Surface, box, boxed, frame, kind, params, source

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
Cohesion: 0.24
Nodes (3): BrickEngine::build(), BrickEngine::create(), pinned()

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
Cohesion: 0.50
Nodes (3): Stage 1: preparing a part, Stage 2: simulations on the GPU, Step 5: the engine on the GPU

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

### Community 216 - "string_view"
Cohesion: 0.33
Nodes (4): ParseLimits, max_nesting, NameEq, parse_exchange_file()

### Community 217 - "Hand"
Cohesion: 0.33
Nodes (5): Hand, k, p, shape, value

### Community 218 - "Placed"
Cohesion: 0.33
Nodes (6): Placed, frame, k, node, scale, shape

### Community 219 - "load_model"
Cohesion: 0.70
Nodes (3): edited(), load_model(), text_of()

### Community 220 - "Step 4: the GPU speed check"
Cohesion: 0.33
Nodes (5): Not in this step, Pass marks, Points and parts, Step 4: the GPU speed check, What is compared

### Community 221 - "Crossing"
Cohesion: 0.40
Nodes (4): Crossing, at, certain, piece

### Community 222 - "Sweep"
Cohesion: 0.40
Nodes (5): Sweep, Full, Half, Major, Minor

### Community 223 - "Answer"
Cohesion: 0.18
Nodes (10): Answer, bound, face, gx, gy, gz, state, value (+2 more)

### Community 224 - "Step 4: the GPU speed check"
Cohesion: 0.40
Nodes (4): Limits, Step 4: the GPU speed check, The numbers, What it tells us

### Community 225 - "R5: bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed"
Cohesion: 0.50
Nodes (3): The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges, Unverified: the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves, Not verified, and known limits: no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only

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
Cohesion: 0.50
Nodes (3): The fingerprint of a part, The four marks, What it does not do

### Community 230 - "Star"
Cohesion: 0.25
Nodes (5): Star, corner, hole, kHalf, kSides

### Community 231 - "State"
Cohesion: 0.40
Nodes (5): State, kAskReference, kCertified, kSideOpen, kUnknown

### Community 232 - "dot"
Cohesion: 0.09
Nodes (46): As built in part 2d: edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three rings test a torus face of any outline, Criterion 31 passes: 269,621 points on the faces of 20 models, no confident wrong answer, 0 "cannot tell", P2 criterion 31, in-trim: a surface point is on the right side of such an edge; "cannot tell" is allowed, a confident wrong answer fails, cross(), dot(), Tri, Maybe, No (+38 more)

### Community 234 - "Context"
Cohesion: 0.50
Nodes (3): Context, stated, units

### Community 237 - "XDiag"
Cohesion: 0.40
Nodes (5): XDiag, code, id, line, n

### Community 241 - "Placement"
Cohesion: 0.50
Nodes (4): Placement, Failed, Ok, Unsupported

## Knowledge Gaps
- **1828 isolated node(s):** `file`, `page`, `status`, `note`, `parts` (+1823 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 2649 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **12 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `cstdint` to `emit_solid`, `compile.cpp`, `interactives/index.html`, `Reference documents and reading rules (brief section 11)`, `Builder`, `Named`, `Brief, Phases and Plan`, `TEST`, `TEST`, `vec.h`, `Field`, `view_slices.cpp`, `Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties`, `Dump`, `PFace`, `Frame3`, `Engine`, `reader_test.cpp`, `engine.cpp`, `Loaded`, `run`, `Extent`, `TEST`, `Counter`, `Diagnostics Counts`, `TEST`, `Hand`, `TEST`, `reference.cpp`, `Crossing`, `TEST`, `Bricks`, `PFace`, `Edge`, `write_parts`, `Closest`, `Diagnostic Severity`, `face_cloud`, `Ring`, `Case`, `TEST`, `job.cpp`, `Curve`, `LeafSample`, `brep/model.h`, `ImportResult`, `Line`, `ShortArc`, `Seen`, `bricks_build.cpp`, `Hand`, `Dump`, `reader_test.cpp`, `Answer`, `Star`, `Elements`, `dot`, `FileInfo`, `harness.cpp`, `PatchId`, `check`, `Sample`, `.parse_param`, `Surface`, `Sha256`, `FaceCheck`?**
  _High betweenness centrality (0.117) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Reader` (e.g. with `R3: a saved view (draughting model) places nothing` and `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields`) actually correct?**
  _`Reader` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `file`, `page`, `status` to the rest of the system?**
  _1828 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.07196969696969698 - nodes in this community are weakly interconnected._
- **Why does `Reader` connect `report_test.cpp` to `ImportResult`, `Parser`, `Layers and modules (kernel, import, product, client) and their dependency order`, `Exchange-File Records`, `reader_assembly.cpp`, `Reference documents and reading rules (brief section 11)`, `docs/OPEN_QUESTIONS.md`, `Field`, `reader.cpp`, `express_attrs.py`, `One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which`, `One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which`, `FaceSetInfo`, `State`, `ByteSource`, `Diagnostics`, `cstdint`, `specs/P1.md`, `Context`, `Occurrence`, `Placement`?**
  _High betweenness centrality (0.068) - this node is a cross-community bridge._
- **Are the 10 inferred relationships involving `Graph` (e.g. with `write_json()` and `write_text()`) actually correct?**
  _`Graph` has 10 INFERRED edges - model-reasoned connections that need verification._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.022727272727272728 - nodes in this community are weakly interconnected._
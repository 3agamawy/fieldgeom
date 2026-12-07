# Graph Report - fieldgeom  (2026-12-06)

## Corpus Check
- 219 files · ~339,065 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 61 file(s) not represented in the graph (top: .stp 51, .cmake 5, (none) 4)

## Summary
- 4768 nodes · 11610 edges · 183 communities (173 shown, 10 thin omitted)
- Extraction: 88% EXTRACTED · 12% INFERRED · 0% AMBIGUOUS · INFERRED: 1378 edges (avg confidence: 0.87)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `bc613362`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Reader
- Parser
- P3: GPU evaluation
- Layers and modules (kernel, import, product, client) and their dependency order
- Exchange-File Records
- Obtained: 53 documents, sorted by first author, each title linked to where it can be read
- interactives/index.html
- Reference documents and reading rules (brief section 11)
- report_test.cpp
- NearEdges
- docs/OPEN_QUESTIONS.md
- fg/view_page.html
- Brief, Phases and Plan
- TEST
- TEST
- B-rep Topology Types
- TEST
- cstdint
- between
- docs/OPEN_QUESTIONS.md
- Fixture Solid Builders
- sqr
- Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties
- string
- P1: STEP reader (own, read-only)
- Decisions made by the user (U1 to U17)
- The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces
- .lower
- P3: GPU evaluation
- Assembly Reader
- reader_test.cpp
- .hi
- Reference documents and reading rules (brief section 11)
- vector
- Extent
- primitive.cpp
- Scene
- Diagnostics Test Helpers
- specs/P1.md
- View Page Builder
- ApiVersion
- Diagnostics Counts
- Decisions made by the user (U1 to U17)
- JsonValue
- Schema
- docs/OPEN_QUESTIONS.md
- docs/ARCHITECTURE.md
- reader_test.cpp
- Fixture Part Writers
- TEST
- Stretch
- FaceSetInfo
- TEST
- feature/check.cpp
- TEST
- face_set.cpp
- TEST
- PFace
- TEST
- History
- write_parts
- Model
- Diagnostic Severity
- P1: STEP reader (own, read-only)
- B-spline Forms
- Scratch
- EvalOptions
- ByteSource
- features.cpp
- Expected Part Data
- job.cpp
- brep/model.h
- Op
- Job
- ImportResult
- TEST
- fg/main.cpp
- File Header
- vector
- Dump
- Expected Geometry Data
- harness.cpp
- Box3
- TEST
- plain_field
- feature.h
- Engine
- Web Stack Licences
- FaceName
- Dump
- TEST
- random_part
- reader_test.cpp
- One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which
- express_attrs.py
- Features
- Damage Records
- Vec3
- plain_field
- sqr
- P1: STEP reader (own, read-only)
- JsonValue
- cli_test.cpp
- Real Files Tests
- One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which
- sha256.cpp
- bezier_test.cpp
- harness.cpp
- Importer
- bezier.cpp
- Occurrence
- KindRule
- TEST
- part21.cpp
- shape_test.cpp
- check
- Closest
- .parse_param
- ImporterRegistry
- FileSource
- Reader::face
- Loaded
- Parser
- Checker
- C1: cusp test and sweep tests
- FaceCheck
- XFile
- PatchId
- emit_solid
- Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?
- ApiVersion
- Context
- Box3
- SceneSolid
- string
- Box3
- Named
- FaceSet::Data
- interactives/w11-whole-stack.html
- bytes_of
- Scratch
- Share
- FaceSetInfo
- E13: on a torus the probes are twelve fixed places and a short step to either side of the middle of every edge; found by four public NIST files where 10 small patches stayed unevaluated
- Truth
- engine.h
- Hooks: what each earlier item must leave in place so that Phase 4 is cheap
- put
- TEST
- The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn
- Level
- express_attrs.py
- shape_test.cpp
- CodeCount
- Reader::unit_factor
- string_view
- to_json
- XSolid
- first
- Share
- Reader::unit_factor
- ImportJob
- Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?
- SignBy
- Nearest
- Frame3
- SignBy
- Hand
- XDiag
- JobContext
- Context
- .range_of
- Found
- Sweep
- State
- expected_models.inc
- Parsed
- Placement
- check_view.sh

## God Nodes (most connected - your core abstractions)
1. `Reader` - 169 edges
2. `Vec3` - 146 edges
3. `IVec3` - 93 edges
4. `Graph` - 92 edges
5. `Attrs` - 90 edges
6. `Interval` - 84 edges
7. `Parser` - 74 edges
8. `JsonWriter` - 64 edges
9. `NodeId` - 61 edges
10. `Diagnostics` - 57 edges

## Surprising Connections (you probably didn't know these)
- `R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable` --rationale_for--> `Diagnostics`  [INFERRED]
  docs/DECISIONS.md → include/fieldgeom/core/diagnostic.h
- `H5: a shape file is told by its content (it starts with a brace), not by its name` --rationale_for--> `Engine::load()`  [INFERRED]
  docs/DECISIONS.md → src/api/engine.cpp
- `check()` --implements--> `P1.7: validation and measured tolerance`  [INFERRED]
  src/brep/check.cpp → docs/TASKS.md
- `Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings` --semantically_similar_to--> `The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn`  [INFERRED] [semantically similar]
  README.md → docs/reports/P1.md
- `R3: a saved view (draughting model) places nothing` --rationale_for--> `Reader`  [INFERRED]
  docs/DECISIONS.md → src/step/reader_impl.h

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

## Communities (183 total, 10 thin omitted)

### Community 0 - "Reader"
Cohesion: 0.09
Nodes (36): ParseLimits, max_nesting, append_real(), append_utf8(), ExchangeFile::find(), hex_value(), is_digit(), is_ignored() (+28 more)

### Community 1 - "Parser"
Cohesion: 0.02
Nodes (88): Attrs, axis, basis_curve, bound, bound_orientation, cfs_faces, circle_radius, closed_shell_element (+80 more)

### Community 2 - "P3: GPU evaluation"
Cohesion: 0.06
Nodes (78): Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992, Inverted trajectory: the swept field is the smallest tool distance over the motion, What the reading changed, and what each source contributed (section 15), Fallback and independent check: ray crossing parity; the generalized winding number is the replacement, Spatial cache (section 7): the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU, Stock update and provenance (Phase 2): first_cut_move is recorded at insertion time, Subdivision: a cell is split when its pruned program has too many leaves; the hierarchy is wide and shallow, Sweep methods: LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4 (+70 more)

### Community 3 - "Layers and modules (kernel, import, product, client) and their dependency order"
Cohesion: 0.07
Nodes (40): Engine API (section 12): what product-ready from day one means in code, Field graph (section 3): nodes, parameters and ids, Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult, Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core, Layers and modules (kernel, import, product, client) and their dependency order, Module api (fg::api): engine facade, job system, importer and exporter registry, Client bindings (Python fieldgeom, P2): nanobind wrappers over the facade, Module brep (fg::brep): neutral B-rep data, topology validation, the face-set kernel (+32 more)

### Community 4 - "Exchange-File Records"
Cohesion: 0.06
Nodes (44): ExchangeFile, cancelled, complete, data_sections, header, header_records, id_index, instances (+36 more)

### Community 5 - "Obtained: 53 documents, sorted by first author, each title linked to where it can be read"
Cohesion: 0.06
Nodes (32): Node kinds: primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep, Each page sits in an iframe whose height follows a message (fgH) posted through shim.js, Part one: B-rep versus field (w01 to w05), Part three: fields through the whole stack (w11), Part two: CPU versus GPU (w06 to w10), Eleven explainer pages, one line each on what it shows, Served by GitHub Pages from docs/ on main (docs/.nojekyll), The pictures in img/ are what the top README shows, taken from the pages in a headless browser (+24 more)

### Community 6 - "interactives/index.html"
Cohesion: 0.06
Nodes (51): Crossing, at, certain, piece, Piece, box, degree, first (+43 more)

### Community 7 - "Reference documents and reading rules (brief section 11)"
Cohesion: 0.09
Nodes (37): P1.6: geometry and topology into brep::Model, pair_key(), Reader::add_occurrence(), Reader::adopt(), Reader::build_part(), Reader::component_for_group(), Reader::component_for_product(), Reader::loose_solids() (+29 more)

### Community 8 - "report_test.cpp"
Cohesion: 0.04
Nodes (28): Reader, built_as_, built_stamp_, cancelled_, component_group_, component_of_product_, contexts_, ctx_ (+20 more)

### Community 9 - "NearEdges"
Cohesion: 0.29
Nodes (6): PieceTangent, only, way, NearEdges, near, ways

### Community 10 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.06
Nodes (38): Attrs::Attrs(), Reader::is(), Attr, index, owner, Schema::get(), Ent, None (+30 more)

### Community 11 - "fg/view_page.html"
Cohesion: 0.10
Nodes (14): The page of fg view is embedded in the tool as bytes at build time, The executable fg, from main.cpp, linked to the command library, The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges, The page writes its counts and status into data attributes of the body for checks from outside, Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind, Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends, A link can open the page on one colouring and one picked edge, Not converted: deferred, unsupported and unknown entity types, each with its count (+6 more)

### Community 12 - "Brief, Phases and Plan"
Cohesion: 0.11
Nodes (40): Dir2, c, s, Stretch, a, b, d0, d1 (+32 more)

### Community 13 - "TEST"
Cohesion: 0.10
Nodes (10): block_with_hole(), compiled(), data(), must(), plate_with_two_holes(), same_bits(), status_of(), stored() (+2 more)

### Community 14 - "TEST"
Cohesion: 0.08
Nodes (26): Graph, next_node_, next_param_, NodeId, v, compile(), count_references(), owner_of() (+18 more)

### Community 15 - "B-rep Topology Types"
Cohesion: 0.05
Nodes (20): count(), data(), fresh_folder(), json_number(), load(), load_path(), Loaded, engine (+12 more)

### Community 16 - "TEST"
Cohesion: 0.11
Nodes (24): Composition rules for distance classes: union, intersection, difference, offset, sweep, Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId, Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle, Not given yet: a stable face name across re-imports, and names for the pieces of a split face, D2: four reference papers are still missing; none blocks a decision in Phase 1 or 2, D3: the review of libfive and nTop is still owed before M7, Q4.1 Views and sections, Q4.2 Dimensions and annotations (+16 more)

### Community 17 - "cstdint"
Cohesion: 0.06
Nodes (35): A6: inside or outside by rays in a file with large gaps: a known limit, not a question for the user, Two defects were found by the check on real files and fixed, each with a test of its own, FaceSet, data_, FaceSetQuery, hierarchy, rays_only, box_distance() (+27 more)

### Community 18 - "between"
Cohesion: 0.06
Nodes (38): JsonError, column, line, message, JsonLimits, max_bytes, max_depth, JsonValue (+30 more)

### Community 19 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.08
Nodes (24): JsonWriter, after_key_, levels_, out_, append_string(), json_string(), JsonWriter::before_value(), JsonWriter::begin_array() (+16 more)

### Community 20 - "Fixture Solid Builders"
Cohesion: 0.07
Nodes (36): CheckOptions, imported_samples, samples, sectors, seed, check(), Checker, leaves_ (+28 more)

### Community 21 - "sqr"
Cohesion: 0.09
Nodes (26): CoEdge, edge, reversed, Face, complete, loops, name, same_sense (+18 more)

### Community 22 - "Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties"
Cohesion: 0.10
Nodes (43): sqr(), sqrt(), clamp(), direction(), rad(), box_value(), capsule_value(), cone_value() (+35 more)

### Community 23 - "string"
Cohesion: 0.16
Nodes (19): box_solid(), bracket_solid(), cone_apex_solid(), cone_bare_apex_solid(), cross_hole_solid(), cut_cone_solid(), cut_cylinder_solid(), cylinder_solid() (+11 more)

### Community 24 - "P1: STEP reader (own, read-only)"
Cohesion: 0.05
Nodes (56): Kill criterion after M3: stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, Milestones M0 to M7, Version 1: a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7, Reading list in priority A (read fully) and B (skim), Step-first draft: Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it, P4 as drafted: orbit view of GPU meshes, sections, click-to-probe, error-bound heat map, deviation against an uploaded STL, a runbook, Reading split by phase: Phase 1 papers read now, the rest when their phase begins, Plan: Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5) (+48 more)

### Community 25 - "Decisions made by the user (U1 to U17)"
Cohesion: 0.05
Nodes (74): As built in part 2d: edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three rings test a torus face of any outline, Criterion 31 passes: 269,621 points on the faces of 20 models, no confident wrong answer, 0 "cannot tell", P2 criterion 31, in-trim: a surface point is on the right side of such an edge; "cannot tell" is allowed, a confident wrong answer fails, Tri, Maybe, No, Yes, sqr_norm() (+66 more)

### Community 26 - "The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces"
Cohesion: 0.05
Nodes (50): Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins), Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only, Certify::Exact: a failed check escalates to a branch-and-bound closest-point search, Closest point on an edge curve: line and circle in closed form, ellipse by an interval-isolated quartic, Distance to one trimmed face: the interior term (foot points) and the boundary term (edges), Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box, What a result from a face set promises: certified, with rounding, in-trim and tolerance terms, What the tests must show before the face set is relied on (section 4.11) (+42 more)

### Community 27 - ".lower"
Cohesion: 0.10
Nodes (24): Resources, Context, identity, path, scale, to_local, describe(), finish_placement() (+16 more)

### Community 28 - "P3: GPU evaluation"
Cohesion: 0.11
Nodes (15): GPU bricks and local frames (P3): data is re-expressed relative to the brick origin in float64, then rounded to FP32, Step 4: GPU speed check at equal error bound, The CUDA Toolkit is not installed; it needs approval, asked when P3 is next, How to build: tools/build.ps1 (default and clang-cl presets, -Bench, -Format, -Clean), Development machine: Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB, Caution: any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for, Python 3.12.0 (py launcher), 3.10, and Miniconda 3.11.4 first on PATH, float64 runs at 1/32 of the float32 rate on the GTX 1080 (+7 more)

### Community 29 - "Assembly Reader"
Cohesion: 0.06
Nodes (33): FaceSetInfo, bound_only, bounds, closed, exact, faces, id, inside_out (+25 more)

### Community 30 - "reader_test.cpp"
Cohesion: 0.06
Nodes (30): SurfaceGeom, big, frame, k, kind, r, cross(), prepare() (+22 more)

### Community 31 - ".hi"
Cohesion: 0.07
Nodes (25): Later, as their own steps: commands that design features, recognising features on imported parts, fillets, shells, patterns, drafts and threads, Criterion 24 passes: 9,348 and 7,503 slice samples of the two example shapes equal their probes in every bit, Criterion 25 passes: on the wall at most 2.6e-15 mm before and 5.3e-15 mm after the edit, 17,300 far points with 0 differing in any bit, undo gives the first file back byte for byte, Criterion 26 passes: the 35 mm hole reports changed (open on 24 of 72 sides) with where and remedy; 60 mm reports broken, Criterion 27 passes: waiting, missing and not found as stated; "wall" still resolves after the rebuild as a counterbored hole; 16 references, 0 by a guess, Criterion 28 passes: on eight models every face is in a feature or unrecognised, none in both and none in neither, Sign on two public cone-band STEP files (local): 102.881 mm3 against the known 102.625, 1.14 standard errors off, every answer certified, What exists after part 2c: features and datums in the shape file, eleven commands with undo, a state for every feature, coverage, fg features and --set (+17 more)

### Community 32 - "Reference documents and reading rules (brief section 11)"
Cohesion: 0.08
Nodes (13): real(), Shape, single(), Units, write_assembly(), write_parts(), extrusion(), rational_curve() (+5 more)

### Community 33 - "vector"
Cohesion: 0.08
Nodes (29): Param, id, name, value, ParamId, v, check_node(), describe() (+21 more)

### Community 34 - "Extent"
Cohesion: 0.06
Nodes (30): on_twin_surface(), Twin, g, root, as_splines(), ask_refused(), at(), Case (+22 more)

### Community 35 - "primitive.cpp"
Cohesion: 0.09
Nodes (22): EvalJob, Engine::evaluate(), EvalJob::EvalJob(), EvalJob::Impl, options, points, samples, scene (+14 more)

### Community 36 - "Scene"
Cohesion: 0.11
Nodes (18): C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH, Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft, fg probe (planned): distance, sign, face and instance id, bound and status at a point, TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4), cpp-httplib (MIT, planned for the service in P4), GoogleTest 1.18.0 (BSD-3-Clause, tests only), Mongoose was checked and excluded (GPL version 2 or commercial), nanobind (BSD-3-Clause, planned for the Python bindings in P2) (+10 more)

### Community 37 - "Diagnostics Test Helpers"
Cohesion: 0.15
Nodes (24): add(), box_void_solid(), check_solid(), circle_as_spline(), cross(), slope(), curve_param(), curve_point() (+16 more)

### Community 38 - "specs/P1.md"
Cohesion: 0.05
Nodes (24): Process decisions (P1 to P9), D1: the text of the ISO STEP standards was not obtained; what could not be verified, Legal and licensing rules (brief section 7), Working agreements (brief section 8), Koch et al. 2019: ABC, a big CAD model dataset, Brute-force reference: surface samples are kept only where the composite field changes sign, Property tests on random scenes of two to eight primitives, P1 criterion 12: every real file under samples/ loads (+16 more)

### Community 39 - "View Page Builder"
Cohesion: 0.12
Nodes (31): Root, simple, x, abs(), certainly_less(), down(), hull(), Interval (+23 more)

### Community 41 - "ApiVersion"
Cohesion: 0.07
Nodes (16): BSplineCurve, degree, knots, points, weights, by_definition(), cubic(), distance_to_polyline() (+8 more)

### Community 42 - "Diagnostics Counts"
Cohesion: 0.06
Nodes (24): both(), compare(), load(), only(), Pair, leaf, solid, twin (+16 more)

### Community 43 - "Decisions made by the user (U1 to U17)"
Cohesion: 0.07
Nodes (22): Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell, Stock = base minus the union of sweeps: exact inside, lower bound outside, Question for the user: parametric feature history, API-first, or both?, M1 was the closed-form cusp test, 0.6251 um, Decisions made by the user (U1 to U17), Hook C1 and C2: a sweep is a leaf with the move index as its instance; cells record the first move that cut them, Q2.1 Setups (the stock may be the result of the previous setup), Q2.2 Tool library (+14 more)

### Community 44 - "JsonValue"
Cohesion: 0.06
Nodes (28): As built in step 2: an import becomes one field, api::Scene, PatchInfo, face, has_face, known, part, path, root (+20 more)

### Community 45 - "Schema"
Cohesion: 0.07
Nodes (34): Face, face, owner, FaceName, number, origin, role, FaceOrigin (+26 more)

### Community 46 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.08
Nodes (33): Distance classes (section 3.2): EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound, Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token, Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU, Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash, Deliberately left open (section 16), The web application (section 13), Ask the user for three real files: prismatic, with fillets and chamfers, with freeform surfaces, Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE (+25 more)

### Community 47 - "docs/ARCHITECTURE.md"
Cohesion: 0.06
Nodes (39): Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part, Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model, Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact, Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status, Face table of an imported solid: STEP entity id, name, surface kind and geometric signature, Machine models: a chain of axes with solids that are fields; collision is query::clearance, Mass properties as enclosures computed from ranges, Post-processors: one per target controller behind one interface; the G-code reader is the inverse (+31 more)

### Community 48 - "reader_test.cpp"
Cohesion: 0.11
Nodes (20): A7: a closed shell that is not the boundary of a solid (faces cross or overlap) is still answered as certified: a known gap, found in three files of the BenchCAD edit set, P1 pass criteria results: all twelve pass (184 of 184 tests on each compiler), 10,000 corrupted copies: no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s, Criterion 33 passes: 0 disagreements at 3,158,380 points; certified points on the 1,588 public files from 81.8% to 90.3%, fully certified files from 1,248 to 1,399, none lost, Real files (criterion 22): 0 disagreements between the sign and the ray count, Why the remaining faces are not evaluated: 8,312 for their surface kind, 49 for an open boundary, 6 for a hyperbola that is all but two lines, 2 for an edge without a curve; none only for a B-spline curve or a parabola, P1 criterion 1: exchange-file parsing, P1 criterion 2: damaged input (10,000 randomly corrupted copies, no crash and no hang) (+12 more)

### Community 49 - "Fixture Part Writers"
Cohesion: 0.09
Nodes (23): DatumKind, Axis, Frame, Plane, Point, Expect, None, Ring (+15 more)

### Community 50 - "TEST"
Cohesion: 0.14
Nodes (29): Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census, The inspection tool: fg inspect <file> [--json], P1.11: fg inspect and its stored reports, with bounding boxes in mm, to_string(), box(), box_text(), closed(), curve_kinds() (+21 more)

### Community 51 - "Stretch"
Cohesion: 0.16
Nodes (20): evaluate(), evaluate_with(), field_range(), max_of(), min_of(), neg_of(), offset_of(), run() (+12 more)

### Community 52 - "FaceSetInfo"
Cohesion: 0.07
Nodes (27): built_, Group, component, part, products, reps, usage_only, Mapped (+19 more)

### Community 53 - "TEST"
Cohesion: 0.15
Nodes (18): count_of(), expect_key(), face_text(), feature_text(), features(), finding(), joined(), label() (+10 more)

### Community 54 - "feature/check.cpp"
Cohesion: 0.10
Nodes (17): JobState, Cancelled, Failed, Queued, Running, Succeeded, ImportOptions, max_bytes (+9 more)

### Community 55 - "TEST"
Cohesion: 0.09
Nodes (20): Extent, edges_not_measured, faces_beyond_edges, max, min, valid, Reach, Arc (+12 more)

### Community 56 - "face_set.cpp"
Cohesion: 0.09
Nodes (33): compose(), cross(), dot(), Frame3, origin, x, y, z (+25 more)

### Community 57 - "TEST"
Cohesion: 0.10
Nodes (25): AddDatum, datum, AddNode, node, DeclareFeature, feature, RemoveDatum, id (+17 more)

### Community 58 - "PFace"
Cohesion: 0.10
Nodes (9): Scalar, bits(), block_with_hole(), edited(), one_of_everything(), points(), same_bits(), stored() (+1 more)

### Community 59 - "TEST"
Cohesion: 0.07
Nodes (4): dump(), many_instances(), TEST(), wrap()

### Community 60 - "History"
Cohesion: 0.11
Nodes (11): Command, History, labels_, revisions_, Apply, apply(), History::apply(), History::History() (+3 more)

### Community 61 - "write_parts"
Cohesion: 0.08
Nodes (25): ModelCheck, extent_max, extent_min, has_extent, measured_tolerance, solids, ShellCheck, boundary_edges (+17 more)

### Community 62 - "Model"
Cohesion: 0.06
Nodes (33): P1.9: census, accounting, diagnostics, Accounting, ignored, instances, reported, used, CensusEntry, count (+25 more)

### Community 63 - "Diagnostic Severity"
Cohesion: 0.08
Nodes (4): data(), report_of(), some_points(), TEST()

### Community 64 - "P1: STEP reader (own, read-only)"
Cohesion: 0.11
Nodes (7): main(), fetch(), main(), read_manifest(), main(), Out, main()

### Community 65 - "B-spline Forms"
Cohesion: 0.14
Nodes (15): encloses(), Exact, err_sign, exact_product(), exact_quotient(), rounded, exact_sqrt(), exact_sum() (+7 more)

### Community 66 - "Scratch"
Cohesion: 0.18
Nodes (8): Scratch, first_face, forward, parent, touched_edges, touched_vertices, uses, vertex_seen

### Community 67 - "EvalOptions"
Cohesion: 0.06
Nodes (30): Certify, Exact, None, Witness, Detail, closest, distance, field (+22 more)

### Community 68 - "ByteSource"
Cohesion: 0.33
Nodes (5): ByteSource, Engine::load(), ImporterRegistry::find(), read_all(), StepImporter

### Community 69 - "features.cpp"
Cohesion: 0.06
Nodes (24): at(), ball(), Case, k, shape, size, cases(), Cloud (+16 more)

### Community 70 - "Expected Part Data"
Cohesion: 0.09
Nodes (22): all_diagnostics(), Box, a, b, curve, text, circle(), count_at() (+14 more)

### Community 71 - "job.cpp"
Cohesion: 0.10
Nodes (3): random_vec(), TEST(), uniform()

### Community 72 - "brep/model.h"
Cohesion: 0.17
Nodes (25): Edge, curve, same_sense, source, t0, t1, v0, v1 (+17 more)

### Community 73 - "Op"
Cohesion: 0.17
Nodes (10): Op, Leaf, Max, MaxRange, Min, MinRange, Neg, Offset (+2 more)

### Community 74 - "Job"
Cohesion: 0.06
Nodes (18): full_tier(), at(), expect_honest(), half_width(), Loaded, box, cloud, diagnostics (+10 more)

### Community 75 - "ImportResult"
Cohesion: 0.07
Nodes (20): assembly_points(), box_of(), names(), reference(), RefPart, part, path, program (+12 more)

### Community 76 - "TEST"
Cohesion: 0.10
Nodes (19): html_text(), matrix(), Placeholders for the title, the report and the model that fg view fills in, view_model_json(), view_page(), ViewStats, chord_tolerance, edges (+11 more)

### Community 77 - "fg/main.cpp"
Cohesion: 0.22
Nodes (6): add_capped(), Builder, part_nodes_, part_used_, placed_, rank_

### Community 78 - "File Header"
Cohesion: 0.10
Nodes (18): Compiled, diagnostics, program, FaceSet, InstanceInfo, path, Program, bounds (+10 more)

### Community 79 - "vector"
Cohesion: 0.17
Nodes (15): bound_at_best(), DistanceClass, complete, inside, lipschitz, outside, DistanceKind, Exact (+7 more)

### Community 80 - "Dump"
Cohesion: 0.07
Nodes (26): Datum, args, id, kind, name, DatumId, v, Features (+18 more)

### Community 81 - "Expected Geometry Data"
Cohesion: 0.09
Nodes (14): compose(), edge_range(), emit_solid(), frame_of(), lengths(), flag(), reversed_loop(), rotate() (+6 more)

### Community 82 - "harness.cpp"
Cohesion: 0.10
Nodes (7): Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document, M0 pass criteria: a clean build and passing tests on both presets, an empty benchmark document, the format check, Version, major_version, minor_version, patch_version, TEST()

### Community 83 - "Box3"
Cohesion: 0.10
Nodes (11): As built in step 2: the facade is interface 0.2.0 and there is no Project yet, Job, core_, JobProgress, fraction, stage, state, LoadJob (+3 more)

### Community 84 - "TEST"
Cohesion: 0.07
Nodes (21): Diagnostic, code, effect, entity_id, entity_type, line, message, severity (+13 more)

### Community 85 - "plain_field"
Cohesion: 0.14
Nodes (15): changes_sign_near(), collect(), frame_of(), has_kind(), is_primitive(), kernel_sizes(), Placed, frame (+7 more)

### Community 87 - "feature.h"
Cohesion: 0.13
Nodes (4): Commands as built in step 2c: eleven typed commands applied all or none, History holds whole shapes, no branches yet; the JSON command record comes with the service (P4), Features as built in step 2c: Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fg::graph, stored in the shape file; owner_of and resolve by name only; not built: recognition, datums from faces, names for split faces, the feature tree in the view, FileSource::FileSource(), MemorySource::MemorySource()

### Community 88 - "Engine"
Cohesion: 0.10
Nodes (11): P1.10: engine facade, importer registry, import as a job, Engine, config_, EngineConfig, threads, ImporterRegistry, importers_, ImportJob (+3 more)

### Community 89 - "Web Stack Licences"
Cohesion: 0.17
Nodes (5): Sha256, buffer_, bytes_, filled_, state_

### Community 90 - "FaceName"
Cohesion: 0.11
Nodes (17): Coverage, in_features, unrecognised, State, Broken, Changed, Missing, NotChecked (+9 more)

### Community 91 - "Dump"
Cohesion: 0.10
Nodes (14): Builder, edge_of, edge_why, vertex_bad, Dump, bytes_, edge_numbers_, hash_ (+6 more)

### Community 92 - "TEST"
Cohesion: 0.11
Nodes (6): model_names(), read_file(), read_model(), TEST(), TEST_P(), update_wanted()

### Community 93 - "random_part"
Cohesion: 0.13
Nodes (16): Accuracy, bound_mm, error_mm, Context, Metric, name, unit, value (+8 more)

### Community 94 - "reader_test.cpp"
Cohesion: 0.11
Nodes (20): CurveKind, BSpline, Circle, Ellipse, Hyperbola, Line, Parabola, Unsupported (+12 more)

### Community 95 - "One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which"
Cohesion: 0.12
Nodes (7): box(), codes(), has(), kinds(), sides(), sphere(), TEST()

### Community 96 - "express_attrs.py"
Cohesion: 0.24
Nodes (10): P1.0: verify the public format sources and sample terms (entity table: 135 entities, no mismatch), cmd_check(), table_full(), cmd_show(), describe(), Entity, full_order(), main() (+2 more)

### Community 97 - "Features"
Cohesion: 0.06
Nodes (31): P1.1: core additions, B-rep data model, byte sources, Curve, frame, kind, params, source, spline, Model (+23 more)

### Community 98 - "Damage Records"
Cohesion: 0.24
Nodes (4): MemorySource, bytes_, FileSource::read_at(), MemorySource::read_at()

### Community 99 - "Vec3"
Cohesion: 0.06
Nodes (32): Instr, a, b, c, op, Leaf, bounds, instance (+24 more)

### Community 100 - "plain_field"
Cohesion: 0.17
Nodes (12): FaceCheck, bound_only, checked, covered, expect, name, resolved, samples (+4 more)

### Community 101 - "sqr"
Cohesion: 0.11
Nodes (19): Kind, Box, Capsule, Complement, Cone, Cylinder, Difference, FaceSet (+11 more)

### Community 102 - "P1: STEP reader (own, read-only)"
Cohesion: 0.12
Nodes (15): expect_accounting(), expect_assembly(), expect_diagnostics(), expected_files(), file_label(), GeneratedFile, TEST_P(), XFile (+7 more)

### Community 103 - "JsonValue"
Cohesion: 0.11
Nodes (7): Block, block, g, hole, part, block_with_hole(), TEST()

### Community 105 - "Real Files Tests"
Cohesion: 0.12
Nodes (16): P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`, Part 2b: fields without STEP, the shape file, Pass criteria, Pass criteria, Real files (criterion 22), Reported without a gate, Reported without a gate, Seeds (+8 more)

### Community 106 - "One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which"
Cohesion: 0.07
Nodes (27): Transform, Assembly, components, roots, Component, children, name, part (+19 more)

### Community 107 - "sha256.cpp"
Cohesion: 0.26
Nodes (6): Digest, sha256(), Sha256::block(), Sha256::finish(), Sha256::update(), to_hex()

### Community 108 - "bezier_test.cpp"
Cohesion: 0.10
Nodes (29): Brute, distance, brute_nearest(), t, circle_spline(), curve(), hyperbola_ref(), parabola_ref() (+21 more)

### Community 109 - "harness.cpp"
Cohesion: 0.12
Nodes (22): chart(), face_cloud(), face_loops(), FaceCloud, cover, points, FacePoint, face (+14 more)

### Community 110 - "Importer"
Cohesion: 0.25
Nodes (3): Importer, ImporterRegistry::add(), make_importer()

### Community 111 - "bezier.cpp"
Cohesion: 0.18
Nodes (9): Severity, Error, Info, Warning, Diagnostics::add(), Diagnostics::add_once(), Diagnostics::count(), Diagnostics::Diagnostics() (+1 more)

### Community 112 - "Occurrence"
Cohesion: 0.12
Nodes (16): Part, check, model, name, source, stated_tolerance, units, Probe (+8 more)

### Community 113 - "KindRule"
Cohesion: 0.12
Nodes (15): Totals, closed_solids, edges, edges_by_kind, edges_not_measured, faces, faces_beyond_edges, faces_by_kind (+7 more)

### Community 114 - "TEST"
Cohesion: 0.14
Nodes (10): first(), parse(), Parsed, diags, file, RecordingJob, cancel_after_, fractions (+2 more)

### Community 115 - "part21.cpp"
Cohesion: 0.13
Nodes (14): Viewed, edges, errors, faces, faces_not_exact, file, not_drawn, note (+6 more)

### Community 116 - "shape_test.cpp"
Cohesion: 0.33
Nodes (3): Criterion 23 passes: the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused, Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one, P2 criterion 23: a saved shape reads back as the same shape

### Community 117 - "check"
Cohesion: 0.31
Nodes (7): check(), check_shell(), distance_to(), number(), planar_area(), ref(), valid()

### Community 118 - "Closest"
Cohesion: 0.20
Nodes (9): Closest, distance, error_bound, found, patch, point, point_error, status (+1 more)

### Community 119 - ".parse_param"
Cohesion: 0.16
Nodes (10): As built in step 2: probe, closest_point, slice_points and slice, all taking the compiled program, SliceRequest, height, nx, ny, plane, width, probe() (+2 more)

### Community 120 - "ImporterRegistry"
Cohesion: 0.08
Nodes (18): As built in step 2: the volume of a bound-only face is one box, As built in part 2d: a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered, A8: what is not evaluated yet besides B-splines, measured on 1,588 public files: hyperbola and parabola edges (36 files, in no plan item), surfaces of revolution (18, P5), faulty shells (66, P6), and nothing else: 1,195 of 1,195 clean files fully certified, The widest certified bound comes from the files' own gaps: one NIST file's fitted edge misses its sphere by 0.0506 mm, and the whole solid then has a bound of 0.101 mm, Criterion 30 passes on both compilers with the same numbers: 100,000 points on 1,000 curves, widest distance interval 1.24e-9 mm; 104,072 certain crossings, 20.45% of planes with a place left unsure, Criterion 32 passes: 20 models at 100,000 points each; the cross hole's bound is 6.16e-5 mm for a measured gap of 1.54e-5 mm, the cut cone's 1.87e-12 mm, Criterion 34 passes: four spoiled files leave two faces bound-only with the reason named; on a flat face a curve without sound numbers leaves the whole solid unanswered, Criterion 35 passes: the digests of five new models written by MSVC are what clang-cl computes (+10 more)

### Community 122 - "Reader::face"
Cohesion: 0.13
Nodes (14): FaceSetSample, closest, face, gradient, has_closest, lower_ok, sign_by, upper_ok (+6 more)

### Community 123 - "Loaded"
Cohesion: 0.12
Nodes (22): Placement, back, g, identity, stretch, to_local, Box3, hi (+14 more)

### Community 124 - "Parser"
Cohesion: 0.11
Nodes (12): Node, args, id, inputs, kind, name, resources, suppressed (+4 more)

### Community 125 - "Checker"
Cohesion: 0.16
Nodes (12): same_cycle(), XCoEdge, edge, reversed, XFace, id, loops, same (+4 more)

### Community 126 - "C1: cusp test and sweep tests"
Cohesion: 0.13
Nodes (15): XPart, angle, curves, edges, faces, length, measured, name (+7 more)

### Community 127 - "FaceCheck"
Cohesion: 0.14
Nodes (12): basis(), Form, degree, knots, name, points, same_sense, t0 (+4 more)

### Community 128 - "XFile"
Cohesion: 0.19
Nodes (5): import(), read_file(), spline_surface(), TEST(), with_spline_surface()

### Community 129 - "PatchId"
Cohesion: 0.23
Nodes (9): html_text(), index_page(), inspect(), run(), view(), A shape file has no edges to draw: the slices then give the size of the view, Largest file (5.83 MB): fg inspect --json takes 129 ms and 24.1 MB of peak memory, What exists after P1: the reader, fg inspect, fg view, the engine facade (+1 more)

### Community 130 - "emit_solid"
Cohesion: 0.26
Nodes (9): name(), number(), probe(), read_points(), side_of(), text_of(), vector(), write_json() (+1 more)

### Community 131 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.15
Nodes (11): KindRule, kind, meaning, needs_source, roles, RoleRule, expect, meaning (+3 more)

### Community 132 - "ApiVersion"
Cohesion: 0.33
Nodes (4): ApiVersion, major, minor, patch

### Community 133 - "Context"
Cohesion: 0.50
Nodes (3): Context, stated, units

### Community 134 - "Box3"
Cohesion: 0.14
Nodes (14): XShell, boundary, closed, e, f, faces, genus, id (+6 more)

### Community 135 - "SceneSolid"
Cohesion: 0.24
Nodes (4): The harness records the compiler and the build type with every run, The bench folder comes before the tests, because the harness has unit tests of its own, Project version 0.0.1, passed to the library as definitions, version_string()

### Community 136 - "string"
Cohesion: 0.15
Nodes (11): Header, author, authorization, description, implementation_level, name, organization, originating_system (+3 more)

### Community 137 - "Box3"
Cohesion: 0.13
Nodes (14): Criterion 29 passes: thirteen SolidCraft parts at 1,000,000 points each, all within four standard errors, the worst 2.47, P2 criterion 29, the outside check: volumes of about a dozen SolidCraft reference parts within four standard errors, SolidCraft is licensed MIT OR Apache-2.0 and is used here under the MIT licence; its name and artwork are not covered, Not taken from SolidCraft: its recipe format, its code and its other data; the shape files are written by fieldgeom from parts built again out of its own primitives, The thirteen reference parts and their expected volumes and boxes come from SolidCraft's tests/oracle at commit 7acdfad (cases 01, 02, 03, 10 to 15, 18, 38, 40 and 43), every one marked analytic there, Where these reference parts come from, Case, hi (+6 more)

### Community 138 - "Named"
Cohesion: 0.23
Nodes (11): by_entity(), expect_geometry(), expect_part(), expect_vec(), is_zero(), scale_of(), within_ulp(), XV3 (+3 more)

### Community 139 - "FaceSet::Data"
Cohesion: 0.15
Nodes (12): XGeo, id, kind, o, params, x, y, z (+4 more)

### Community 140 - "interactives/w11-whole-stack.html"
Cohesion: 0.24
Nodes (9): Benchmark, body, name, is_selected(), peak_memory_bytes(), Registry, benchmarks_, run() (+1 more)

### Community 142 - "Scratch"
Cohesion: 0.17
Nodes (9): Treatment, Deferred, Ignored, Read, Unknown, Unsupported, to_string(), visit() (+1 more)

### Community 143 - "Share"
Cohesion: 0.17
Nodes (12): ValueKind, Binary, Derived, Enum, Integer, List, Omitted, Other (+4 more)

### Community 144 - "FaceSetInfo"
Cohesion: 0.20
Nodes (6): Seen, cancelled, finished, started, TestImporter, seen_

### Community 146 - "Truth"
Cohesion: 0.11
Nodes (10): TEST(), random_frame(), random_part(), random_scene(), random_tree(), SceneOptions, complements, offsets (+2 more)

### Community 147 - "engine.h"
Cohesion: 0.18
Nodes (9): Named, face, feature, info, node, occurrence, owner, part (+1 more)

### Community 148 - "Hooks: what each earlier item must leave in place so that Phase 4 is cheap"
Cohesion: 0.20
Nodes (8): Slices, Slice, at, axis, request, samples, list, note

### Community 149 - "put"
Cohesion: 0.31
Nodes (7): base64(), evaluate_slices(), put(), put_f32_up(), put_f64(), vector(), view_slices_json()

### Community 150 - "TEST"
Cohesion: 0.18
Nodes (11): Options, commit, filter, list, out_path, repetitions, parse_arguments(), ParseOutcome (+3 more)

### Community 151 - "The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn"
Cohesion: 0.20
Nodes (5): digest_of(), points_around(), put(), TEST(), update_wanted()

### Community 152 - "Level"
Cohesion: 0.67
Nodes (3): Level, empty, one_line

### Community 153 - "express_attrs.py"
Cohesion: 0.22
Nodes (9): As built in step 2b: the canonical JSON document is the shape file; diff and the store for imported data are not built yet, Serialization: one canonical JSON document that always produces the same bytes, Part 2b: fields without STEP, the shape file; 321 of 321 tests pass on both compilers, Part 2b, fields without STEP: a shape file that fg probe and fg view accept; it is the graph's own canonical JSON, Part 2b is done: a shape can be written as a file without STEP; fg probe and fg view take a shape file, Shape, features, graph (+1 more)

### Community 156 - "shape_test.cpp"
Cohesion: 0.24
Nodes (3): sample_files(), TEST(), top_folder()

### Community 157 - "CodeCount"
Cohesion: 0.28
Nodes (4): below(), corrupt(), read_file(), TEST()

### Community 161 - "Reader::unit_factor"
Cohesion: 0.22
Nodes (7): Damage, code, data, id, line, name, remain

### Community 162 - "string_view"
Cohesion: 0.29
Nodes (5): A distance is drawn only between four certified samples; a value that is not certified is the engine's guess and is drawn chequered, A slice has four layers: distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown), The read-out under the pointer: point, distance, error bound, status, and the part and face or the graph node that is nearest, Slices: cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them, plan_slices()

### Community 163 - "to_json"
Cohesion: 0.15
Nodes (10): append_key(), append_number(), append_string(), BuildInfo, build_type, compiler, library_version, to_json() (+2 more)

### Community 164 - "XSolid"
Cohesion: 0.25
Nodes (8): Shape, Box, Capsule, Cone, Cylinder, Plane, Sphere, Torus

### Community 165 - "first"
Cohesion: 0.25
Nodes (8): XEdge, curve, id, same, t0, t1, v0, v1

### Community 166 - "Share"
Cohesion: 0.29
Nodes (3): Model, edits, scene

### Community 168 - "Reader::unit_factor"
Cohesion: 0.29
Nodes (5): Reader::follow_item(), lower(), Reader::context_of(), Reader::unit_factor(), si_exponent()

### Community 169 - "ImportJob"
Cohesion: 0.33
Nodes (5): Measured on the 37 public files: 9.2% of the edges are B-splines and 1,478 of 7,987 faces (18.5%) are not exact yet, Faces: 46.8% cylinder, 30.3% plane, 11.6% cone, 4.6% torus, 3.9% sphere, 2.9% B-spline. Edges: 50.9% line, 38.7% circle, 9.2% B-spline, 1,478 faces (18.5%) are not exact yet: on a B-spline surface or bounded by a B-spline edge, The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn, One reader fault was found on the real files and fixed: a saved view was read as an assembly placement

### Community 172 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.29
Nodes (7): XSolid, box_max, box_min, has_box, id, name, shells

### Community 173 - "SignBy"
Cohesion: 0.52
Nodes (6): cstr(), dump_geo(), dump_part(), frame12(), hx(), vec3()

### Community 175 - "Frame3"
Cohesion: 0.53
Nodes (3): edited(), load_model(), text_of()

### Community 176 - "SignBy"
Cohesion: 0.33
Nodes (6): Foot, apex, distance, normal, point, side

### Community 177 - "Hand"
Cohesion: 0.33
Nodes (5): Sample, closest, face, gradient, value

### Community 178 - "XDiag"
Cohesion: 0.33
Nodes (6): Kind, Arc, Ray, Rim, Ruling, Tube

### Community 179 - "JobContext"
Cohesion: 0.10
Nodes (12): JobContext, Share, from_, to_, build_scene(), describe(), occurrence(), path_text() (+4 more)

### Community 180 - "Context"
Cohesion: 0.33
Nodes (5): Hand, k, p, shape, value

### Community 181 - ".range_of"
Cohesion: 0.40
Nodes (4): Answer, Outcome, Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?, Source Nodes

### Community 182 - "Found"
Cohesion: 0.40
Nodes (4): Nearest, distance, point, where

### Community 183 - "Sweep"
Cohesion: 0.40
Nodes (5): Sweep, Full, Half, Major, Minor

### Community 185 - "State"
Cohesion: 0.40
Nodes (5): State, Ignored, Reported, Unseen, Used

### Community 186 - "expected_models.inc"
Cohesion: 0.40
Nodes (5): XDiag, code, id, line, n

### Community 188 - "Parsed"
Cohesion: 0.50
Nodes (4): LeafRange, lower_ok, upper_ok, value

### Community 189 - "Placement"
Cohesion: 0.50
Nodes (4): Placement, Failed, Ok, Unsupported

## Knowledge Gaps
- **1327 isolated node(s):** `first`, `degree`, `rational`, `box`, `xyz` (+1322 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 2034 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **10 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Reader` connect `report_test.cpp` to `Parser`, `Layers and modules (kernel, import, product, client) and their dependency order`, `Exchange-File Records`, `Context`, `specs/P1.md`, `Reference documents and reading rules (brief section 11)`, `Reader::unit_factor`, `ImportJob`, `docs/OPEN_QUESTIONS.md`, `reader_test.cpp`, `Occurrence`, `JobContext`, `TEST`, `FaceSetInfo`, `State`, `Placement`, `Model`?**
  _High betweenness centrality (0.101) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Reader` (e.g. with `R3: a saved view (draughting model) places nothing` and `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields`) actually correct?**
  _`Reader` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `first`, `degree`, `rational` to the rest of the system?**
  _1327 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Reader` be split into smaller, more focused modules?**
  _Cohesion score 0.0903866248693835 - nodes in this community are weakly interconnected._
- **Why does `Vec3` connect `face_set.cpp` to `emit_solid`, `interactives/index.html`, `Reference documents and reading rules (brief section 11)`, `Named`, `Brief, Phases and Plan`, `TEST`, `cstdint`, `put`, `Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties`, `The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn`, `Decisions made by the user (U1 to U17)`, `.lower`, `reader_test.cpp`, `Extent`, `primitive.cpp`, `View Page Builder`, `vector`, `ApiVersion`, `Diagnostics Counts`, `Hand`, `TEST`, `Stretch`, `Context`, `TEST`, `PFace`, `write_parts`, `Diagnostic Severity`, `EvalOptions`, `features.cpp`, `Expected Part Data`, `job.cpp`, `brep/model.h`, `Job`, `ImportResult`, `plain_field`, `Dump`, `Features`, `Vec3`, `One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which`, `bezier_test.cpp`, `harness.cpp`, `check`, `Closest`, `.parse_param`, `Reader::face`, `Loaded`, `FaceCheck`?**
  _High betweenness centrality (0.075) - this node is a cross-community bridge._
- **Are the 9 inferred relationships involving `Graph` (e.g. with `write_json()` and `write_text()`) actually correct?**
  _`Graph` has 9 INFERRED edges - model-reasoned connections that need verification._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.022727272727272728 - nodes in this community are weakly interconnected._
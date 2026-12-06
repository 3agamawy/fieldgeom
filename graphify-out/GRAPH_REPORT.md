# Graph Report - fieldgeom  (2026-12-06)

## Corpus Check
- 219 files · ~336,532 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 61 file(s) not represented in the graph (top: .stp 51, .cmake 5, (none) 4)

## Summary
- 4725 nodes · 11544 edges · 194 communities (179 shown, 15 thin omitted)
- Extraction: 88% EXTRACTED · 12% INFERRED · 0% AMBIGUOUS · INFERRED: 1357 edges (avg confidence: 0.87)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `b1a77644`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Reader
- Parser
- P3: GPU evaluation
- Explainer Pages
- Exchange-File Records
- Obtained: 53 documents, sorted by first author, each title linked to where it can be read
- interactives/index.html
- Reference documents and reading rules (brief section 11)
- report_test.cpp
- JSON Writer
- docs/OPEN_QUESTIONS.md
- Face
- Brief, Phases and Plan
- Interval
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
- Vec3
- Decisions made by the user (U1 to U17)
- PFace
- .lower
- TEST
- Assembly Reader
- reader_test.cpp
- .hi
- Reference documents and reading rules (brief section 11)
- vector
- Extent
- primitive.cpp
- Scene
- Diagnostics Test Helpers
- Geometry Reader
- View Page Builder
- specs/P1.md
- ApiVersion
- Diagnostics Counts
- Inst
- JsonValue
- Schema
- view
- Byte Sources
- Fixture Shell Emission
- Fixture Part Writers
- TEST
- Stretch
- FaceSetInfo
- TEST
- feature/check.cpp
- face_set.cpp
- TEST
- PFace
- TEST
- brep/check.cpp
- write_parts
- Model
- Diagnostic Severity
- P1: STEP reader (own, read-only)
- B-spline Forms
- Hooks: what each earlier item must leave in place so that Phase 4 is cheap
- .operator()
- ByteSource
- features.cpp
- Expected Part Data
- job.cpp
- Expected Shell Data
- Job
- ImportResult
- TEST
- fg/main.cpp
- File Header
- vector
- Dump
- Expected Geometry Data
- TEST
- Box3
- TEST
- oracle_test.cpp
- Job
- Feature
- job.cpp
- Web Stack Licences
- FaceName
- fetch_refs.py
- TEST
- random_part
- reader_test.cpp
- One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which
- Sweep
- Features
- Damage Records
- Vec3
- plain_field
- sqr
- P1: STEP reader (own, read-only)
- JsonValue
- Expected Edge Data
- Real Files Tests
- One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which
- XDiag
- Census State
- harness.cpp
- Status
- bezier.cpp
- Occurrence
- KindRule
- TEST
- part21.cpp
- IAffine
- Loaded
- FaceSet::Data
- ImporterRegistry
- Numerics decisions (N1 to N14)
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
- shim.js
- express_attrs.py
- Box3
- SceneSolid
- string
- Box3
- Named
- FaceSet::Data
- interactives/w11-whole-stack.html
- Treatment
- Scratch
- Share
- FaceSetInfo
- must
- Truth
- Hooks: what each earlier item must leave in place so that Phase 4 is cheap
- put
- TEST
- The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn
- reader_test.cpp
- express_attrs.py
- sha256.cpp
- .ends
- shape_test.cpp
- CodeCount
- JobContext
- XEdge
- Type
- Reader::unit_factor
- string_view
- The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn
- XSolid
- first
- Share
- Kind
- ResourceId
- ImportJob
- XDiag
- NOTICE.md
- Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?
- SignBy
- Nearest
- Frame3
- SignBy
- Hand
- XDiag
- F1: a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5
- Context
- Found
- check_view.sh
- expected_models.inc
- Placement
- Parsed
- compile.cpp
- expected_models.inc
- Range
- Brute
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
- `check()` --implements--> `P1.7: validation and measured tolerance`  [INFERRED]
  src/brep/check.cpp → docs/TASKS.md
- `R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable` --rationale_for--> `Diagnostics`  [INFERRED]
  docs/DECISIONS.md → include/fieldgeom/core/diagnostic.h
- `SolidCheck` --implements--> `N11: the tolerance of a file is measured at import and 2 x tau is part of every error bound`  [INFERRED]
  include/fieldgeom/brep/check.h → docs/DECISIONS.md
- `R4: B-spline curves of edges are read as data, for drawing and measuring only` --rationale_for--> `BSplineCurve`  [INFERRED]
  docs/DECISIONS.md → include/fieldgeom/brep/model.h
- `Unverified: the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves` --references--> `BSplineCurve`  [INFERRED]
  docs/OPEN_QUESTIONS.md → include/fieldgeom/brep/model.h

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

## Communities (194 total, 15 thin omitted)

### Community 0 - "Reader"
Cohesion: 0.19
Nodes (8): from_json(), hex_to(), known_kinds(), looks_like_shape(), Reader, node_lines_, ok_, type_name()

### Community 1 - "Parser"
Cohesion: 0.07
Nodes (23): Layer 1: the exchange file (ISO 10303-21) read into a table of instances, NameHash, Parser, begin_, end_, eof_, error_, error_line_ (+15 more)

### Community 2 - "P3: GPU evaluation"
Cohesion: 0.02
Nodes (88): Attrs, axis, basis_curve, bound, bound_orientation, cfs_faces, circle_radius, closed_shell_element (+80 more)

### Community 3 - "Explainer Pages"
Cohesion: 0.05
Nodes (57): Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins), Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only, Certify::Exact: a failed check escalates to a branch-and-bound closest-point search, Distance classes (section 3.2): EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound, Closest point on an edge curve: line and circle in closed form, ellipse by an interval-isolated quartic, Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status, Distance to one trimmed face: the interior term (foot points) and the boundary term (edges), What a result from a face set promises: certified, with rounding, in-trim and tolerance terms (+49 more)

### Community 4 - "Exchange-File Records"
Cohesion: 0.07
Nodes (32): ExchangeFile, cancelled, complete, data_sections, header, header_records, id_index, instances (+24 more)

### Community 5 - "Obtained: 53 documents, sorted by first author, each title linked to where it can be read"
Cohesion: 0.13
Nodes (19): Resources, Box3, hi, lo, inflate(), grown(), Context, identity (+11 more)

### Community 6 - "interactives/index.html"
Cohesion: 0.06
Nodes (36): Kill criterion after M3: stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, Milestones M0 to M7, Version 1: a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7, Reading list in priority A (read fully) and B (skim), Step-first draft: Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it, Reading split by phase: Phase 1 papers read now, the rest when their phase begins, Plan: Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5), How to build: tools/build.ps1 (default and clang-cl presets, -Bench, -Format, -Clean) (+28 more)

### Community 7 - "Reference documents and reading rules (brief section 11)"
Cohesion: 0.07
Nodes (29): Node kinds: primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep, Each page sits in an iframe whose height follows a message (fgH) posted through shim.js, Part one: B-rep versus field (w01 to w05), Part three: fields through the whole stack (w11), Part two: CPU versus GPU (w06 to w10), Eleven explainer pages, one line each on what it shows, Served by GitHub Pages from docs/ on main (docs/.nojekyll), The pictures in img/ are what the top README shows, taken from the pages in a headless browser (+21 more)

### Community 8 - "report_test.cpp"
Cohesion: 0.05
Nodes (37): Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId, Engine API (section 12): what product-ready from day one means in code, Face table of an imported solid: STEP entity id, name, surface kind and geometric signature, Field graph (section 3): nodes, parameters and ids, Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core, Product readiness (section 14): how each part of the Phase 4 product fits the core without redesign, A project is saved as canonical JSON plus resources named by content hash, Project model (section 12.4): Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later (+29 more)

### Community 9 - "JSON Writer"
Cohesion: 0.05
Nodes (88): Composition rules for distance classes: union, intersection, difference, offset, sweep, Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992, Inverted trajectory: the swept field is the smallest tool distance over the motion, Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle, What the reading changed, and what each source contributed (section 15), Fallback and independent check: ray crossing parity; the generalized winding number is the replacement, Stock = base minus the union of sweeps: exact inside, lower bound outside, Stock update and provenance (Phase 2): first_cut_move is recorded at insertion time (+80 more)

### Community 10 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.09
Nodes (24): arc_between(), Builder, edge_of, edge_why, vertex_bad, Dump, bytes_, edge_numbers_ (+16 more)

### Community 11 - "Face"
Cohesion: 0.05
Nodes (31): Reader, built_as_, built_stamp_, cancelled_, component_group_, component_of_product_, Context, stated (+23 more)

### Community 12 - "Brief, Phases and Plan"
Cohesion: 0.14
Nodes (17): Reader::loose_solids(), Reader::not_a_representation(), Reader::placement_frame(), Reader::remove_cycles(), Reader::scan_items(), Reader::curve(), Reader::direction3(), Reader::frame() (+9 more)

### Community 13 - "Interval"
Cohesion: 0.06
Nodes (34): Attrs::Attrs(), Schema::get(), Ent, None, role, EntityInfo, ancestors, attrs (+26 more)

### Community 14 - "TEST"
Cohesion: 0.06
Nodes (30): on_twin_surface(), Twin, g, root, as_splines(), ask_refused(), at(), Case (+22 more)

### Community 15 - "B-rep Topology Types"
Cohesion: 0.08
Nodes (65): Root, simple, x, abs(), certainly_less(), down(), hull(), Interval (+57 more)

### Community 16 - "TEST"
Cohesion: 0.07
Nodes (27): JsonWriter, after_key_, Level, empty, one_line, levels_, out_, append_string() (+19 more)

### Community 17 - "cstdint"
Cohesion: 0.06
Nodes (35): A6: inside or outside by rays in a file with large gaps: a known limit, not a question for the user, Two defects were found by the check on real files and fixed, each with a test of its own, FaceSet, data_, FaceSetQuery, hierarchy, rays_only, box_distance() (+27 more)

### Community 18 - "between"
Cohesion: 0.11
Nodes (28): Brute, distance, brute_nearest(), t, circle_spline(), curve(), hyperbola_ref(), parabola_ref() (+20 more)

### Community 19 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.05
Nodes (42): Deliberately left open (section 16), Not given yet: a stable face name across re-imports, and names for the pieces of a split face, Question for the user: parametric feature history, API-first, or both?, P4 as drafted: orbit view of GPU meshes, sections, click-to-probe, error-bound heat map, deviation against an uploaded STL, a runbook, Ask the user for three real files: prismatic, with fillets and chamfers, with freeform surfaces, Deferred until the user says go: P4, P5, P6 and the Python bindings, Estimated total of the four steps: 14.5 to 26 hours, about $377 to $676 (estimates, not measurements), fg probe (planned): distance, sign, face and instance id, bound and status at a point (+34 more)

### Community 20 - "Fixture Solid Builders"
Cohesion: 0.12
Nodes (34): clamp(), direction(), IVec3, x, y, z, Params, box_foot() (+26 more)

### Community 21 - "sqr"
Cohesion: 0.15
Nodes (24): add(), box_void_solid(), check_solid(), circle_as_spline(), cross(), curve_param(), curve_point(), curve_tangent() (+16 more)

### Community 22 - "Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties"
Cohesion: 0.11
Nodes (20): Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part, Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model, Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact, Machine models: a chain of axes with solids that are fields; collision is query::clearance, Post-processors: one per target controller behind one interface; the G-code reader is the inverse, Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties, C4: the Mazak machine: control options and sample programs are needed for Q3, Q2.5 Machine models: kinematics, travel limits, collision (+12 more)

### Community 23 - "string"
Cohesion: 0.18
Nodes (24): to_string(), box(), box_text(), closed(), curve_kinds(), edges_by_kind(), faces_by_kind(), kinds() (+16 more)

### Community 24 - "Vec3"
Cohesion: 0.14
Nodes (25): compose(), cross(), dot(), Frame3, origin, x, y, z (+17 more)

### Community 25 - "Decisions made by the user (U1 to U17)"
Cohesion: 0.05
Nodes (41): Assembly, components, roots, Component, children, name, part, source (+33 more)

### Community 26 - "PFace"
Cohesion: 0.06
Nodes (67): Tri, Maybe, No, Yes, sqr_norm(), middle_of(), prepare_torus_rings(), travel() (+59 more)

### Community 27 - ".lower"
Cohesion: 0.07
Nodes (36): CheckOptions, imported_samples, samples, sectors, seed, check(), Checker, leaves_ (+28 more)

### Community 28 - "TEST"
Cohesion: 0.17
Nodes (11): pair_key(), Reader::add_occurrence(), Reader::adopt(), Reader::build_part(), Reader::component_for_group(), Reader::component_for_product(), Reader::placement_from_mapped_item(), Reader::placement_from_relationship() (+3 more)

### Community 29 - "Assembly Reader"
Cohesion: 0.07
Nodes (32): Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box, GPU bricks and local frames (P3): data is re-expressed relative to the brick origin in float64, then rounded to FP32, Mass properties as enclosures computed from ranges, Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell, Ranges (section 6.3): the leaf's own range intersected with the centre value plus or minus the rate bound, Spatial cache (section 7): the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU, STEP, DWG, PDF and STL import were out of scope, Step 4: GPU speed check at equal error bound (+24 more)

### Community 30 - "reader_test.cpp"
Cohesion: 0.10
Nodes (23): CoEdge, edge, reversed, Face, complete, loops, name, same_sense (+15 more)

### Community 31 - ".hi"
Cohesion: 0.09
Nodes (20): Graph, next_node_, next_param_, NodeId, v, compile(), Graph::classify(), Graph::value() (+12 more)

### Community 32 - "Reference documents and reading rules (brief section 11)"
Cohesion: 0.15
Nodes (21): box_solid(), bracket_solid(), cone_apex_solid(), cone_bare_apex_solid(), cross_hole_solid(), slope(), cut_cone_solid(), cut_cylinder_solid() (+13 more)

### Community 33 - "vector"
Cohesion: 0.12
Nodes (9): The executable fg, from main.cpp, linked to the command library, A7: a closed shell that is not the boundary of a solid (faces cross or overlap) is still answered as certified: a known gap, found in three files of the BenchCAD edit set, 10,000 corrupted copies: no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s, Real files (criterion 22): 0 disagreements between the sign and the ray count, P1 criterion 2: damaged input (10,000 randomly corrupted copies, no crash and no hang), P1 criterion 9: fg inspect --json equals the stored report, P2 criterion 22: on real files the normal rule agrees with ray parity, P1 tests by module (+1 more)

### Community 34 - "Extent"
Cohesion: 0.08
Nodes (21): C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH, Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft, TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4), cpp-httplib (MIT, planned for the service in P4), GoogleTest 1.18.0 (BSD-3-Clause, tests only), Mongoose was checked and excluded (GPL version 2 or commercial), nanobind (BSD-3-Clause, planned for the Python bindings in P2), nlohmann/json (MIT, planned for the service and the project file) (+13 more)

### Community 35 - "primitive.cpp"
Cohesion: 0.06
Nodes (28): As built in step 2: an import becomes one field, api::Scene, PatchInfo, face, has_face, known, part, path, root (+20 more)

### Community 36 - "Scene"
Cohesion: 0.07
Nodes (20): to_string(), both(), compare(), load(), only(), Pair, leaf, solid (+12 more)

### Community 37 - "Diagnostics Test Helpers"
Cohesion: 0.06
Nodes (24): at(), ball(), Case, k, shape, size, cases(), Cloud (+16 more)

### Community 38 - "Geometry Reader"
Cohesion: 0.07
Nodes (17): M1 was the closed-form cusp test, 0.6251 um, Hook C1 and C2: a sweep is a leaf with the move index as its instance; cells record the first move that cut them, C1: cusp test and sweep tests, Expected cusp height 0.6251 um for R = 2 mm and s = 100 um, Brute-force reference: surface samples are kept only where the composite field changes sign, What C1 builds: tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark, C1 proposed pass criteria: the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism, Expected cusp height: R - sqrt(R^2 - (s/2)^2) = 0.000625097686779504 mm (+9 more)

### Community 39 - "View Page Builder"
Cohesion: 0.11
Nodes (14): Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult, JobContext, Importer, ImportOptions, max_bytes, ByteSource, Engine::import(), Engine::load() (+6 more)

### Community 40 - "specs/P1.md"
Cohesion: 0.18
Nodes (7): Process decisions (P1 to P9), D1: the text of the ISO STEP standards was not obtained; what could not be verified, Legal and licensing rules (brief section 7), Koch et al. 2019: ABC, a big CAD model dataset, Sources for the format: public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files, Layer 2: what the entities mean, a table of entity types and attribute orders, Not in P1: distance, sign, B-spline evaluation, display, face matching, writing STEP

### Community 41 - "ApiVersion"
Cohesion: 0.11
Nodes (11): P1.10: engine facade, importer registry, import as a job, Engine, config_, EngineConfig, threads, ImporterRegistry, importers_, ImportJob (+3 more)

### Community 43 - "Inst"
Cohesion: 0.13
Nodes (22): Reader::rep_has_item(), Inst, read(), Reader::diag(), Reader::enum_text(), Reader::follow(), Reader::follow_item(), Reader::follow_optional() (+14 more)

### Community 44 - "JsonValue"
Cohesion: 0.10
Nodes (17): JobProgress, fraction, stage, state, JobState, Cancelled, Failed, Queued (+9 more)

### Community 45 - "Schema"
Cohesion: 0.07
Nodes (29): P1.1: core additions, B-rep data model, byte sources, Model, curves, edges, faces, solids, splines, surfaces (+21 more)

### Community 46 - "view"
Cohesion: 0.25
Nodes (9): html_text(), index_page(), inspect(), run(), view(), A shape file has no edges to draw: the slices then give the size of the view, Largest file (5.83 MB): fg inspect --json takes 129 ms and 24.1 MB of peak memory, What exists after P1: the reader, fg inspect, fg view, the engine facade (+1 more)

### Community 47 - "Byte Sources"
Cohesion: 0.13
Nodes (20): check_node(), describe(), error(), Graph::active_inputs(), Graph::add(), Graph::add_face_set(), Graph::add_param(), Graph::find() (+12 more)

### Community 48 - "Fixture Shell Emission"
Cohesion: 0.11
Nodes (26): Detail, closest, distance, field, has_closest, sample, evaluate(), evaluate_with() (+18 more)

### Community 49 - "Fixture Part Writers"
Cohesion: 0.07
Nodes (27): built_, Group, component, part, products, reps, usage_only, Mapped (+19 more)

### Community 50 - "TEST"
Cohesion: 0.07
Nodes (16): BSplineCurve, degree, knots, points, weights, by_definition(), circle(), cubic() (+8 more)

### Community 51 - "Stretch"
Cohesion: 0.04
Nodes (47): Dir2, c, s, Stretch, a, b, d0, d1 (+39 more)

### Community 52 - "FaceSetInfo"
Cohesion: 0.15
Nodes (18): count_of(), expect_key(), face_text(), feature_text(), features(), finding(), joined(), label() (+10 more)

### Community 53 - "TEST"
Cohesion: 0.09
Nodes (18): Compiled, diagnostics, program, FaceSet, InstanceInfo, path, Program, bounds (+10 more)

### Community 54 - "feature/check.cpp"
Cohesion: 0.10
Nodes (25): AddDatum, datum, AddNode, node, DeclareFeature, feature, RemoveDatum, id (+17 more)

### Community 56 - "face_set.cpp"
Cohesion: 0.09
Nodes (18): The page of fg view is embedded in the tool as bytes at build time, The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges, The page writes its counts and status into data attributes of the body for checks from outside, Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind, Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends, A link can open the page on one colouring and one picked edge, Not converted: deferred, unsupported and unknown entity types, each with its count, Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census (+10 more)

### Community 58 - "PFace"
Cohesion: 0.08
Nodes (25): ModelCheck, extent_max, extent_min, has_extent, measured_tolerance, solids, ShellCheck, boundary_edges (+17 more)

### Community 59 - "TEST"
Cohesion: 0.08
Nodes (4): data(), report_of(), some_points(), TEST()

### Community 60 - "brep/check.cpp"
Cohesion: 0.11
Nodes (7): main(), fetch(), main(), read_manifest(), main(), Out, main()

### Community 61 - "write_parts"
Cohesion: 0.14
Nodes (15): encloses(), Exact, err_sign, exact_product(), exact_quotient(), rounded, exact_sqrt(), exact_sum() (+7 more)

### Community 62 - "Model"
Cohesion: 0.07
Nodes (32): Curve, frame, kind, params, source, spline, parameter_of(), point_at() (+24 more)

### Community 63 - "Diagnostic Severity"
Cohesion: 0.10
Nodes (9): Scalar, bits(), block_with_hole(), edited(), one_of_everything(), points(), same_bits(), stored() (+1 more)

### Community 64 - "P1: STEP reader (own, read-only)"
Cohesion: 0.08
Nodes (4): bytes_of(), random_vec(), TEST(), uniform()

### Community 65 - "B-spline Forms"
Cohesion: 0.09
Nodes (22): P1.9: census, accounting, diagnostics, Accounting, ignored, instances, reported, used, CensusEntry, count (+14 more)

### Community 66 - "Hooks: what each earlier item must leave in place so that Phase 4 is cheap"
Cohesion: 0.11
Nodes (18): Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token, Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU, Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash, Controller-neutral toolpath format: moves with the tool axis as a direction; arcs stay arcs, The web application (section 13), Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE, C1: where does the GPU run for customers? Four options: workstation, hosted, on-site server, WebGPU, Hook C3: the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame (+10 more)

### Community 67 - ".operator()"
Cohesion: 0.14
Nodes (10): add_capped(), Builder, part_nodes_, part_used_, placed_, rank_, describe(), occurrence() (+2 more)

### Community 68 - "ByteSource"
Cohesion: 0.11
Nodes (23): DatumKind, Axis, Frame, Plane, Point, Expect, None, Ring (+15 more)

### Community 69 - "features.cpp"
Cohesion: 0.16
Nodes (15): bound_at_best(), DistanceClass, complete, inside, lipschitz, outside, DistanceKind, Exact (+7 more)

### Community 70 - "Expected Part Data"
Cohesion: 0.08
Nodes (5): count(), next_text(), number_at(), TEST(), unbase64()

### Community 71 - "job.cpp"
Cohesion: 0.10
Nodes (19): html_text(), matrix(), Placeholders for the title, the report and the model that fg view fills in, view_model_json(), view_page(), ViewStats, chord_tolerance, edges (+11 more)

### Community 73 - "Expected Shell Data"
Cohesion: 0.09
Nodes (22): Extent, edges_not_measured, faces_beyond_edges, max, min, valid, Reach, Arc (+14 more)

### Community 74 - "Job"
Cohesion: 0.09
Nodes (12): real(), Shape, single(), Units, write_assembly(), write_parts(), extrusion(), rational_curve() (+4 more)

### Community 75 - "ImportResult"
Cohesion: 0.06
Nodes (18): full_tier(), at(), expect_honest(), half_width(), Loaded, box, cloud, diagnostics (+10 more)

### Community 76 - "TEST"
Cohesion: 0.11
Nodes (11): Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document, The harness records the compiler and the build type with every run, The bench folder comes before the tests, because the harness has unit tests of its own, Project version 0.0.1, passed to the library as definitions, M0 pass criteria: a clean build and passing tests on both presets, an empty benchmark document, the format check, Version, major_version, minor_version (+3 more)

### Community 77 - "fg/main.cpp"
Cohesion: 0.09
Nodes (23): Engine::evaluate(), Engine::load_file(), EvalJob::EvalJob(), EvalJob::Impl, options, points, samples, scene (+15 more)

### Community 78 - "File Header"
Cohesion: 0.19
Nodes (6): Diagnostics, max_per_code_, totals_, all_messages(), codes(), first()

### Community 79 - "vector"
Cohesion: 0.12
Nodes (22): chart(), face_cloud(), face_loops(), FaceCloud, cover, points, FacePoint, face (+14 more)

### Community 80 - "Dump"
Cohesion: 0.08
Nodes (23): Instr, a, b, c, op, LeafSample, closest, face (+15 more)

### Community 81 - "Expected Geometry Data"
Cohesion: 0.07
Nodes (20): assembly_points(), box_of(), names(), reference(), RefPart, part, path, program (+12 more)

### Community 82 - "TEST"
Cohesion: 0.05
Nodes (21): Command, History, labels_, revisions_, Apply, apply(), History::apply(), History::History() (+13 more)

### Community 83 - "Box3"
Cohesion: 0.12
Nodes (7): As built in step 2: the facade is interface 0.2.0 and there is no Project yet, EvalJob, Job, core_, LoadJob, EvalJob::samples(), Job::cancel()

### Community 84 - "TEST"
Cohesion: 0.23
Nodes (21): Edge, curve, same_sense, source, t0, t1, v0, v1 (+13 more)

### Community 85 - "oracle_test.cpp"
Cohesion: 0.10
Nodes (21): Feature, faces, id, inputs, kind, makers, name, note (+13 more)

### Community 86 - "Job"
Cohesion: 0.11
Nodes (7): Block, block, g, hole, part, block_with_hole(), TEST()

### Community 87 - "Feature"
Cohesion: 0.12
Nodes (7): box(), codes(), has(), kinds(), sides(), sphere(), TEST()

### Community 88 - "job.cpp"
Cohesion: 0.12
Nodes (18): Face, face, owner, FaceName, number, origin, role, FaceOrigin (+10 more)

### Community 89 - "Web Stack Licences"
Cohesion: 0.10
Nodes (18): Datum, args, id, kind, name, DatumId, v, Features (+10 more)

### Community 90 - "FaceName"
Cohesion: 0.11
Nodes (16): Node, args, id, inputs, kind, name, resources, suppressed (+8 more)

### Community 91 - "fetch_refs.py"
Cohesion: 0.14
Nodes (6): FileSource, file_, MemorySource, bytes_, FileSource::read_at(), MemorySource::read_at()

### Community 92 - "TEST"
Cohesion: 0.14
Nodes (21): changes_sign_near(), collect(), frame_of(), has_kind(), is_primitive(), kernel_sizes(), nearest(), Placed (+13 more)

### Community 93 - "random_part"
Cohesion: 0.21
Nodes (12): random_frame(), random_part(), random_scene(), random_tree(), Scene, graph, root, SceneOptions (+4 more)

### Community 94 - "reader_test.cpp"
Cohesion: 0.19
Nodes (10): is_conic(), check(), check_shell(), distance_to(), number(), planar_area(), ref(), valid() (+2 more)

### Community 95 - "One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which"
Cohesion: 0.17
Nodes (12): FaceCheck, bound_only, checked, covered, expect, name, resolved, samples (+4 more)

### Community 96 - "Sweep"
Cohesion: 0.11
Nodes (17): Coverage, in_features, unrecognised, State, Broken, Changed, Missing, NotChecked (+9 more)

### Community 97 - "Features"
Cohesion: 0.11
Nodes (19): Kind, Box, Capsule, Complement, Cone, Cylinder, Difference, FaceSet (+11 more)

### Community 98 - "Damage Records"
Cohesion: 0.12
Nodes (15): expect_accounting(), expect_assembly(), expect_diagnostics(), expected_files(), file_label(), GeneratedFile, TEST_P(), XFile (+7 more)

### Community 99 - "Vec3"
Cohesion: 0.11
Nodes (20): CurveKind, BSpline, Circle, Ellipse, Hyperbola, Line, Parabola, Unsupported (+12 more)

### Community 100 - "plain_field"
Cohesion: 0.15
Nodes (11): KindRule, kind, meaning, needs_source, roles, RoleRule, expect, meaning (+3 more)

### Community 101 - "sqr"
Cohesion: 0.12
Nodes (16): P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`, Part 2b: fields without STEP, the shape file, Pass criteria, Pass criteria, Real files (criterion 22), Reported without a gate, Reported without a gate, Seeds (+8 more)

### Community 102 - "P1: STEP reader (own, read-only)"
Cohesion: 0.15
Nodes (29): Layers and modules (kernel, import, product, client) and their dependency order, Module api (fg::api): engine facade, job system, importer and exporter registry, Client bindings (Python fieldgeom, P2): nanobind wrappers over the facade, Module brep (fg::brep): neutral B-rep data, topology validation, the face-set kernel, Module cache (fg::cache): spatial index interface and implementations, Client cli (fg executable, P1), Module compile (fg::compile): lowering a graph to a program (tape), Module core (fg): vectors, transforms, Interval, ids, diagnostics, job context (+21 more)

### Community 103 - "JsonValue"
Cohesion: 0.09
Nodes (18): JsonError, column, line, message, JsonLimits, max_bytes, max_depth, JsonValue (+10 more)

### Community 104 - "Expected Edge Data"
Cohesion: 0.24
Nodes (4): below(), corrupt(), read_file(), TEST()

### Community 105 - "Real Files Tests"
Cohesion: 0.18
Nodes (9): Severity, Error, Info, Warning, Diagnostics::add(), Diagnostics::add_once(), Diagnostics::count(), Diagnostics::Diagnostics() (+1 more)

### Community 106 - "One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which"
Cohesion: 0.12
Nodes (15): Totals, closed_solids, edges, edges_by_kind, edges_not_measured, faces, faces_beyond_edges, faces_by_kind (+7 more)

### Community 107 - "XDiag"
Cohesion: 0.14
Nodes (12): basis(), Form, degree, knots, name, points, same_sense, t0 (+4 more)

### Community 108 - "Census State"
Cohesion: 0.13
Nodes (14): Viewed, edges, errors, faces, faces_not_exact, file, not_drawn, note (+6 more)

### Community 109 - "harness.cpp"
Cohesion: 0.05
Nodes (46): Accuracy, bound_mm, error_mm, append_key(), append_number(), append_string(), Benchmark, body (+38 more)

### Community 110 - "Status"
Cohesion: 0.09
Nodes (19): As built in step 2: probe, closest_point, slice_points and slice, all taking the compiled program, Certify, Exact, None, Witness, EvalOptions, certify, exact_budget (+11 more)

### Community 111 - "bezier.cpp"
Cohesion: 0.06
Nodes (53): Crossing, at, certain, Piece, box, degree, first, rational (+45 more)

### Community 112 - "Occurrence"
Cohesion: 0.12
Nodes (17): by_entity(), XCoEdge, edge, reversed, XDiag, code, id, line (+9 more)

### Community 113 - "KindRule"
Cohesion: 0.13
Nodes (15): XPart, angle, curves, edges, faces, length, measured, name (+7 more)

### Community 114 - "TEST"
Cohesion: 0.27
Nodes (9): name(), number(), probe(), read_points(), side_of(), text_of(), vector(), write_json() (+1 more)

### Community 115 - "part21.cpp"
Cohesion: 0.20
Nodes (9): append_utf8(), ExchangeFile::find(), hex_value(), is_digit(), is_ignored(), is_letter(), is_lower(), is_upper() (+1 more)

### Community 116 - "IAffine"
Cohesion: 0.16
Nodes (12): Placement, back, g, identity, stretch, to_local, IAffine, c (+4 more)

### Community 117 - "Loaded"
Cohesion: 0.28
Nodes (6): data(), load(), load_path(), Loaded, engine, scene

### Community 118 - "FaceSet::Data"
Cohesion: 0.07
Nodes (26): FaceSet::Data, boxes, curves, edges, exact, faces, flip, info (+18 more)

### Community 120 - "ImporterRegistry"
Cohesion: 0.14
Nodes (14): XShell, boundary, closed, e, f, faces, genus, id (+6 more)

### Community 121 - "Numerics decisions (N1 to N14)"
Cohesion: 0.19
Nodes (5): import(), read_file(), spline_surface(), TEST(), with_spline_surface()

### Community 122 - "Reader::face"
Cohesion: 0.13
Nodes (6): P1.6: geometry and topology into brep::Model, Reader::bound(), Reader::edge(), Reader::face(), Reader::shell(), Reader::solid()

### Community 123 - "Loaded"
Cohesion: 0.18
Nodes (12): Criterion 24 passes: 9,348 and 7,503 slice samples of the two example shapes equal their probes in every bit, Criterion 25 passes: on the wall at most 2.6e-15 mm before and 5.3e-15 mm after the edit, 17,300 far points with 0 differing in any bit, undo gives the first file back byte for byte, Criterion 26 passes: the 35 mm hole reports changed (open on 24 of 72 sides) with where and remedy; 60 mm reports broken, Criterion 27 passes: waiting, missing and not found as stated; "wall" still resolves after the rebuild as a counterbored hole; 16 references, 0 by a guess, Sign on two public cone-band STEP files (local): 102.881 mm3 against the known 102.625, 1.14 standard errors off, every answer certified, What exists after part 2c: features and datums in the shape file, eleven commands with undo, a state for every feature, coverage, fg features and --set, Part 2c: the feature layer; 335 of 335 tests pass on both compilers at the quick tier, P2 criterion 24: every sampled slice value equals the probe at the same point, bit for bit (+4 more)

### Community 124 - "Parser"
Cohesion: 0.27
Nodes (5): Parser, at_, line_, line_start_, text_

### Community 125 - "Checker"
Cohesion: 0.15
Nodes (11): Header, author, authorization, description, implementation_level, name, organization, originating_system (+3 more)

### Community 126 - "C1: cusp test and sweep tests"
Cohesion: 0.17
Nodes (8): Case, hi, id, lo, volume, file_of(), read_file(), TEST()

### Community 127 - "FaceCheck"
Cohesion: 0.12
Nodes (12): dump(), many_instances(), parse(), Parsed, diags, file, RecordingJob, cancel_after_ (+4 more)

### Community 128 - "XFile"
Cohesion: 0.15
Nodes (12): XGeo, id, kind, o, params, x, y, z (+4 more)

### Community 129 - "PatchId"
Cohesion: 0.11
Nodes (6): model_names(), read_file(), read_model(), TEST(), TEST_P(), update_wanted()

### Community 130 - "emit_solid"
Cohesion: 0.10
Nodes (13): compose(), emit_solid(), lengths(), flag(), reversed_loop(), rotate(), scaled(), shell_stats() (+5 more)

### Community 131 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.26
Nodes (6): Digest, sha256(), Sha256::block(), Sha256::finish(), Sha256::update(), to_hex()

### Community 132 - "shim.js"
Cohesion: 0.17
Nodes (5): Sha256, buffer_, bytes_, filled_, state_

### Community 133 - "express_attrs.py"
Cohesion: 0.24
Nodes (10): P1.0: verify the public format sources and sample terms (entity table: 135 entities, no mismatch), cmd_check(), table_full(), cmd_show(), describe(), Entity, full_order(), main() (+2 more)

### Community 134 - "Box3"
Cohesion: 0.17
Nodes (12): ValueKind, Binary, Derived, Enum, Integer, List, Omitted, Other (+4 more)

### Community 135 - "SceneSolid"
Cohesion: 0.20
Nodes (6): Seen, cancelled, finished, started, TestImporter, seen_

### Community 136 - "string"
Cohesion: 0.20
Nodes (9): fresh_folder(), json_number(), Ran, code, err, out, read_file(), run() (+1 more)

### Community 138 - "Named"
Cohesion: 0.18
Nodes (9): Named, face, feature, info, node, occurrence, owner, part (+1 more)

### Community 139 - "FaceSet::Data"
Cohesion: 0.20
Nodes (8): Slices, Slice, at, axis, request, samples, list, note

### Community 140 - "interactives/w11-whole-stack.html"
Cohesion: 0.31
Nodes (7): base64(), evaluate_slices(), put(), put_f32_up(), put_f64(), vector(), view_slices_json()

### Community 141 - "Treatment"
Cohesion: 0.17
Nodes (9): Treatment, Deferred, Ignored, Read, Unknown, Unsupported, to_string(), visit() (+1 more)

### Community 142 - "Scratch"
Cohesion: 0.18
Nodes (8): Scratch, first_face, forward, parent, touched_edges, touched_vertices, uses, vertex_seen

### Community 143 - "Share"
Cohesion: 0.22
Nodes (9): As built in step 2b: the canonical JSON document is the shape file; diff and the store for imported data are not built yet, Serialization: one canonical JSON document that always produces the same bytes, Part 2b: fields without STEP, the shape file; 321 of 321 tests pass on both compilers, Part 2b, fields without STEP: a shape file that fg probe and fg view accept; it is the graph's own canonical JSON, Part 2b is done: a shape can be written as a file without STEP; fg probe and fg view take a shape file, Shape, features, graph (+1 more)

### Community 144 - "FaceSetInfo"
Cohesion: 0.08
Nodes (25): FaceSetInfo, bound_only, bounds, closed, exact, faces, id, inside_out (+17 more)

### Community 145 - "must"
Cohesion: 0.11
Nodes (19): Leaf, bounds, instance, kind, params, place, resource, source (+11 more)

### Community 146 - "Truth"
Cohesion: 0.18
Nodes (11): Sample, error_bound, gradient, patch, status, value, Status, BoundOnly (+3 more)

### Community 148 - "Hooks: what each earlier item must leave in place so that Phase 4 is cheap"
Cohesion: 0.17
Nodes (8): Later, as their own steps: commands that design features, recognising features on imported parts, fillets, shells, patterns, drafts and threads, Added to step 2 on 2026-12-05: part 2a (slimmed P2 with slices), 2b (fields without STEP), 2c (the feature layer), Declaring, not designing: a feature is declared on nodes or faces that exist; building and recognising features are later steps, Face names are stored as data; a name that cannot be found never falls back to the nearest face, The feature catalogue: holes, pockets, slots, steps, bosses, ribs, chamfers, fillets, patterns, shells, drafts, threads and more, Every feature has a status after every edit: ok, changed, broken, not checked, waiting or missing, Part 2c, the feature layer: records over the graph that say what a piece of geometry is; field-native, no B-rep, Part 2c is done: a shape file says what its geometry is (features, named faces, datums), every feature has a state worked out from the field, edits are commands with undo; criteria 25 to 29 pass

### Community 149 - "put"
Cohesion: 0.20
Nodes (9): Closest, distance, error_bound, found, patch, point, point_error, status (+1 more)

### Community 150 - "TEST"
Cohesion: 0.24
Nodes (3): sample_files(), TEST(), top_folder()

### Community 151 - "The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn"
Cohesion: 0.25
Nodes (7): Measured on the 37 public files: 9.2% of the edges are B-splines and 1,478 of 7,987 faces (18.5%) are not exact yet, P1 pass criteria results: all twelve pass (184 of 184 tests on each compiler), Faces: 46.8% cylinder, 30.3% plane, 11.6% cone, 4.6% torus, 3.9% sphere, 2.9% B-spline. Edges: 50.9% line, 38.7% circle, 9.2% B-spline, 1,478 faces (18.5%) are not exact yet: on a B-spline surface or bounded by a B-spline edge, The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn, One reader fault was found on the real files and fixed: a saved view was read as an assembly placement, Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings

### Community 152 - "reader_test.cpp"
Cohesion: 0.17
Nodes (19): P1 criterion 1: exchange-file parsing, P1 criterion 3: geometry within one unit in the last place, P1 criterion 4: units (the mm, inch and metre models agree), P1 criterion 5: topology checks (closed, oriented, genus; damaged models report their defect), P1 criterion 6: assemblies (tree and transforms, both mechanisms), P1 criterion 8: the measured tolerance equals the constructed displacement, P1 criterion 10: determinism across runs, thread counts and compilers, P1 pass criteria (twelve checks) (+11 more)

### Community 153 - "express_attrs.py"
Cohesion: 0.28
Nodes (6): Criterion 29 passes: thirteen SolidCraft parts at 1,000,000 points each, all within four standard errors, the worst 2.47, P2 criterion 29, the outside check: volumes of about a dozen SolidCraft reference parts within four standard errors, SolidCraft is licensed MIT OR Apache-2.0 and is used here under the MIT licence; its name and artwork are not covered, Not taken from SolidCraft: its recipe format, its code and its other data; the shape files are written by fieldgeom from parts built again out of its own primitives, The thirteen reference parts and their expected volumes and boxes come from SolidCraft's tests/oracle at commit 7acdfad (cases 01, 02, 03, 10 to 15, 18, 38, 40 and 43), every one marked analytic there, Where these reference parts come from

### Community 154 - "sha256.cpp"
Cohesion: 0.33
Nodes (4): P1.5: units and contexts, lower(), Reader::unit_factor(), si_exponent()

### Community 155 - ".ends"
Cohesion: 0.14
Nodes (11): Diagnostic, code, effect, entity_id, entity_type, line, message, severity (+3 more)

### Community 156 - "shape_test.cpp"
Cohesion: 0.33
Nodes (3): Criterion 23 passes: the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused, Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one, P2 criterion 23: a saved shape reads back as the same shape

### Community 157 - "CodeCount"
Cohesion: 0.29
Nodes (5): CodeCount, code, kept, total, Diagnostics::by_code()

### Community 158 - "JobContext"
Cohesion: 0.22
Nodes (7): Damage, code, data, id, line, name, remain

### Community 159 - "XEdge"
Cohesion: 0.29
Nodes (5): A distance is drawn only between four certified samples; a value that is not certified is the engine's guess and is drawn chequered, A slice has four layers: distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown), The read-out under the pointer: point, distance, error bound, status, and the part and face or the graph node that is nearest, Slices: cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them, plan_slices()

### Community 160 - "Type"
Cohesion: 0.29
Nodes (7): Type, Array, Bool, Null, Number, Object, String

### Community 161 - "Reader::unit_factor"
Cohesion: 0.25
Nodes (8): Shape, Box, Capsule, Cone, Cylinder, Plane, Sphere, Torus

### Community 162 - "string_view"
Cohesion: 0.33
Nodes (4): ParseLimits, max_nesting, NameEq, parse_exchange_file()

### Community 163 - "The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn"
Cohesion: 0.25
Nodes (8): XEdge, curve, id, same, t0, t1, v0, v1

### Community 164 - "XSolid"
Cohesion: 0.29
Nodes (3): Model, edits, scene

### Community 165 - "first"
Cohesion: 0.29
Nodes (5): Criterion 28 passes: on eight models every face is in a feature or unrecognised, none in both and none in neither, A narrow break-out can be missed: holes of 30.01 and 30.05 mm in the 30 mm block are called ok, 30.2 mm is reported as changed, The outside check is coarse: a defect that moves a volume by less than 0.1 to 0.5 % could pass, Part 2c, weaker than asked and not built: no recognition in imports, no JSON commands, no branches, datums are fixed numbers, the view page shows no features, the true box was not measured, P2 criterion 28: coverage, every surface leads somewhere

### Community 166 - "Share"
Cohesion: 0.29
Nodes (3): Share, from_, to_

### Community 167 - "Kind"
Cohesion: 0.33
Nodes (6): Kind, Arc, Ray, Rim, Ruling, Tube

### Community 168 - "ResourceId"
Cohesion: 0.40
Nodes (3): ResourceId, hash, hex_of()

### Community 169 - "ImportJob"
Cohesion: 0.29
Nodes (7): XSolid, box_max, box_min, has_box, id, name, shells

### Community 170 - "XDiag"
Cohesion: 0.52
Nodes (6): cstr(), dump_geo(), dump_part(), frame12(), hx(), vec3()

### Community 172 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.53
Nodes (3): edited(), load_model(), text_of()

### Community 173 - "SignBy"
Cohesion: 0.33
Nodes (6): Foot, apex, distance, normal, point, side

### Community 174 - "Nearest"
Cohesion: 0.33
Nodes (4): PatchId, face, instance, node

### Community 175 - "Frame3"
Cohesion: 0.33
Nodes (5): Sample, closest, face, gradient, value

### Community 177 - "Hand"
Cohesion: 0.20
Nodes (5): digest_of(), points_around(), put(), TEST(), update_wanted()

### Community 178 - "XDiag"
Cohesion: 0.33
Nodes (5): Hand, k, p, shape, value

### Community 180 - "Context"
Cohesion: 0.33
Nodes (6): Tally, certified, failures, points, twin_certified, widest

### Community 182 - "Found"
Cohesion: 0.40
Nodes (4): Answer, Outcome, Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?, Source Nodes

### Community 184 - "check_view.sh"
Cohesion: 0.40
Nodes (4): Nearest, distance, point, where

### Community 186 - "expected_models.inc"
Cohesion: 0.22
Nodes (8): Found, ByName, Missing, NotFound, Waiting, Resolved, faces, how

### Community 187 - "Placement"
Cohesion: 0.40
Nodes (5): State, Ignored, Reported, Unseen, Used

### Community 188 - "Parsed"
Cohesion: 0.25
Nodes (6): Transform, Box, max, min, placed, walk()

### Community 190 - "compile.cpp"
Cohesion: 0.14
Nodes (15): LeafRange, lower_ok, upper_ok, value, finish_placement(), is_primitive(), leaf_eval(), leaf_range() (+7 more)

### Community 194 - "Range"
Cohesion: 0.50
Nodes (4): Placement, Failed, Ok, Unsupported

### Community 195 - "Brute"
Cohesion: 0.67
Nodes (3): Range, hi, lo

## Knowledge Gaps
- **1324 isolated node(s):** `first`, `degree`, `rational`, `box`, `xyz` (+1319 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 2026 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **15 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Vec3` to `Obtained: 53 documents, sorted by first author, each title linked to where it can be read`, `docs/OPEN_QUESTIONS.md`, `interactives/w11-whole-stack.html`, `Brief, Phases and Plan`, `TEST`, `B-rep Topology Types`, `FaceSetInfo`, `cstdint`, `Truth`, `between`, `Fixture Solid Builders`, `put`, `string`, `reader_test.cpp`, `PFace`, `.hi`, `Scene`, `Diagnostics Test Helpers`, `Schema`, `Frame3`, `Fixture Shell Emission`, `Hand`, `TEST`, `Stretch`, `XDiag`, `TEST`, `PFace`, `TEST`, `Parsed`, `Model`, `compile.cpp`, `P1: STEP reader (own, read-only)`, `Diagnostic Severity`, `brep/model.h`, `Expected Shell Data`, `ImportResult`, `fg/main.cpp`, `vector`, `Dump`, `Expected Geometry Data`, `TEST`, `TEST`, `reader_test.cpp`, `XDiag`, `Status`, `bezier.cpp`, `TEST`, `IAffine`, `FaceSet::Data`?**
  _High betweenness centrality (0.102) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Reader` (e.g. with `R3: a saved view (draughting model) places nothing` and `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields`) actually correct?**
  _`Reader` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `first`, `degree`, `rational` to the rest of the system?**
  _1324 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.07196969696969698 - nodes in this community are weakly interconnected._
- **Why does `Reader` connect `Face` to `P3: GPU evaluation`, `Explainer Pages`, `Exchange-File Records`, `Brief, Phases and Plan`, `Interval`, `Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties`, `The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn`, `sha256.cpp`, `TEST`, `View Page Builder`, `Diagnostics Counts`, `Inst`, `Schema`, `Fixture Part Writers`, `Placement`, `B-spline Forms`, `Range`, `File Header`, `Reader::face`?**
  _High betweenness centrality (0.100) - this node is a cross-community bridge._
- **Are the 9 inferred relationships involving `Graph` (e.g. with `write_json()` and `write_text()`) actually correct?**
  _`Graph` has 9 INFERRED edges - model-reasoned connections that need verification._
- **Should `P3: GPU evaluation` be split into smaller, more focused modules?**
  _Cohesion score 0.022727272727272728 - nodes in this community are weakly interconnected._
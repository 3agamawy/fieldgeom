# Graph Report - fieldgeom  (2026-12-05)

## Corpus Check
- 145 files · ~214,849 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 48 file(s) not represented in the graph (top: .stp 38, .cmake 5, (none) 4)
- WARNING: 48 of 219 files seen (22%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 3113 nodes · 7466 edges · 137 communities (126 shown, 11 thin omitted)
- Extraction: 88% EXTRACTED · 12% INFERRED · 0% AMBIGUOUS · INFERRED: 883 edges (avg confidence: 0.87)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `2a115310`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Parser
- STEP Attribute Names
- Face-Set Leaf and Numerics
- Explainer Pages
- Exchange-File Records
- Reading List Papers
- Reader Core
- Reference Rules and Papers
- Python Tools and Fixtures
- JSON Writer
- docs/OPEN_QUESTIONS.md
- Benchmark Harness API
- Brief, Phases and Plan
- Reader and CLI Tests
- Product Readiness and Identity
- B-rep Topology Types
- reader.cpp
- Core Headers and Tests
- P1: STEP reader (own, read-only)
- Assembly Data Model
- Fixture Solid Builders
- Fixture Generator Geometry
- Assembly Representation Mapping
- Engine Import Jobs
- Inspect Report Writer
- Parser Tests
- CAM, CMM and Queries
- compile.cpp
- Model Check Results
- Assembly Reader
- SourceRef
- Spline and Edge Tests
- CLI Tests
- GPU Plan and Thesis Check
- Frame3
- primitive.cpp
- Program
- Diagnostics Test Helpers
- Geometry Reader
- View Page Builder
- Importer Interface
- Engine Facade
- Diagnostics Counts
- Format Sources and Process
- Edge Tessellation
- Schema
- Reader Test Helpers
- Byte Sources
- Fixture Shell Emission
- Fixture Part Writers
- Benchmark Build and Tests
- C1: cusp test and sweep tests
- Topology Reader
- Surface and Curve Kinds
- Importer Registry Tests
- TEST
- Fixture STEP Writer
- Library Sources and Version
- Topology Checks
- Core Unit Tests
- scene_support.h
- Reader, report and view decisions as built in P1 (R1 to R9)
- Job Progress
- Diagnostic Severity
- Report Totals
- B-spline Forms
- API Tests
- Step 1 Commands and Report
- View Index Entries
- EXPRESS Attribute Tool
- Expected Part Data
- Graph
- Part Record
- Expected Shell Data
- Interval
- reference.cpp
- Job Context
- Model Extent
- File Header
- Import Job Internals
- Expected Geometry Checks
- Expected Geometry Data
- Expected Face Loops
- Build Script and M0
- Parameter Value Kinds
- Model Dump Functions
- Topology Scratch State
- TEST
- Inspect Report Contract
- Web Stack Licences
- Units Reader
- fetch_refs.py
- TEST
- DistanceClass
- Tooling decisions (T1 to T12)
- IVec3
- Diagnostic Record
- Fuzz Test
- Damage Records
- Vec3
- Leaf
- graph.cpp
- surface_cloud
- part21.cpp
- Expected Edge Data
- Real Files Tests
- Expected Solid Data
- XFile
- Census State
- Units Context
- Placement Result
- NodeId
- View Check Script
- TEST
- Kind
- TEST
- Detail
- TEST
- engine.cpp
- Q1: CAD application
- LeafSample
- FileInfo
- Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU
- Shape
- CodeCount
- string_view
- ApiVersion
- Sample
- Hand
- Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?
- LeafRange
- ResourceId
- Level
- ExchangeFile::find

## God Nodes (most connected - your core abstractions)
1. `Reader` - 168 edges
2. `Attrs` - 83 edges
3. `Parser` - 74 edges
4. `Vec3` - 73 edges
5. `Graph` - 55 edges
6. `JsonWriter` - 54 edges
7. `Obtained: 53 documents, sorted by first author, each title linked to where it can be read` - 54 edges
8. `Inst` - 51 edges
9. `Interval` - 49 edges
10. `Diagnostics` - 46 edges

## Surprising Connections (you probably didn't know these)
- `R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable` --rationale_for--> `Diagnostics`  [INFERRED]
  docs/DECISIONS.md → include/fieldgeom/core/diagnostic.h
- `check()` --implements--> `P1.7: validation and measured tolerance`  [INFERRED]
  src/brep/check.cpp → docs/TASKS.md
- `Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings` --semantically_similar_to--> `The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn`  [INFERRED] [semantically similar]
  README.md → docs/reports/P1.md
- `R3: a saved view (draughting model) places nothing` --rationale_for--> `Reader`  [INFERRED]
  docs/DECISIONS.md → src/step/reader_impl.h
- `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields` --rationale_for--> `Reader`  [INFERRED]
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

## Communities (137 total, 11 thin omitted)

### Community 0 - "Parser"
Cohesion: 0.07
Nodes (24): Layer 1: the exchange file (ISO 10303-21) read into a table of instances, NameHash, Parser, begin_, end_, eof_, error_, error_line_ (+16 more)

### Community 1 - "STEP Attribute Names"
Cohesion: 0.02
Nodes (81): Attrs, axis, basis_curve, bound, bound_orientation, cfs_faces, circle_radius, closed_shell_element (+73 more)

### Community 2 - "Face-Set Leaf and Numerics"
Cohesion: 0.06
Nodes (43): Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins), Certify::Exact: a failed check escalates to a branch-and-bound closest-point search, Distance classes (section 3.2): EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound, Closest point on an edge curve: line and circle in closed form, ellipse by an interval-isolated quartic, Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status, Distance to one trimmed face: the interior term (foot points) and the boundary term (edges), Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box, What a result from a face set promises: certified, with rounding, in-trim and tolerance terms (+35 more)

### Community 3 - "Explainer Pages"
Cohesion: 0.07
Nodes (30): Node kinds: primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep, Each page sits in an iframe whose height follows a message (fgH) posted through shim.js, Part one: B-rep versus field (w01 to w05), Part three: fields through the whole stack (w11), Part two: CPU versus GPU (w06 to w10), Eleven explainer pages, one line each on what it shows, Served by GitHub Pages from docs/ on main (docs/.nojekyll), The pictures in img/ are what the top README shows, taken from the pages in a headless browser (+22 more)

### Community 4 - "Exchange-File Records"
Cohesion: 0.07
Nodes (33): ExchangeFile, cancelled, complete, data_sections, header, header_records, id_index, instances (+25 more)

### Community 5 - "Reading List Papers"
Cohesion: 0.09
Nodes (61): Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992, Inverted trajectory: the swept field is the smallest tool distance over the motion, What the reading changed, and what each source contributed (section 15), Fallback and independent check: ray crossing parity; the generalized winding number is the replacement, Stock update and provenance (Phase 2): first_cut_move is recorded at insertion time, Subdivision: a cell is split when its pruned program has too many leaves; the hierarchy is wide and shallow, Sweep methods: LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4, Sweeps (section 8, Phase 2): ToolProfile, Motion and SweepMethod behind an interface (+53 more)

### Community 6 - "Reader Core"
Cohesion: 0.05
Nodes (28): Reader, built_as_, built_stamp_, cancelled_, component_group_, component_of_product_, contexts_, ctx_ (+20 more)

### Community 7 - "Reference Rules and Papers"
Cohesion: 0.09
Nodes (31): Composition rules for distance classes: union, intersection, difference, offset, sweep, Mass properties as enclosures computed from ranges, Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle, Not given yet: a stable face name across re-imports, and names for the pieces of a split face, Stock = base minus the union of sweeps: exact inside, lower bound outside, D2: four reference papers are still missing; none blocks a decision in Phase 1 or 2, D3: the review of libfive and nTop is still owed before M7, M7: CAD modeling layer (+23 more)

### Community 8 - "Python Tools and Fixtures"
Cohesion: 0.08
Nodes (11): Box, max, min, placed, model_names(), read_file(), read_model(), TEST() (+3 more)

### Community 9 - "JSON Writer"
Cohesion: 0.08
Nodes (23): JsonWriter, after_key_, levels_, out_, append_string(), json_string(), JsonWriter::before_value(), JsonWriter::begin_array() (+15 more)

### Community 10 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.08
Nodes (28): Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only, Transforms are folded into leaves, so evaluation never walks a transform stack, Deliberately left open (section 16), MinRange and MaxRange take a contiguous run of leaves (assembly occurrences, stock moves), From graph to program (section 5): compile gives an immutable program of leaves and a tape, Estimated total of the four steps: 14.5 to 26 hours, about $377 to $676 (estimates, not measurements), fg probe (planned): distance, sign, face and instance id, bound and status at a point, GATE S1 (hard): step 2 starts only when the user explicitly says so (+20 more)

### Community 11 - "Benchmark Harness API"
Cohesion: 0.05
Nodes (44): Accuracy, bound_mm, error_mm, append_key(), append_number(), append_string(), Benchmark, body (+36 more)

### Community 12 - "Brief, Phases and Plan"
Cohesion: 0.10
Nodes (22): Kill criterion after M3: stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, Version 1: a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7, Reading list in priority A (read fully) and B (skim), STEP, DWG, PDF and STL import were out of scope, Step-first draft: Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it, Reading split by phase: Phase 1 papers read now, the rest when their phase begins, Plan: Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5), Ask the user for three real files: prismatic, with fillets and chamfers, with freeform surfaces (+14 more)

### Community 13 - "Reader and CLI Tests"
Cohesion: 0.17
Nodes (11): P1 criterion 1: exchange-file parsing, P1 criterion 3: geometry within one unit in the last place, P1 criterion 4: units (the mm, inch and metre models agree), P1 criterion 5: topology checks (closed, oriented, genus; damaged models report their defect), P1 criterion 6: assemblies (tree and transforms, both mechanisms), P1 criterion 8: the measured tolerance equals the constructed displacement, P1 criterion 9: fg inspect --json equals the stored report, P1 criterion 10: determinism across runs, thread counts and compilers (+3 more)

### Community 14 - "Product Readiness and Identity"
Cohesion: 0.07
Nodes (36): Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId, Engine API (section 12): what product-ready from day one means in code, Face table of an imported solid: STEP entity id, name, surface kind and geometric signature, Field graph (section 3): nodes, parameters and ids, Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult, Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core, Product readiness (section 14): how each part of the Phase 4 product fits the core without redesign, A project is saved as canonical JSON plus resources named by content hash (+28 more)

### Community 15 - "B-rep Topology Types"
Cohesion: 0.09
Nodes (24): CoEdge, edge, reversed, Face, complete, loops, name, same_sense (+16 more)

### Community 16 - "reader.cpp"
Cohesion: 0.11
Nodes (16): read(), Reader::diag(), Reader::enum_text(), Reader::is_view(), Reader::label(), Reader::role(), Reader::src(), Reader::target() (+8 more)

### Community 18 - "P1: STEP reader (own, read-only)"
Cohesion: 0.05
Nodes (53): Not converted: deferred, unsupported and unknown entity types, each with its count, Layers and modules (kernel, import, product, client) and their dependency order, Module api (fg::api): engine facade, job system, importer and exporter registry, Client bindings (Python fieldgeom, P2): nanobind wrappers over the facade, Module brep (fg::brep): neutral B-rep data, topology validation, the face-set kernel, Module cache (fg::cache): spatial index interface and implementations, Client cli (fg executable, P1), Module compile (fg::compile): lowering a graph to a program (tape) (+45 more)

### Community 19 - "Assembly Data Model"
Cohesion: 0.10
Nodes (21): Assembly, components, roots, Component, children, name, part, source (+13 more)

### Community 20 - "Fixture Solid Builders"
Cohesion: 0.22
Nodes (12): box_solid(), bracket_solid(), cone_apex_solid(), cut_cylinder_solid(), cylinder_solid(), frustum_solid(), Geo, neg() (+4 more)

### Community 21 - "Fixture Generator Geometry"
Cohesion: 0.20
Nodes (20): add(), box_void_solid(), check_solid(), cross(), curve_param(), curve_point(), curve_tangent(), div() (+12 more)

### Community 22 - "Assembly Representation Mapping"
Cohesion: 0.07
Nodes (27): built_, Group, component, part, products, reps, usage_only, Mapped (+19 more)

### Community 23 - "Engine Import Jobs"
Cohesion: 0.12
Nodes (7): ImportJob, impl_, ImportJob::cancel(), ImportJob::failure(), cancel, ImportJob::ImportJob(), ImportJob::result()

### Community 24 - "Inspect Report Writer"
Cohesion: 0.14
Nodes (29): ImportResult, accounting, assembly, cancelled, census, diagnostics, file, parts (+21 more)

### Community 26 - "CAM, CMM and Queries"
Cohesion: 0.09
Nodes (32): Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact, Machine models: a chain of axes with solids that are fields; collision is query::clearance, Post-processors: one per target controller behind one interface; the G-code reader is the inverse, Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties, Controller-neutral toolpath format: moves with the tool axis as a direction; arcs stay arcs, C4: the Mazak machine: control options and sample programs are needed for Q3, Hook C3: the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame, Hook C4: a strategy is a function registered by name that returns a toolpath (+24 more)

### Community 27 - "compile.cpp"
Cohesion: 0.09
Nodes (26): Resources, Box3, hi, lo, Context, identity, path, scale (+18 more)

### Community 28 - "Model Check Results"
Cohesion: 0.08
Nodes (25): ModelCheck, extent_max, extent_min, has_extent, measured_tolerance, solids, ShellCheck, boundary_edges (+17 more)

### Community 29 - "Assembly Reader"
Cohesion: 0.14
Nodes (13): inverse(), Transform, pair_key(), Reader::add_occurrence(), Reader::adopt(), Reader::build_part(), Reader::component_for_group(), Reader::component_for_product() (+5 more)

### Community 30 - "SourceRef"
Cohesion: 0.06
Nodes (31): Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model, P1 goal: read a STEP file into neutral B-rep data, check it, and say exactly what is in it, Curve, frame, kind, params, source, spline (+23 more)

### Community 31 - "Spline and Edge Tests"
Cohesion: 0.08
Nodes (6): by_definition(), high(), low(), one_edge(), one_spline_edge(), TEST()

### Community 32 - "CLI Tests"
Cohesion: 0.09
Nodes (10): count(), data(), fresh_folder(), Ran, code, err, out, read_file() (+2 more)

### Community 33 - "GPU Plan and Thesis Check"
Cohesion: 0.08
Nodes (24): GPU bricks and local frames (P3): data is re-expressed relative to the brick origin in float64, then rounded to FP32, Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell, Ranges (section 6.3): the leaf's own range intersected with the centre value plus or minus the rate bound, Spatial cache (section 7): the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU, Question for the user: parametric feature history, API-first, or both?, Step 4: GPU speed check at equal error bound, Decisions made by the user (U1 to U17), OpenVDB with NanoVDB (Apache-2.0, a candidate compared with a hash grid at gate G1) (+16 more)

### Community 34 - "Frame3"
Cohesion: 0.08
Nodes (30): Extent, edges_not_measured, faces_beyond_edges, max, min, valid, Reach, Arc (+22 more)

### Community 35 - "primitive.cpp"
Cohesion: 0.13
Nodes (31): clamp(), direction(), Params, bounds(), box_foot(), capsule_foot(), check(), cone_foot() (+23 more)

### Community 36 - "Program"
Cohesion: 0.06
Nodes (28): Compiled, diagnostics, program, FaceSet, InstanceInfo, path, Op, Leaf (+20 more)

### Community 37 - "Diagnostics Test Helpers"
Cohesion: 0.11
Nodes (14): codes(), dump(), first(), many_instances(), parse(), Parsed, diags, file (+6 more)

### Community 38 - "Geometry Reader"
Cohesion: 0.18
Nodes (21): Reader::not_a_representation(), Reader::placement_frame(), Reader::remove_cycles(), Reader::rep_has_item(), Reader::resolve_usage(), Reader::scan_items(), Reader::curve(), Reader::direction3() (+13 more)

### Community 39 - "View Page Builder"
Cohesion: 0.10
Nodes (19): The page of fg view is embedded in the tool as bytes at build time, The executable fg, from main.cpp, linked to the command library, html_text(), matrix(), The page writes its counts and status into data attributes of the body for checks from outside, Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind, A link can open the page on one colouring and one picked edge, Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part (+11 more)

### Community 40 - "Importer Interface"
Cohesion: 0.18
Nodes (6): Importer, ByteSource, ImporterRegistry::find(), read_all(), make_importer(), StepImporter

### Community 41 - "Engine Facade"
Cohesion: 0.10
Nodes (14): Hook P1 and P2: engine facade, job context and command log exist from the first import; the project file has a schema version, P1.10: engine facade, importer registry, import as a job, Engine, EngineConfig, ImporterRegistry, importers_, ImportOptions, max_bytes (+6 more)

### Community 42 - "Diagnostics Counts"
Cohesion: 0.14
Nodes (8): Diagnostics, Counts, kept, total, max_per_code_, totals_, all_messages(), expect_diagnostics()

### Community 43 - "Format Sources and Process"
Cohesion: 0.12
Nodes (11): Process decisions (P1 to P9), D1: the text of the ISO STEP standards was not obtained; what could not be verified, Measured on the 37 public files: 9.2% of the edges are B-splines and 1,478 of 7,987 faces (18.5%) are not exact yet, Legal and licensing rules (brief section 7), Faces: 46.8% cylinder, 30.3% plane, 11.6% cone, 4.6% torus, 3.9% sphere, 2.9% B-spline. Edges: 50.9% line, 38.7% circle, 9.2% B-spline, 1,478 faces (18.5%) are not exact yet: on a B-spline surface or bounded by a B-spline edge, The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn, Sources for the format: public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files (+3 more)

### Community 44 - "Edge Tessellation"
Cohesion: 0.28
Nodes (18): BSplineCurve, degree, knots, points, weights, cut(), edge_polyline(), high() (+10 more)

### Community 45 - "Schema"
Cohesion: 0.06
Nodes (35): Attrs::Attrs(), Reader::follow(), Reader::get(), Reader::is(), Reader::Reader(), Attr, index, owner (+27 more)

### Community 46 - "Reader Test Helpers"
Cohesion: 0.09
Nodes (22): all_diagnostics(), Box, a, b, curve, text, circle(), count_at() (+14 more)

### Community 47 - "Byte Sources"
Cohesion: 0.14
Nodes (6): FileSource, file_, MemorySource, bytes_, FileSource::read_at(), MemorySource::read_at()

### Community 48 - "Fixture Shell Emission"
Cohesion: 0.11
Nodes (13): compose(), emit_solid(), frame_of(), lengths(), flag(), reversed_loop(), rotate(), scaled() (+5 more)

### Community 49 - "Fixture Part Writers"
Cohesion: 0.14
Nodes (8): Shape, single(), Units, write_assembly(), write_parts(), single_unbalanced(), unbalance(), unbalanced_diags()

### Community 50 - "Benchmark Build and Tests"
Cohesion: 0.14
Nodes (4): Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document, The harness records the compiler and the build type with every run, M0 pass criteria: a clean build and passing tests on both presets, an empty benchmark document, the format check, TEST()

### Community 51 - "C1: cusp test and sweep tests"
Cohesion: 0.08
Nodes (18): M1 was the closed-form cusp test, 0.6251 um, Hook C1 and C2: a sweep is a leaf with the move index as its instance; cells record the first move that cut them, C1: cusp test and sweep tests, Expected cusp height 0.6251 um for R = 2 mm and s = 100 um, Brute-force reference: surface samples are kept only where the composite field changes sign, What C1 builds: tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark, C1 proposed pass criteria: the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism, The cusp test: a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart (+10 more)

### Community 52 - "Topology Reader"
Cohesion: 0.14
Nodes (6): P1.6: geometry and topology into brep::Model, Reader::bound(), Reader::edge(), Reader::face(), Reader::shell(), Reader::solid()

### Community 53 - "Surface and Curve Kinds"
Cohesion: 0.11
Nodes (18): CurveKind, BSpline, Circle, Ellipse, Line, Unsupported, is_exact(), SurfaceKind (+10 more)

### Community 54 - "Importer Registry Tests"
Cohesion: 0.20
Nodes (6): Seen, cancelled, finished, started, TestImporter, seen_

### Community 55 - "TEST"
Cohesion: 0.15
Nodes (9): expect_accounting(), expect_assembly(), expected_files(), file_label(), GeneratedFile, import(), read_file(), TEST() (+1 more)

### Community 56 - "Fixture STEP Writer"
Cohesion: 0.20
Nodes (4): real(), extrusion(), rational_curve(), Writer

### Community 57 - "Library Sources and Version"
Cohesion: 0.17
Nodes (7): Project version 0.0.1, passed to the library as definitions, Version, major_version, minor_version, patch_version, version_string(), TEST()

### Community 58 - "Topology Checks"
Cohesion: 0.18
Nodes (17): P1.1: core additions, B-rep data model, byte sources, Model, curves, edges, faces, solids, splines, surfaces (+9 more)

### Community 60 - "scene_support.h"
Cohesion: 0.20
Nodes (4): FileSource::FileSource(), MemorySource::MemorySource(), random_vec(), uniform()

### Community 61 - "Reader, report and view decisions as built in P1 (R1 to R9)"
Cohesion: 0.17
Nodes (6): The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges, Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends, Reader, report and view decisions as built in P1 (R1 to R9), Unverified: the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves, Not verified, and known limits: no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only, One reader fault was found on the real files and fixed: a saved view was read as an assembly placement

### Community 62 - "Job Progress"
Cohesion: 0.13
Nodes (14): JobProgress, fraction, stage, state, JobState, Cancelled, Failed, Queued (+6 more)

### Community 63 - "Diagnostic Severity"
Cohesion: 0.18
Nodes (9): Severity, Error, Info, Warning, Diagnostics::add(), Diagnostics::add_once(), Diagnostics::count(), Diagnostics::Diagnostics() (+1 more)

### Community 64 - "Report Totals"
Cohesion: 0.12
Nodes (15): Totals, closed_solids, edges, edges_by_kind, edges_not_measured, faces, faces_beyond_edges, faces_by_kind (+7 more)

### Community 65 - "B-spline Forms"
Cohesion: 0.15
Nodes (11): basis(), Form, degree, knots, name, points, same_sense, t0 (+3 more)

### Community 66 - "API Tests"
Cohesion: 0.14
Nodes (3): data(), report_of(), TEST()

### Community 67 - "Step 1 Commands and Report"
Cohesion: 0.15
Nodes (17): html_text(), index_page(), inspect(), run(), view(), Step 1: finish P1, with the edge view (fg inspect and fg view), Step 3: finish the view, The view (fg view): one self-contained offline HTML page per model under out/view (+9 more)

### Community 68 - "View Index Entries"
Cohesion: 0.13
Nodes (14): Viewed, edges, errors, faces, faces_not_exact, file, not_drawn, note (+6 more)

### Community 69 - "EXPRESS Attribute Tool"
Cohesion: 0.24
Nodes (10): P1.0: verify the public format sources and sample terms (entity table: 135 entities, no mismatch), cmd_check(), table_full(), cmd_show(), describe(), Entity, full_order(), main() (+2 more)

### Community 70 - "Expected Part Data"
Cohesion: 0.13
Nodes (15): XPart, angle, curves, edges, faces, length, measured, name (+7 more)

### Community 71 - "Graph"
Cohesion: 0.07
Nodes (22): Graph, next_node_, next_param_, Node, args, id, inputs, kind (+14 more)

### Community 72 - "Part Record"
Cohesion: 0.12
Nodes (16): Part, check, model, name, source, stated_tolerance, units, Probe (+8 more)

### Community 73 - "Expected Shell Data"
Cohesion: 0.14
Nodes (14): XShell, boundary, closed, e, f, faces, genus, id (+6 more)

### Community 74 - "Interval"
Cohesion: 0.15
Nodes (27): abs(), certainly_less(), down(), hull(), Interval, is(), max(), min() (+19 more)

### Community 75 - "reference.cpp"
Cohesion: 0.09
Nodes (29): Certify, Exact, None, Witness, EvalOptions, certify, exact_budget, exact_tolerance_mm (+21 more)

### Community 76 - "Job Context"
Cohesion: 0.24
Nodes (3): JobContext, null_job_context(), NullJobContext

### Community 77 - "Model Extent"
Cohesion: 0.14
Nodes (9): ModelExtent, chord_tolerance, complete, placed_parts, solids, tight, total, visit() (+1 more)

### Community 78 - "File Header"
Cohesion: 0.15
Nodes (11): Header, author, authorization, description, implementation_level, name, organization, originating_system (+3 more)

### Community 79 - "Import Job Internals"
Cohesion: 0.18
Nodes (5): ImportJob::Impl, failure, mutex, result, source

### Community 80 - "Expected Geometry Checks"
Cohesion: 0.23
Nodes (11): by_entity(), expect_geometry(), expect_part(), expect_vec(), is_zero(), scale_of(), within_ulp(), XV3 (+3 more)

### Community 81 - "Expected Geometry Data"
Cohesion: 0.15
Nodes (12): XGeo, id, kind, o, params, x, y, z (+4 more)

### Community 82 - "Expected Face Loops"
Cohesion: 0.19
Nodes (11): XCoEdge, edge, reversed, XFace, id, loops, same, surface (+3 more)

### Community 83 - "Build Script and M0"
Cohesion: 0.20
Nodes (6): How to build: tools/build.ps1 (default and clang-cl presets, -Bench, -Format, -Clean), P1 criterion 11: a clean build on MSVC and clang-cl, Building on Windows with tools/build.ps1, Status: early development; P1 and fg are done; the engine does not produce a field yet, Trying it: fg inspect and fg view on a generated test model; exit codes 0, 2 and 1, fieldgeom: a GPU-native, field-based geometry engine, and in the long run a CAD/CAM product

### Community 84 - "Parameter Value Kinds"
Cohesion: 0.17
Nodes (12): ValueKind, Binary, Derived, Enum, Integer, List, Omitted, Other (+4 more)

### Community 85 - "Model Dump Functions"
Cohesion: 0.52
Nodes (6): cstr(), dump_geo(), dump_part(), frame12(), hx(), vec3()

### Community 86 - "Topology Scratch State"
Cohesion: 0.20
Nodes (8): Scratch, first_face, forward, parent, touched_edges, touched_vertices, uses, vertex_seen

### Community 87 - "TEST"
Cohesion: 0.10
Nodes (17): TEST(), between(), query_points(), random_point(), unit(), random_frame(), random_part(), random_scene() (+9 more)

### Community 88 - "Inspect Report Contract"
Cohesion: 0.38
Nodes (5): Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census, The inspection tool: fg inspect <file> [--json], P1.11: fg inspect and its stored reports, with bounding boxes in mm, fg inspect run as a user starts it on four test models: the output equals the stored report byte for byte and the exit code says whether there are errors, StoredReport

### Community 89 - "Web Stack Licences"
Cohesion: 0.19
Nodes (11): Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft, TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4), cpp-httplib (MIT, planned for the service in P4), Mongoose was checked and excluded (GPL version 2 or commercial), nanobind (BSD-3-Clause, planned for the Python bindings in P2), nlohmann/json (MIT, planned for the service and the project file), pypdf 7.2.0 (BSD-3-Clause, for reading the reference PDFs), Third-party components in use and planned, with their licences (+3 more)

### Community 90 - "Units Reader"
Cohesion: 0.48
Nodes (3): lower(), Reader::unit_factor(), si_exponent()

### Community 91 - "fetch_refs.py"
Cohesion: 0.11
Nodes (7): main(), fetch(), main(), read_manifest(), main(), Out, main()

### Community 92 - "TEST"
Cohesion: 0.14
Nodes (15): encloses(), Exact, err_sign, exact_product(), exact_quotient(), rounded, exact_sqrt(), exact_sum() (+7 more)

### Community 93 - "DistanceClass"
Cohesion: 0.14
Nodes (16): bound_at_best(), DistanceClass, complete, inside, lipschitz, outside, DistanceKind, Exact (+8 more)

### Community 94 - "Tooling decisions (T1 to T12)"
Cohesion: 0.12
Nodes (12): The bench folder comes before the tests, because the harness has unit tests of its own, C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH, Milestones M0 to M7, GoogleTest 1.18.0 (BSD-3-Clause, tests only), Tooling decisions (T1 to T12), Toolchain from VS Build Tools 2022: MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH, P0: repo, build, test runner, benchmark harness (was M0), Compiler settings: C++20, warnings as errors (/W4 /WX /permissive-), /fp:precise, no fast-math (+4 more)

### Community 95 - "IVec3"
Cohesion: 0.14
Nodes (18): dot(), hull(), IAffine, c, m, inflate(), IVec3, x (+10 more)

### Community 96 - "Diagnostic Record"
Cohesion: 0.22
Nodes (8): Diagnostic, code, effect, entity_id, entity_type, line, message, severity

### Community 97 - "Fuzz Test"
Cohesion: 0.23
Nodes (6): 10,000 corrupted copies: no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s, P1 criterion 2: damaged input (10,000 randomly corrupted copies, no crash and no hang), below(), corrupt(), read_file(), TEST()

### Community 98 - "Damage Records"
Cohesion: 0.22
Nodes (7): Damage, code, data, id, line, name, remain

### Community 99 - "Vec3"
Cohesion: 0.14
Nodes (24): cross(), dot(), is_finite(), norm(), operator+(), to_local(), Vec3, x (+16 more)

### Community 100 - "Leaf"
Cohesion: 0.08
Nodes (25): Leaf, bounds, instance, kind, params, place, resource, source (+17 more)

### Community 101 - "graph.cpp"
Cohesion: 0.15
Nodes (17): check_node(), describe(), error(), Graph::active_inputs(), Graph::add(), Graph::add_face_set(), Graph::add_param(), Graph::validate() (+9 more)

### Community 102 - "surface_cloud"
Cohesion: 0.11
Nodes (21): at(), ball(), Case, k, shape, size, cases(), Cloud (+13 more)

### Community 103 - "part21.cpp"
Cohesion: 0.27
Nodes (7): hex_value(), is_digit(), is_ignored(), is_letter(), is_lower(), is_upper(), to_upper()

### Community 104 - "Expected Edge Data"
Cohesion: 0.25
Nodes (8): XEdge, curve, id, same, t0, t1, v0, v1

### Community 106 - "Expected Solid Data"
Cohesion: 0.29
Nodes (7): XSolid, box_max, box_min, has_box, id, name, shells

### Community 107 - "XFile"
Cohesion: 0.15
Nodes (13): XDiag, code, id, line, n, XFile, diags, exact_codes (+5 more)

### Community 108 - "Census State"
Cohesion: 0.40
Nodes (5): State, Ignored, Reported, Unseen, Used

### Community 109 - "Units Context"
Cohesion: 0.50
Nodes (3): Context, stated, units

### Community 110 - "Placement Result"
Cohesion: 0.50
Nodes (4): Placement, Failed, Ok, Unsupported

### Community 111 - "NodeId"
Cohesion: 0.13
Nodes (19): NodeId, v, compile(), Graph::find(), build(), changes_sign_near(), collect(), has_kind() (+11 more)

### Community 114 - "TEST"
Cohesion: 0.12
Nodes (7): box(), codes(), has(), kinds(), sides(), sphere(), TEST()

### Community 116 - "Kind"
Cohesion: 0.11
Nodes (19): Kind, Box, Capsule, Complement, Cone, Cylinder, Difference, FaceSet (+11 more)

### Community 117 - "TEST"
Cohesion: 0.11
Nodes (7): Block, block, g, hole, part, block_with_hole(), TEST()

### Community 118 - "Detail"
Cohesion: 0.11
Nodes (16): Detail, closest, distance, field, has_closest, sample, PatchId, face (+8 more)

### Community 120 - "engine.cpp"
Cohesion: 0.14
Nodes (5): Status, BoundOnly, Certified, Unknown, to_string()

### Community 121 - "Q1: CAD application"
Cohesion: 0.19
Nodes (13): C2: no STEP export in the product; a design leaves only as a mesh, a drawing or a toolpath, Local edits of imported geometry are not available, A design made in Q1 cannot be exported as STEP, Not decided and not needed before Phase 4: constraint solver, order of Q1 to Q5, STEP export, controller formats, multi-user editing, Order of Q1 to Q5: a machining-first order would reach G-code sooner; the user chooses, Q1.1 Feature tree, Q1.2 Sketcher (needs a 2D constraint solver, the largest new component in Q1), Q1.3 Features: extrude, revolve, hole, pattern, shell, blends (+5 more)

### Community 122 - "LeafSample"
Cohesion: 0.14
Nodes (13): Instr, a, b, c, op, LeafSample, closest, face (+5 more)

### Community 123 - "FileInfo"
Cohesion: 0.14
Nodes (13): FileInfo, application_protocol, bytes, complete, format, lines, name, originating_system (+5 more)

### Community 124 - "Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU"
Cohesion: 0.22
Nodes (9): Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token, Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU, Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash, The web application (section 13), Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE, C1: where does the GPU run for customers? Four options: workstation, hosted, on-site server, WebGPU, Hook P3: nothing above the backend interface knows the GPU technology; cache builds are cancellable jobs, GATE 1: stop after P6 for the review of Phase 1 (+1 more)

### Community 125 - "Shape"
Cohesion: 0.25
Nodes (8): Shape, Box, Capsule, Cone, Cylinder, Plane, Sphere, Torus

### Community 126 - "CodeCount"
Cohesion: 0.29
Nodes (5): CodeCount, code, kept, total, Diagnostics::by_code()

### Community 127 - "string_view"
Cohesion: 0.33
Nodes (4): ParseLimits, max_nesting, NameEq, parse_exchange_file()

### Community 128 - "ApiVersion"
Cohesion: 0.33
Nodes (4): ApiVersion, major, minor, patch

### Community 129 - "Sample"
Cohesion: 0.33
Nodes (5): Sample, closest, face, gradient, value

### Community 130 - "Hand"
Cohesion: 0.33
Nodes (5): Hand, k, p, shape, value

### Community 131 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.40
Nodes (4): Answer, Outcome, Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?, Source Nodes

### Community 133 - "LeafRange"
Cohesion: 0.50
Nodes (4): LeafRange, lower_ok, upper_ok, value

### Community 135 - "Level"
Cohesion: 0.67
Nodes (3): Level, empty, one_line

## Knowledge Gaps
- **838 isolated node(s):** `Plane`, `Sphere`, `Box`, `Cylinder`, `Capsule` (+833 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1250 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **11 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Reader` connect `Reader Core` to `STEP Attribute Names`, `Exchange-File Records`, `reader.cpp`, `Core Headers and Tests`, `P1: STEP reader (own, read-only)`, `Assembly Representation Mapping`, `Inspect Report Writer`, `Assembly Reader`, `Geometry Reader`, `Diagnostics Counts`, `Format Sources and Process`, `Schema`, `Topology Reader`, `TEST`, `Reader, report and view decisions as built in P1 (R1 to R9)`, `Part Record`, `Job Context`, `Units Reader`, `Census State`, `Units Context`, `Placement Result`?**
  _High betweenness centrality (0.099) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Reader` (e.g. with `R3: a saved view (draughting model) places nothing` and `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields`) actually correct?**
  _`Reader` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `Plane`, `Sphere`, `Box` to the rest of the system?**
  _838 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.06507936507936508 - nodes in this community are weakly interconnected._
- **Why does `Vec3` connect `Vec3` to `Sample`, `Hand`, `Python Tools and Fixtures`, `Core Headers and Tests`, `Inspect Report Writer`, `compile.cpp`, `Model Check Results`, `SourceRef`, `Spline and Edge Tests`, `Frame3`, `primitive.cpp`, `Geometry Reader`, `Edge Tessellation`, `Reader Test Helpers`, `Topology Checks`, `Core Unit Tests`, `scene_support.h`, `B-spline Forms`, `reference.cpp`, `Expected Geometry Checks`, `TEST`, `IVec3`, `surface_cloud`, `NodeId`, `Detail`, `LeafSample`?**
  _High betweenness centrality (0.070) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Parser` (e.g. with `Process P7: the exchange-file syntax follows a publicly hosted committee draft of the format's third edition` and `Layer 1: the exchange file (ISO 10303-21) read into a table of instances`) actually correct?**
  _`Parser` has 3 INFERRED edges - model-reasoned connections that need verification._
- **Should `STEP Attribute Names` be split into smaller, more focused modules?**
  _Cohesion score 0.024691358024691357 - nodes in this community are weakly interconnected._
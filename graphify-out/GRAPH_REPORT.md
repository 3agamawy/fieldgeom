# Graph Report - fieldgeom  (2026-12-04)

## Corpus Check
- 151 files · ~189,308 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 48 file(s) not represented in the graph (top: .stp 38, .cmake 5, (none) 4)
- WARNING: 48 of 199 files seen (24%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 2509 nodes · 5995 edges · 116 communities (107 shown, 9 thin omitted)
- Extraction: 88% EXTRACTED · 12% INFERRED · 0% AMBIGUOUS · INFERRED: 731 edges (avg confidence: 0.88)
- Token cost: 0 input · 0 output

## Community Hubs (Navigation)
- Exchange-File Parser
- STEP Attribute Names
- Face-Set Leaf and Numerics
- Explainer Pages
- Exchange-File Records
- Reading List Papers
- Reader Core
- Reference Rules and Papers
- Python Tools and Fixtures
- JSON Writer
- Open Questions and Later Items
- Benchmark Harness API
- Brief, Phases and Plan
- Reader and CLI Tests
- Product Readiness and Identity
- B-rep Topology Types
- Reader Main Pass
- Core Headers and Tests
- Modules and Layering
- Assembly Data Model
- Fixture Solid Builders
- Fixture Generator Geometry
- Assembly Representation Mapping
- Engine Import Jobs
- Inspect Report Writer
- Parser Tests
- CAM, CMM and Queries
- Cuts, Culling, User Decisions
- Model Check Results
- Assembly Reader
- B-rep Model Geometry
- Spline and Edge Tests
- CLI Tests
- GPU Plan and Thesis Check
- Vectors and Frames
- Bounding Box Reach
- Harness JSON Output
- Diagnostics Test Helpers
- Geometry Reader
- View Page Builder
- Importer Interface
- Engine Facade
- Diagnostics Counts
- Format Sources and Process
- Edge Tessellation
- Entity Schema Table
- Reader Test Helpers
- Byte Sources
- Fixture Shell Emission
- Fixture Part Writers
- Benchmark Build and Tests
- Test Plan Rules
- Topology Reader
- Surface and Curve Kinds
- Importer Registry Tests
- Generated-File Test Cases
- Fixture STEP Writer
- Library Sources and Version
- Topology Checks
- Core Unit Tests
- fg Tool Build
- View Page and Decisions
- Job Progress
- Diagnostic Severity
- Report Totals
- B-spline Forms
- API Tests
- Step 1 Commands and Report
- View Index Entries
- EXPRESS Attribute Tool
- Expected Part Data
- Entity Census Entries
- Part Record
- Expected Shell Data
- Cost Plan and README
- P2 Pass Criteria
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
- No Silent Skips
- Inspect Report Contract
- Web Stack Licences
- Units Reader
- Schema Classification
- Entity Roles
- Python Bindings Plan
- GoogleTest and Dependencies
- P1 Work Items
- Diagnostic Record
- Fuzz Test
- Damage Records
- Importer Tests
- Tooling Decisions
- Working Agreements
- Edge Record
- Entity Lookup
- Expected Edge Data
- Real Files Tests
- Expected Solid Data
- Expected Diagnostics
- Census State
- Units Context
- Placement Result
- Raw Entity
- Smoke Test
- View Check Script

## God Nodes (most connected - your core abstractions)
1. `Reader` - 168 edges
2. `Attrs` - 83 edges
3. `Parser` - 74 edges
4. `JsonWriter` - 54 edges
5. `Obtained: 53 documents, sorted by first author, each title linked to where it can be read` - 54 edges
6. `Inst` - 51 edges
7. `Diagnostics` - 46 edges
8. `Vec3` - 46 edges
9. `ImportResult` - 44 edges
10. `ExchangeFile` - 44 edges

## Surprising Connections (you probably didn't know these)
- `R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable` --rationale_for--> `Diagnostics`  [INFERRED]
  docs/DECISIONS.md → include/fieldgeom/core/diagnostic.h
- `check()` --implements--> `P1.7: validation and measured tolerance`  [INFERRED]
  src/brep/check.cpp → docs/TASKS.md
- `Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings` --semantically_similar_to--> `The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn`  [INFERRED] [semantically similar]
  README.md → docs/reports/P1.md
- `inspect()` --implements--> `Step 1: finish P1, with the edge view (fg inspect and fg view)`  [INFERRED]
  apps/fg/cli.cpp → docs/COST_PLAN.md
- `inspect()` --implements--> `U7: a minimal command-line tool in P1 to inspect a STEP file; Python bindings from P2`  [INFERRED]
  apps/fg/cli.cpp → docs/DECISIONS.md

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Phase 1 pipeline: STEP reader, B-rep to field, GPU evaluation, viewer** — docs_project_brief_p1, docs_project_brief_p2, docs_project_brief_p3, docs_project_brief_p4 [EXTRACTED 1.00]
- **The cost plan's four steps and the hard gate between the first two** — docs_cost_plan_step1, docs_cost_plan_gate_s1, docs_cost_plan_step2, docs_cost_plan_step3, docs_cost_plan_step4 [EXTRACTED 1.00]
- **Nothing is dropped or guessed: S8, N12 and R1 keep every fault and every unevaluated face visible** — docs_decisions_s8, docs_decisions_n12, docs_decisions_r1, docs_project_brief_never_fail_silently [INFERRED 0.85]
- **How a certified distance is produced: exact leaves, the witness check, the tolerance term and outward-rounded intervals** — docs_architecture_face_set_leaf, docs_architecture_witness_check, docs_architecture_file_tolerance, docs_architecture_floating_point, docs_architecture_status_promises [INFERRED 0.85]
- **The same value-preserving pruning rule at three levels: leaves, faces of a face set, moves of a stock** — docs_architecture_pruning_rule, docs_architecture_per_cell_face_list, docs_architecture_stock_provenance [EXTRACTED 1.00]
- **Product-ready mechanisms: facade, jobs, commands, project model, importers** — docs_architecture_facade, docs_architecture_jobs, docs_architecture_commands, docs_architecture_project_model, docs_architecture_importers [EXTRACTED 1.00]
- **The three layers of the STEP reader: exchange file, entity meaning, B-rep building and checking** — docs_specs_p1_layer1, docs_specs_p1_layer2, docs_specs_p1_layer3 [EXTRACTED 1.00]
- **P2 results are checked against independent references, never against the same code** — docs_specs_p2_references, docs_specs_p2_c07, docs_specs_p2_c08_09, docs_specs_p2_c11, docs_specs_p2_c13_14 [EXTRACTED 1.00]
- **The evidence chain: a spec with criteria, tests first, independent references, a report with measured numbers** — docs_decisions_p5, docs_specs_test_plan_rule_tests_first, docs_specs_test_plan_rule_independent, docs_specs_test_plan_rule_measured, docs_specs_test_plan_report_contents [INFERRED 0.85]
- **Sign and containment of an imported solid: pseudo-normals first, ray parity and winding numbers as checks** — docs_refs_reading_list_baerentzen_2005, docs_refs_reading_list_bao_2025, docs_refs_reading_list_jacobson_2013, docs_refs_reading_list_spainhour_2025, docs_refs_reading_list_spainhour_2026, docs_architecture_sign_rule [EXTRACTED 1.00]
- **The voxel and sampled-field baselines that gate G1 compares against** — docs_refs_reading_list_schnoes_2021, docs_refs_reading_list_kurfess_2018, docs_refs_reading_list_miers_2021, docs_refs_reading_list_hasegawa_2018, docs_project_brief_gate_g1 [EXTRACTED 1.00]
- **Feature-free process planning (PARC), the baseline for M6** — docs_refs_reading_list_behandish_2018, docs_refs_reading_list_behandish_2019, docs_refs_reading_list_harabin_2022, docs_refs_reading_list_harabin_2024, docs_project_brief_m6 [EXTRACTED 1.00]
- **Part one tells B-rep versus field with one plate with a hole: the two stacks, 2D, the face set, the box hierarchy, 3D** — docs_interactives_w01_stack, docs_interactives_w02_plate_2d, docs_interactives_w03_face_set, docs_interactives_w04_bvh, docs_interactives_w05_plate_3d [EXTRACTED 1.00]
- **Part two models CPU versus GPU from peak specs: one race, the B-rep pipeline, head to head, generations, two chips** — docs_interactives_w06_cpu_gpu_fields, docs_interactives_w07_brep_pipeline, docs_interactives_w08_brep_vs_field, docs_interactives_w09_gpu_generations, docs_interactives_w10_two_chip_race [EXTRACTED 1.00]
- **How an imported solid answers a probe: the nearest face, the sign from its normal, boxes skipped, the face named** — docs_interactives_w03_face_set_nearest_face, docs_interactives_w03_face_set_sign_from_normal, docs_interactives_w04_bvh_skip_rule, docs_interactives_w03_face_set_face_from_step [INFERRED 0.85]
- **How the build is wired: one library, the command library, the harness library, GoogleTest and the CMake-script tests** — cmakelists_one_library, apps_cmakelists_cli_library, bench_cmakelists_harness_library, tests_cmakelists_googletest_fetch, tests_cmakelists_layering_test, tests_cmakelists_inspect_tests [EXTRACTED 1.00]
- **The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel** — apps_fg_view_page_offline_page, apps_fg_view_page_edge_layers, apps_fg_view_page_colour_modes, apps_fg_view_page_picking, apps_fg_view_page_report_panel [EXTRACTED 1.00]
- **The brief's lineage: version 1, the step-first draft, version 2** — docs_archive_project_brief_v1, docs_archive_project_brief_v2_step_first_draft, docs_project_brief [INFERRED 0.85]

## Communities (116 total, 9 thin omitted)

### Community 0 - "Exchange-File Parser"
Cohesion: 0.08
Nodes (38): Layer 1: the exchange file (ISO 10303-21) read into a table of instances, ParseLimits, max_nesting, append_real(), append_utf8(), ExchangeFile::find(), hex_value(), is_digit() (+30 more)

### Community 1 - "STEP Attribute Names"
Cohesion: 0.02
Nodes (81): Attrs, axis, basis_curve, bound, bound_orientation, cfs_faces, circle_radius, closed_shell_element (+73 more)

### Community 2 - "Face-Set Leaf and Numerics"
Cohesion: 0.06
Nodes (41): Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins), Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only, Certify::Exact: a failed check escalates to a branch-and-bound closest-point search, Distance classes (section 3.2): EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound, Closest point on an edge curve: line and circle in closed form, ellipse by an interval-isolated quartic, Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status, Distance to one trimmed face: the interior term (foot points) and the boundary term (edges), Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box (+33 more)

### Community 3 - "Explainer Pages"
Cohesion: 0.07
Nodes (30): Node kinds: primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep, Each page sits in an iframe whose height follows a message (fgH) posted through shim.js, Part one: B-rep versus field (w01 to w05), Part three: fields through the whole stack (w11), Part two: CPU versus GPU (w06 to w10), Eleven explainer pages, one line each on what it shows, Served by GitHub Pages from docs/ on main (docs/.nojekyll), The pictures in img/ are what the top README shows, taken from the pages in a headless browser (+22 more)

### Community 4 - "Exchange-File Records"
Cohesion: 0.06
Nodes (39): ExchangeFile, cancelled, complete, data_sections, header, header_records, id_index, instances (+31 more)

### Community 5 - "Reading List Papers"
Cohesion: 0.10
Nodes (52): Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992, Inverted trajectory: the swept field is the smallest tool distance over the motion, What the reading changed, and what each source contributed (section 15), Fallback and independent check: ray crossing parity; the generalized winding number is the replacement, Stock update and provenance (Phase 2): first_cut_move is recorded at insertion time, Sweep methods: LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4, Sweeps (section 8, Phase 2): ToolProfile, Motion and SweepMethod behind an interface, Q2.3 Operations: roughing, finishing, 3+2 and continuous 5-axis (+44 more)

### Community 6 - "Reader Core"
Cohesion: 0.05
Nodes (28): Reader, built_as_, built_stamp_, cancelled_, component_group_, component_of_product_, contexts_, ctx_ (+20 more)

### Community 7 - "Reference Rules and Papers"
Cohesion: 0.07
Nodes (39): Composition rules for distance classes: union, intersection, difference, offset, sweep, Mass properties as enclosures computed from ranges, Ranges (section 6.3): the leaf's own range intersected with the centre value plus or minus the rate bound, Not given yet: a stable face name across re-imports, and names for the pieces of a split face, Question for the user: parametric feature history, API-first, or both?, D2: four reference papers are still missing; none blocks a decision in Phase 1 or 2, D3: the review of libfive and nTop is still owed before M7, Q1.1 Feature tree (+31 more)

### Community 8 - "Python Tools and Fixtures"
Cohesion: 0.05
Nodes (16): Box, max, min, placed, model_names(), read_file(), read_model(), TEST() (+8 more)

### Community 9 - "JSON Writer"
Cohesion: 0.07
Nodes (26): JsonWriter, after_key_, Level, empty, one_line, levels_, out_, append_string() (+18 more)

### Community 10 - "Open Questions and Later Items"
Cohesion: 0.07
Nodes (39): Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token, Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU, Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash, Deliberately left open (section 16), The web application (section 13), Ask the user for three real files: prismatic, with fillets and chamfers, with freeform surfaces, Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE, GATE S1 (hard): step 2 starts only when the user explicitly says so (+31 more)

### Community 11 - "Benchmark Harness API"
Cohesion: 0.07
Nodes (34): Accuracy, bound_mm, error_mm, Benchmark, body, name, BuildInfo, build_type (+26 more)

### Community 12 - "Brief, Phases and Plan"
Cohesion: 0.09
Nodes (30): Kill criterion after M3: stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, Version 1: a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7, Reading list in priority A (read fully) and B (skim), STEP, DWG, PDF and STL import were out of scope, Step-first draft: Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it, Reading split by phase: Phase 1 papers read now, the rest when their phase begins, Plan: Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5), fieldgeom column: STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a certified bound, queries on the field itself (+22 more)

### Community 13 - "Reader and CLI Tests"
Cohesion: 0.11
Nodes (14): P1 pass criteria results: all twelve pass (184 of 184 tests on each compiler), 10,000 corrupted copies: no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s, P1 criterion 1: exchange-file parsing, P1 criterion 2: damaged input (10,000 randomly corrupted copies, no crash and no hang), P1 criterion 3: geometry within one unit in the last place, P1 criterion 4: units (the mm, inch and metre models agree), P1 criterion 5: topology checks (closed, oriented, genus; damaged models report their defect), P1 criterion 6: assemblies (tree and transforms, both mechanisms) (+6 more)

### Community 14 - "Product Readiness and Identity"
Cohesion: 0.09
Nodes (27): Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId, Engine API (section 12): what product-ready from day one means in code, Face table of an imported solid: STEP entity id, name, surface kind and geometric signature, Field graph (section 3): nodes, parameters and ids, Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle, Product readiness (section 14): how each part of the Phase 4 product fits the core without redesign, A project is saved as canonical JSON plus resources named by content hash, Project model (section 12.4): Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later (+19 more)

### Community 15 - "B-rep Topology Types"
Cohesion: 0.07
Nodes (30): Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model, P1 goal: read a STEP file into neutral B-rep data, check it, and say exactly what is in it, CoEdge, edge, reversed, Face, complete, loops (+22 more)

### Community 16 - "Reader Main Pass"
Cohesion: 0.12
Nodes (16): Reader::loose_solids(), Reader::not_a_representation(), Reader::placement_frame(), Reader::remove_cycles(), read(), Reader::diag(), Reader::follow(), Reader::follow_item() (+8 more)

### Community 18 - "Modules and Layering"
Cohesion: 0.13
Nodes (24): Layers and modules (kernel, import, product, client) and their dependency order, Module api (fg::api): engine facade, job system, importer and exporter registry, Client bindings (Python fieldgeom, P2): nanobind wrappers over the facade, Module brep (fg::brep): neutral B-rep data, topology validation, the face-set kernel, Module cache (fg::cache): spatial index interface and implementations, Client cli (fg executable, P1), Module compile (fg::compile): lowering a graph to a program (tape), Module core (fg): vectors, transforms, Interval, ids, diagnostics, job context (+16 more)

### Community 19 - "Assembly Data Model"
Cohesion: 0.08
Nodes (28): Assembly, components, roots, Component, children, name, part, source (+20 more)

### Community 20 - "Fixture Solid Builders"
Cohesion: 0.24
Nodes (12): box_solid(), bracket_solid(), cone_apex_solid(), cut_cylinder_solid(), cylinder_solid(), frustum_solid(), Geo, neg() (+4 more)

### Community 21 - "Fixture Generator Geometry"
Cohesion: 0.19
Nodes (21): add(), box_void_solid(), check_solid(), cross(), curve_param(), curve_point(), curve_tangent(), div() (+13 more)

### Community 22 - "Assembly Representation Mapping"
Cohesion: 0.07
Nodes (27): built_, Group, component, part, products, reps, usage_only, Mapped (+19 more)

### Community 23 - "Engine Import Jobs"
Cohesion: 0.09
Nodes (13): ImportJob, impl_, Engine::import(), Engine::import_file(), ImporterRegistry::add(), ImportJob::cancel(), ImportJob::failure(), cancel (+5 more)

### Community 24 - "Inspect Report Writer"
Cohesion: 0.17
Nodes (24): to_string(), box(), box_text(), closed(), edges_by_kind(), faces_by_kind(), kinds(), many() (+16 more)

### Community 26 - "CAM, CMM and Queries"
Cohesion: 0.11
Nodes (26): Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact, Machine models: a chain of axes with solids that are fields; collision is query::clearance, Post-processors: one per target controller behind one interface; the G-code reader is the inverse, Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties, Controller-neutral toolpath format: moves with the tool axis as a direction; arcs stay arcs, C4: the Mazak machine: control options and sample programs are needed for Q3, Hook C3: the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame, Q2.2 Tool library (+18 more)

### Community 27 - "Cuts, Culling, User Decisions"
Cohesion: 0.11
Nodes (16): Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell, Stock = base minus the union of sweeps: exact inside, lower bound outside, M1 was the closed-form cusp test, 0.6251 um, Decisions made by the user (U1 to U17), Hook C1 and C2: a sweep is a leaf with the move index as its instance; cells record the first move that cut them, C1: cusp test and sweep tests, C2: guaranteed interval culling for tool sweeps (500,000 cutter locations), Expected cusp height 0.6251 um for R = 2 mm and s = 100 um (+8 more)

### Community 28 - "Model Check Results"
Cohesion: 0.08
Nodes (25): ModelCheck, extent_max, extent_min, has_extent, measured_tolerance, solids, ShellCheck, boundary_edges (+17 more)

### Community 29 - "Assembly Reader"
Cohesion: 0.17
Nodes (15): inverse(), Transform, pair_key(), Reader::add_occurrence(), Reader::adopt(), Reader::build_part(), Reader::component_for_group(), Reader::component_for_product() (+7 more)

### Community 30 - "B-rep Model Geometry"
Cohesion: 0.09
Nodes (26): P1.1: core additions, B-rep data model, byte sources, Curve, frame, kind, params, source, spline, Model (+18 more)

### Community 31 - "Spline and Edge Tests"
Cohesion: 0.08
Nodes (4): by_definition(), high(), low(), TEST()

### Community 32 - "CLI Tests"
Cohesion: 0.09
Nodes (10): count(), data(), fresh_folder(), Ran, code, err, out, read_file() (+2 more)

### Community 33 - "GPU Plan and Thesis Check"
Cohesion: 0.13
Nodes (19): GPU bricks and local frames (P3): data is re-expressed relative to the brick origin in float64, then rounded to FP32, Spatial cache (section 7): the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU, Step 4: GPU speed check at equal error bound, OpenVDB with NanoVDB (Apache-2.0, a candidate compared with a hash grid at gate G1), The CUDA Toolkit is not installed; it needs approval, asked when P3 is next, Development machine: Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB, Node.js and npm are not installed; needed for P4, Caution: any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for (+11 more)

### Community 34 - "Vectors and Frames"
Cohesion: 0.11
Nodes (26): Extent, edges_not_measured, faces_beyond_edges, max, min, valid, compose(), cross() (+18 more)

### Community 35 - "Bounding Box Reach"
Cohesion: 0.09
Nodes (21): The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges, Unverified: the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves, Not verified, and known limits: no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only, Reach, Arc, a, b, frame (+13 more)

### Community 36 - "Harness JSON Output"
Cohesion: 0.13
Nodes (10): append_key(), append_number(), append_string(), parse_arguments(), ParseOutcome, error, help, options (+2 more)

### Community 37 - "Diagnostics Test Helpers"
Cohesion: 0.10
Nodes (16): all_messages(), codes(), dump(), first(), many_instances(), parse(), Parsed, diags (+8 more)

### Community 38 - "Geometry Reader"
Cohesion: 0.21
Nodes (11): Reader::rep_has_item(), Reader::scan_items(), Reader::curve(), Reader::direction3(), Reader::frame(), Reader::placeholder_curve(), Reader::placeholder_surface(), Reader::point3() (+3 more)

### Community 39 - "View Page Builder"
Cohesion: 0.11
Nodes (20): html_text(), matrix(), Placeholders for the title, the report and the model that fg view fills in, view_model_json(), view_page(), ViewStats, chord_tolerance, edges (+12 more)

### Community 40 - "Importer Interface"
Cohesion: 0.13
Nodes (11): Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult, STL is the second importer (P4): a triangle mesh is a face set of planar faces, Importer, Probe, detail, recognized, ByteSource, ImporterRegistry::find() (+3 more)

### Community 41 - "Engine Facade"
Cohesion: 0.10
Nodes (11): Hook P1 and P2: engine facade, job context and command log exist from the first import; the project file has a schema version, P1.10: engine facade, importer registry, import as a job, ApiVersion, major, minor, patch, Engine, EngineConfig (+3 more)

### Community 42 - "Diagnostics Counts"
Cohesion: 0.12
Nodes (11): Diagnostics, CodeCount, code, kept, total, Counts, kept, total (+3 more)

### Community 43 - "Format Sources and Process"
Cohesion: 0.15
Nodes (9): Process decisions (P1 to P9), D1: the text of the ISO STEP standards was not obtained; what could not be verified, Measured on the 37 public files: 9.2% of the edges are B-splines and 1,478 of 7,987 faces (18.5%) are not exact yet, Legal and licensing rules (brief section 7), Faces: 46.8% cylinder, 30.3% plane, 11.6% cone, 4.6% torus, 3.9% sphere, 2.9% B-spline. Edges: 50.9% line, 38.7% circle, 9.2% B-spline, 1,478 faces (18.5%) are not exact yet: on a B-spline surface or bounded by a B-spline edge, The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn, Sources for the format: public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files (+1 more)

### Community 44 - "Edge Tessellation"
Cohesion: 0.26
Nodes (19): BSplineCurve, degree, knots, points, weights, cut(), distance_to_chord(), edge_polyline() (+11 more)

### Community 45 - "Entity Schema Table"
Cohesion: 0.10
Nodes (13): Attrs::Attrs(), Schema::get(), EntityInfo, ancestors, attrs, label, layout, name (+5 more)

### Community 46 - "Reader Test Helpers"
Cohesion: 0.13
Nodes (16): Box, a, b, curve, text, circle(), count_at(), find_curve() (+8 more)

### Community 47 - "Byte Sources"
Cohesion: 0.14
Nodes (6): FileSource, file_, MemorySource, bytes_, FileSource::read_at(), MemorySource::read_at()

### Community 48 - "Fixture Shell Emission"
Cohesion: 0.11
Nodes (12): compose(), emit_solid(), lengths(), flag(), reversed_loop(), rotate(), scaled(), shell_stats() (+4 more)

### Community 49 - "Fixture Part Writers"
Cohesion: 0.16
Nodes (8): Shape, single(), Units, write_assembly(), write_parts(), single_unbalanced(), unbalance(), unbalanced_diags()

### Community 50 - "Benchmark Build and Tests"
Cohesion: 0.13
Nodes (5): Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document, The harness records the compiler and the build type with every run, The bench folder comes before the tests, because the harness has unit tests of its own, M0 pass criteria: a clean build and passing tests on both presets, an empty benchmark document, the format check, TEST()

### Community 51 - "Test Plan Rules"
Cohesion: 0.12
Nodes (7): Brute-force reference: surface samples are kept only where the composite field changes sign, Property tests on random scenes of two to eight primitives, P2 criterion 7: the sign equals the Boolean twin's at 100,000 points per model, Brute-force reference sizes: spacing 0.02 mm, 100 scenes of 200 points, 100,000 points per imported model, P2 tests by module, What an item's report contains, Test rules (seven)

### Community 52 - "Topology Reader"
Cohesion: 0.16
Nodes (5): P1.6: geometry and topology into brep::Model, Reader::bound(), Reader::edge(), Reader::face(), Reader::shell()

### Community 53 - "Surface and Curve Kinds"
Cohesion: 0.12
Nodes (18): CurveKind, BSpline, Circle, Ellipse, Line, Unsupported, is_exact(), SurfaceKind (+10 more)

### Community 54 - "Importer Registry Tests"
Cohesion: 0.12
Nodes (11): ImporterInfo, extensions, name, version, ImporterRegistry::list(), Seen, cancelled, finished (+3 more)

### Community 55 - "Generated-File Test Cases"
Cohesion: 0.12
Nodes (14): expect_assembly(), expect_diagnostics(), expected_files(), file_label(), GeneratedFile, TEST_P(), XFile, diags (+6 more)

### Community 56 - "Fixture STEP Writer"
Cohesion: 0.18
Nodes (4): real(), extrusion(), rational_curve(), Writer

### Community 57 - "Library Sources and Version"
Cohesion: 0.13
Nodes (8): Project version 0.0.1, passed to the library as definitions, Version, major_version, minor_version, patch_version, FileSource::FileSource(), MemorySource::MemorySource(), version_string()

### Community 58 - "Topology Checks"
Cohesion: 0.26
Nodes (14): dot(), norm(), check(), check_shell(), distance_to(), number(), parameter_of(), planar_area() (+6 more)

### Community 60 - "fg Tool Build"
Cohesion: 0.14
Nodes (5): The page of fg view is embedded in the tool as bytes at build time, The executable fg, from main.cpp, linked to the command library, Trying it: fg inspect and fg view on a generated test model; exit codes 0, 2 and 1, random_vec(), uniform()

### Community 61 - "View Page and Decisions"
Cohesion: 0.14
Nodes (8): The page writes its counts and status into data attributes of the body for checks from outside, Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind, Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends, A link can open the page on one colouring and one picked edge, Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part, WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection, Reader, report and view decisions as built in P1 (R1 to R9), One reader fault was found on the real files and fixed: a saved view was read as an assembly placement

### Community 62 - "Job Progress"
Cohesion: 0.12
Nodes (13): Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core, JobProgress, fraction, stage, state, JobState, Cancelled, Failed (+5 more)

### Community 63 - "Diagnostic Severity"
Cohesion: 0.18
Nodes (9): Severity, Error, Info, Warning, Diagnostics::add(), Diagnostics::add_once(), Diagnostics::count(), Diagnostics::Diagnostics() (+1 more)

### Community 64 - "Report Totals"
Cohesion: 0.12
Nodes (15): Totals, closed_solids, edges, edges_by_kind, edges_not_measured, faces, faces_beyond_edges, faces_by_kind (+7 more)

### Community 65 - "B-spline Forms"
Cohesion: 0.13
Nodes (13): basis(), distance_to_polyline(), Form, degree, knots, name, points, same_sense (+5 more)

### Community 66 - "API Tests"
Cohesion: 0.14
Nodes (3): data(), report_of(), TEST()

### Community 67 - "Step 1 Commands and Report"
Cohesion: 0.24
Nodes (10): html_text(), index_page(), inspect(), run(), view(), Largest file (5.83 MB): fg inspect --json takes 129 ms and 24.1 MB of peak memory, Views of the public files: 6 loaded fully, 30 partly, 1 has no solid (tessellated geometry only), What exists after P1: the reader, fg inspect, fg view, the engine facade (+2 more)

### Community 68 - "View Index Entries"
Cohesion: 0.13
Nodes (14): Viewed, edges, errors, faces, faces_not_exact, file, not_drawn, note (+6 more)

### Community 69 - "EXPRESS Attribute Tool"
Cohesion: 0.24
Nodes (10): P1.0: verify the public format sources and sample terms (entity table: 135 entities, no mismatch), cmd_check(), table_full(), cmd_show(), describe(), Entity, full_order(), main() (+2 more)

### Community 70 - "Expected Part Data"
Cohesion: 0.13
Nodes (15): XPart, angle, curves, edges, faces, length, measured, name (+7 more)

### Community 71 - "Entity Census Entries"
Cohesion: 0.14
Nodes (14): CensusEntry, count, ignored, kind, reported, treatment, type, used (+6 more)

### Community 72 - "Part Record"
Cohesion: 0.15
Nodes (13): Part, check, model, name, source, stated_tolerance, units, Units (+5 more)

### Community 73 - "Expected Shell Data"
Cohesion: 0.14
Nodes (14): XShell, boundary, closed, e, f, faces, genus, id (+6 more)

### Community 74 - "Cost Plan and README"
Cohesion: 0.18
Nodes (9): Estimated total of the four steps: 14.5 to 26 hours, about $377 to $676 (estimates, not measurements), Step 1: finish P1, with the edge view (fg inspect and fg view), Step 3: finish the view, A stop report of at most 12 lines after each step, The view (fg view): one self-contained offline HTML page per model under out/view, P1.13: fg view, a 3D edge outline beside the inspect report, Phase 1 build plan in the current order (steps 1 to 4, Gate S1), Status: early development; P1 and fg are done; the engine does not produce a field yet (+1 more)

### Community 75 - "P2 Pass Criteria"
Cohesion: 0.18
Nodes (13): Slimmed P2: criteria 1 to 18 and 22, no Python bindings, P2 criteria 8 and 9: distance against closed forms and against brute force, P2 criterion 10: the largest error bound on the test models is at most 1 nm (a target until measured), P2 criterion 11: the in-trim test against the slow method, P2 criterion 12: face and instance identity equals the brute-force nearest face, P2 criteria 13 and 14: special positions, and the fallback, P2 criterion 16: bound-only faces never give a confident wrong answer, P2 criterion 17: the hierarchy changes nothing, bit for bit (+5 more)

### Community 76 - "Job Context"
Cohesion: 0.18
Nodes (5): JobContext, ImportOptions, max_bytes, null_job_context(), NullJobContext

### Community 77 - "Model Extent"
Cohesion: 0.15
Nodes (9): ModelExtent, chord_tolerance, complete, placed_parts, solids, tight, total, visit() (+1 more)

### Community 78 - "File Header"
Cohesion: 0.15
Nodes (11): Header, author, authorization, description, implementation_level, name, organization, originating_system (+3 more)

### Community 79 - "Import Job Internals"
Cohesion: 0.19
Nodes (5): ImportJob::Impl, failure, mutex, result, source

### Community 80 - "Expected Geometry Checks"
Cohesion: 0.24
Nodes (11): by_entity(), expect_geometry(), expect_part(), expect_vec(), is_zero(), scale_of(), within_ulp(), XV3 (+3 more)

### Community 81 - "Expected Geometry Data"
Cohesion: 0.15
Nodes (12): XGeo, id, kind, o, params, x, y, z (+4 more)

### Community 82 - "Expected Face Loops"
Cohesion: 0.18
Nodes (12): same_cycle(), XCoEdge, edge, reversed, XFace, id, loops, same (+4 more)

### Community 83 - "Build Script and M0"
Cohesion: 0.18
Nodes (7): Milestones M0 to M7, How to build: tools/build.ps1 (default and clang-cl presets, -Bench, -Format, -Clean), P0: repo, build, test runner, benchmark harness (was M0), M0 measured outcome (2026-12-03, commit 4cb9d66): 6 of 6 tests on MSVC and on clang-cl, no warnings, M0 scope: CMake project, static library, GoogleTest through CTest, the fg_bench harness, formatting, tools/build.ps1, P1 criterion 11: a clean build on MSVC and clang-cl, Building on Windows with tools/build.ps1

### Community 84 - "Parameter Value Kinds"
Cohesion: 0.17
Nodes (12): ValueKind, Binary, Derived, Enum, Integer, List, Omitted, Other (+4 more)

### Community 85 - "Model Dump Functions"
Cohesion: 0.26
Nodes (8): cstr(), dump_geo(), dump_part(), frame12(), hx(), main(), Out, vec3()

### Community 86 - "Topology Scratch State"
Cohesion: 0.18
Nodes (8): Scratch, first_face, forward, parent, touched_edges, touched_vertices, uses, vertex_seen

### Community 87 - "No Silent Skips"
Cohesion: 0.24
Nodes (8): Not converted: deferred, unsupported and unknown entity types, each with its count, P1 criterion 7: nothing skipped silently (instances = used + ignored + reported), P1.9: census, accounting, diagnostics, Accounting, ignored, instances, reported, used

### Community 88 - "Inspect Report Contract"
Cohesion: 0.24
Nodes (7): Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census, The inspection tool: fg inspect <file> [--json], Layer 3: building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree), Not in P1: distance, sign, B-spline evaluation, display, face matching, writing STEP, P1.11: fg inspect and its stored reports, with bounding boxes in mm, fg inspect run as a user starts it on four test models: the output equals the stored report byte for byte and the exit code says whether there are errors, StoredReport

### Community 89 - "Web Stack Licences"
Cohesion: 0.38
Nodes (6): Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft, TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4), cpp-httplib (MIT, planned for the service in P4), Mongoose was checked and excluded (GPL version 2 or commercial), nlohmann/json (MIT, planned for the service and the project file), Third-party components in use and planned, with their licences

### Community 90 - "Units Reader"
Cohesion: 0.31
Nodes (5): P1.5: units and contexts, lower(), Reader::context_of(), Reader::unit_factor(), si_exponent()

### Community 91 - "Schema Classification"
Cohesion: 0.44
Nodes (4): matches(), Schema::Schema(), table_error(), words()

### Community 92 - "Entity Roles"
Cohesion: 0.20
Nodes (10): RawClass, label, pattern, role, Role, Deferred, Ignored, Known (+2 more)

### Community 93 - "Python Bindings Plan"
Cohesion: 0.25
Nodes (7): fg probe (planned): distance, sign, face and instance id, bound and status at a point, Step 2: P2 slimmed, with slices (fg probe), nanobind (BSD-3-Clause, planned for the Python bindings in P2), pypdf 7.2.0 (BSD-3-Clause, for reading the reference PDFs), A project-local .venv holding pypdf, ignored by git, B3: Python packages for P2 go into the project's own .venv, Around it: the facade grows to import, compile, evaluate; Python bindings; fg probe

### Community 94 - "GoogleTest and Dependencies"
Cohesion: 0.25
Nodes (3): GoogleTest 1.18.0 (BSD-3-Clause, tests only), Test tiers: unit, property quick, property full, samples, Python, benchmark, GoogleTest cases are discovered by CTest and labelled unit

### Community 95 - "P1 Work Items"
Cohesion: 0.22
Nodes (7): P1: STEP reader (own, read-only), P1.12: real files (37 public files and two of the user's), P1.2: exchange-file parser, tests first, P1.3: damaged-input and random-corruption tests, P1.4: test-file generator and the 38 generated models, P1.7: validation and measured tolerance, P1.8: assemblies

### Community 96 - "Diagnostic Record"
Cohesion: 0.22
Nodes (8): Diagnostic, code, effect, entity_id, entity_type, line, message, severity

### Community 97 - "Fuzz Test"
Cohesion: 0.28
Nodes (4): below(), corrupt(), read_file(), TEST()

### Community 98 - "Damage Records"
Cohesion: 0.22
Nodes (7): Damage, code, data, id, line, name, remain

### Community 99 - "Importer Tests"
Cohesion: 0.32
Nodes (4): expect_accounting(), import(), read_file(), TEST()

### Community 100 - "Tooling Decisions"
Cohesion: 0.36
Nodes (4): C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH, Tooling decisions (T1 to T12), Toolchain from VS Build Tools 2022: MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH, Compiler settings: C++20, warnings as errors (/W4 /WX /permissive-), /fp:precise, no fast-math

### Community 102 - "Edge Record"
Cohesion: 0.25
Nodes (8): Edge, curve, same_sense, source, t0, t1, v0, v1

### Community 103 - "Entity Lookup"
Cohesion: 0.29
Nodes (4): Reader::is(), Ent, None, role

### Community 104 - "Expected Edge Data"
Cohesion: 0.25
Nodes (8): XEdge, curve, id, same, t0, t1, v0, v1

### Community 106 - "Expected Solid Data"
Cohesion: 0.29
Nodes (7): XSolid, box_max, box_min, has_box, id, name, shells

### Community 107 - "Expected Diagnostics"
Cohesion: 0.33
Nodes (5): XDiag, code, id, line, n

### Community 108 - "Census State"
Cohesion: 0.40
Nodes (5): State, Ignored, Reported, Unseen, Used

### Community 109 - "Units Context"
Cohesion: 0.50
Nodes (3): Context, stated, units

### Community 110 - "Placement Result"
Cohesion: 0.50
Nodes (4): Placement, Failed, Ok, Unsupported

### Community 111 - "Raw Entity"
Cohesion: 0.50
Nodes (4): RawEntity, attrs, name, supers

## Knowledge Gaps
- **643 isolated node(s):** `file`, `page`, `status`, `note`, `parts` (+638 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 965 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **9 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Reader` connect `Reader Core` to `STEP Attribute Names`, `Exchange-File Records`, `Reader Main Pass`, `Core Headers and Tests`, `Modules and Layering`, `Assembly Representation Mapping`, `Assembly Reader`, `Geometry Reader`, `View Page Builder`, `Diagnostics Counts`, `Entity Schema Table`, `Topology Reader`, `View Page and Decisions`, `Part Record`, `Job Context`, `Inspect Report Contract`, `Units Reader`, `Importer Tests`, `Entity Lookup`, `Census State`, `Units Context`, `Placement Result`?**
  _High betweenness centrality (0.247) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Reader` (e.g. with `R3: a saved view (draughting model) places nothing` and `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields`) actually correct?**
  _`Reader` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `file`, `page`, `status` to the rest of the system?**
  _643 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Exchange-File Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.0822814399251987 - nodes in this community are weakly interconnected._
- **Why does `JobContext` connect `Job Context` to `Exchange-File Parser`, `GPU Plan and Thesis Check`, `Exchange-File Records`, `Diagnostics Test Helpers`, `Reader Core`, `Importer Interface`, `Engine Facade`, `Import Job Internals`, `Reader Main Pass`, `Core Headers and Tests`, `Core Unit Tests`, `Job Progress`?**
  _High betweenness centrality (0.090) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Parser` (e.g. with `Process P7: the exchange-file syntax follows a publicly hosted committee draft of the format's third edition` and `Layer 1: the exchange file (ISO 10303-21) read into a table of instances`) actually correct?**
  _`Parser` has 3 INFERRED edges - model-reasoned connections that need verification._
- **Should `STEP Attribute Names` be split into smaller, more focused modules?**
  _Cohesion score 0.024691358024691357 - nodes in this community are weakly interconnected._
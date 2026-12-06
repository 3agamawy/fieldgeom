# Graph Report - fieldgeom  (2026-12-05)

## Corpus Check
- 161 files · ~249,384 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 51 file(s) not represented in the graph (top: .stp 41, .cmake 5, (none) 4)
- WARNING: 51 of 238 files seen (21%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 3603 nodes · 8842 edges · 158 communities (147 shown, 11 thin omitted)
- Extraction: 88% EXTRACTED · 12% INFERRED · 0% AMBIGUOUS · INFERRED: 1101 edges (avg confidence: 0.87)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `50a34c56`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Parser
- STEP Attribute Names
- The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces
- Explainer Pages
- Exchange-File Records
- Reading List Papers
- Reader Core
- docs/OPEN_QUESTIONS.md
- Python Tools and Fixtures
- JSON Writer
- docs/COST_PLAN.md
- Context
- Brief, Phases and Plan
- harness.cpp
- Product Readiness and Identity
- B-rep Topology Types
- TEST
- Core Headers and Tests
- reader.cpp
- Assembly
- Fixture Solid Builders
- Fixture Generator Geometry
- Assembly Representation Mapping
- Engine Import Jobs
- Inspect Report Writer
- Parser Tests
- CAM, CMM and Queries
- .lower
- ShellCheck
- Assembly Reader
- SourceRef
- Spline and Edge Tests
- CLI Tests
- P1: STEP reader (own, read-only)
- Extent
- primitive.cpp
- Program
- Diagnostics Test Helpers
- Geometry Reader
- View Page Builder
- ByteSource
- Engine Facade
- Diagnostics Counts
- express_attrs.py
- Edge Tessellation
- Schema
- part21.cpp
- Byte Sources
- Fixture Shell Emission
- Fixture Part Writers
- C1: cusp test and sweep tests
- FaceSet::Data
- Surface and Curve Kinds
- Importer Registry Tests
- reader_test.cpp
- face_set.cpp
- harness.h
- PFace
- Core Unit Tests
- write_parts
- Job Progress
- Diagnostic Severity
- Report Totals
- B-spline Forms
- API Tests
- Step 1 Commands and Report
- View Index Entries
- Solid
- Expected Part Data
- Graph
- Part
- Expected Shell Data
- sqr
- reference.cpp
- Job Context
- TEST
- File Header
- Import Job Internals
- Expected Geometry Checks
- Expected Geometry Data
- Expected Face Loops
- Stretch
- Parameter Value Kinds
- Model Dump Functions
- Topology Scratch State
- face_cloud
- One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which
- Web Stack Licences
- Interval
- fetch_refs.py
- TEST
- DistanceClass
- model.h
- IAffine
- Diagnostic Record
- Fuzz Test
- Damage Records
- Vec3
- Component
- graph.cpp
- surface_cloud
- Dump
- Expected Edge Data
- Real Files Tests
- Expected Solid Data
- XDiag
- Census State
- Units Context
- Placement Result
- NodeId
- Frame3
- View Check Script
- TEST
- Kind
- TEST
- Detail
- norm
- EvalOptions
- SolidCheck
- LeafSample
- FileInfo
- fg/view_page.html
- Shape
- Loaded
- CensusEntry
- XFile
- Sample
- Hand
- Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?
- to_json
- compile.cpp
- Box3
- Level
- Benchmark
- Options
- Op
- FaceSet::Data
- TEST
- FacePoint
- LeafKind
- run_benchmarks
- NodeId
- string_view
- Result
- CodeCount
- The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn
- Foot
- Importer
- Nearest
- Sweep
- BuildInfo
- Units
- Tally
- Reader::loose_solids

## God Nodes (most connected - your core abstractions)
1. `Reader` - 170 edges
2. `Vec3` - 113 edges
3. `Attrs` - 87 edges
4. `IVec3` - 75 edges
5. `Parser` - 74 edges
6. `Interval` - 69 edges
7. `Graph` - 61 edges
8. `JsonWriter` - 54 edges
9. `Obtained: 53 documents, sorted by first author, each title linked to where it can be read` - 54 edges
10. `Inst` - 52 edges

## Surprising Connections (you probably didn't know these)
- `R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable` --rationale_for--> `Diagnostics`  [INFERRED]
  docs/DECISIONS.md → include/fieldgeom/core/diagnostic.h
- `check()` --implements--> `P1.7: validation and measured tolerance`  [INFERRED]
  src/brep/check.cpp → docs/TASKS.md
- `Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings` --semantically_similar_to--> `The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn`  [INFERRED] [semantically similar]
  README.md → docs/reports/P1.md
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

## Communities (158 total, 11 thin omitted)

### Community 0 - "Parser"
Cohesion: 0.07
Nodes (23): Layer 1: the exchange file (ISO 10303-21) read into a table of instances, is_ignored(), Parser, begin_, end_, eof_, error_, error_line_ (+15 more)

### Community 1 - "STEP Attribute Names"
Cohesion: 0.02
Nodes (85): Attrs, axis, basis_curve, bound, bound_orientation, cfs_faces, circle_radius, closed_shell_element (+77 more)

### Community 2 - "The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces"
Cohesion: 0.04
Nodes (61): Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins), Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only, Certify::Exact: a failed check escalates to a branch-and-bound closest-point search, Distance classes (section 3.2): EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound, Closest point on an edge curve: line and circle in closed form, ellipse by an interval-isolated quartic, Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status, Distance to one trimmed face: the interior term (foot points) and the boundary term (edges), Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box (+53 more)

### Community 3 - "Explainer Pages"
Cohesion: 0.06
Nodes (30): Node kinds: primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep, Each page sits in an iframe whose height follows a message (fgH) posted through shim.js, Part one: B-rep versus field (w01 to w05), Part three: fields through the whole stack (w11), Part two: CPU versus GPU (w06 to w10), Eleven explainer pages, one line each on what it shows, Served by GitHub Pages from docs/ on main (docs/.nojekyll), The pictures in img/ are what the top README shows, taken from the pages in a headless browser (+22 more)

### Community 4 - "Exchange-File Records"
Cohesion: 0.07
Nodes (33): ExchangeFile, cancelled, complete, data_sections, header, header_records, id_index, instances (+25 more)

### Community 5 - "Reading List Papers"
Cohesion: 0.06
Nodes (83): Composition rules for distance classes: union, intersection, difference, offset, sweep, Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992, Inverted trajectory: the swept field is the smallest tool distance over the motion, Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle, What the reading changed, and what each source contributed (section 15), Fallback and independent check: ray crossing parity; the generalized winding number is the replacement, Spatial cache (section 7): the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU, Stock = base minus the union of sweeps: exact inside, lower bound outside (+75 more)

### Community 6 - "Reader Core"
Cohesion: 0.05
Nodes (28): Reader, built_as_, built_stamp_, cancelled_, component_group_, component_of_product_, contexts_, ctx_ (+20 more)

### Community 7 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.07
Nodes (38): Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId, Face table of an imported solid: STEP entity id, name, surface kind and geometric signature, Deliberately left open (section 16), Not given yet: a stable face name across re-imports, and names for the pieces of a split face, Every answer names the STEP face that produced it, A2: which CAD systems and STEP exporters do the customers use?, B4: pass criteria for P3 to P6: go on without waiting while they stay within the test plan, C3: the NanoVDB licence is Apache 2.0; nothing is built on it (+30 more)

### Community 8 - "Python Tools and Fixtures"
Cohesion: 0.09
Nodes (12): P1 criterion 10: determinism across runs, thread counts and compilers, Box, max, min, placed, model_names(), read_file(), read_model() (+4 more)

### Community 9 - "JSON Writer"
Cohesion: 0.08
Nodes (23): JsonWriter, after_key_, levels_, out_, append_string(), json_string(), JsonWriter::before_value(), JsonWriter::begin_array() (+15 more)

### Community 10 - "docs/COST_PLAN.md"
Cohesion: 0.09
Nodes (19): Ask the user for three real files: prismatic, with fillets and chamfers, with freeform surfaces, Estimated total of the four steps: 14.5 to 26 hours, about $377 to $676 (estimates, not measurements), fg probe (planned): distance, sign, face and instance id, bound and status at a point, GATE S1 (hard): step 2 starts only when the user explicitly says so, An independent check against Open CASCADE in tests only: discussed and deferred, Step 1: finish P1, with the edge view (fg inspect and fg view), Step 2: P2 slimmed, with slices (fg probe), A stop report of at most 12 lines after each step (+11 more)

### Community 11 - "Context"
Cohesion: 0.20
Nodes (8): Accuracy, bound_mm, error_mm, Context, Metric, name, unit, value

### Community 12 - "Brief, Phases and Plan"
Cohesion: 0.06
Nodes (36): Kill criterion after M3: stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, Milestones M0 to M7, Version 1: a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7, Reading list in priority A (read fully) and B (skim), Step-first draft: Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it, Reading split by phase: Phase 1 papers read now, the rest when their phase begins, Plan: Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5), How to build: tools/build.ps1 (default and clang-cl presets, -Bench, -Format, -Clean) (+28 more)

### Community 13 - "harness.cpp"
Cohesion: 0.10
Nodes (5): P1 criterion 9: fg inspect --json equals the stored report, Version, major_version, minor_version, patch_version

### Community 14 - "Product Readiness and Identity"
Cohesion: 0.07
Nodes (45): Engine API (section 12): what product-ready from day one means in code, Field graph (section 3): nodes, parameters and ids, Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult, Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core, Layers and modules (kernel, import, product, client) and their dependency order, Module api (fg::api): engine facade, job system, importer and exporter registry, Client bindings (Python fieldgeom, P2): nanobind wrappers over the facade, Module brep (fg::brep): neutral B-rep data, topology validation, the face-set kernel (+37 more)

### Community 15 - "B-rep Topology Types"
Cohesion: 0.07
Nodes (31): Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model, P1 goal: read a STEP file into neutral B-rep data, check it, and say exactly what is in it, CoEdge, edge, reversed, Face, complete, loops (+23 more)

### Community 16 - "TEST"
Cohesion: 0.10
Nodes (6): full_tier(), expect_honest(), half_width(), magnitude(), refit_edges(), TEST()

### Community 18 - "reader.cpp"
Cohesion: 0.14
Nodes (12): read(), Reader::diag(), Reader::enum_text(), Reader::is(), Reader::is_view(), Reader::label(), Reader::Reader(), Reader::src() (+4 more)

### Community 19 - "Assembly"
Cohesion: 0.17
Nodes (11): Assembly, components, roots, ImporterInfo, extensions, name, version, Placed (+3 more)

### Community 20 - "Fixture Solid Builders"
Cohesion: 0.22
Nodes (14): box_solid(), bracket_solid(), cone_apex_solid(), cut_cylinder_solid(), cylinder_solid(), frustum_solid(), Geo, neg() (+6 more)

### Community 21 - "Fixture Generator Geometry"
Cohesion: 0.20
Nodes (20): add(), box_void_solid(), check_solid(), cross(), curve_param(), curve_point(), curve_tangent(), div() (+12 more)

### Community 22 - "Assembly Representation Mapping"
Cohesion: 0.07
Nodes (27): built_, Group, component, part, products, reps, usage_only, Mapped (+19 more)

### Community 23 - "Engine Import Jobs"
Cohesion: 0.09
Nodes (13): ImportJob, impl_, Engine::import(), Engine::import_file(), ImporterRegistry::add(), ImportJob::cancel(), ImportJob::failure(), cancel (+5 more)

### Community 24 - "Inspect Report Writer"
Cohesion: 0.11
Nodes (33): ImportResult, accounting, assembly, cancelled, census, diagnostics, file, parts (+25 more)

### Community 26 - "CAM, CMM and Queries"
Cohesion: 0.11
Nodes (25): Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact, Machine models: a chain of axes with solids that are fields; collision is query::clearance, Post-processors: one per target controller behind one interface; the G-code reader is the inverse, Product readiness (section 14): how each part of the Phase 4 product fits the core without redesign, Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties, Controller-neutral toolpath format: moves with the tool axis as a direction; arcs stay arcs, C4: the Mazak machine: control options and sample programs are needed for Q3, Hook C3: the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame (+17 more)

### Community 27 - ".lower"
Cohesion: 0.17
Nodes (11): Resources, Context, identity, path, scale, describe(), Lowering, number() (+3 more)

### Community 28 - "ShellCheck"
Cohesion: 0.14
Nodes (13): ShellCheck, boundary_edges, closed, edges, faces, genus, incomplete_faces, loops (+5 more)

### Community 29 - "Assembly Reader"
Cohesion: 0.17
Nodes (12): inverse(), pair_key(), Reader::add_occurrence(), Reader::adopt(), Reader::build_part(), Reader::component_for_group(), Reader::component_for_product(), Reader::placement_from_mapped_item() (+4 more)

### Community 30 - "SourceRef"
Cohesion: 0.06
Nodes (35): Curve, frame, kind, params, source, spline, Edge, curve (+27 more)

### Community 31 - "Spline and Edge Tests"
Cohesion: 0.05
Nodes (21): all_diagnostics(), Box, a, b, curve, text, by_definition(), circle() (+13 more)

### Community 32 - "CLI Tests"
Cohesion: 0.09
Nodes (10): count(), data(), fresh_folder(), Ran, code, err, out, read_file() (+2 more)

### Community 33 - "P1: STEP reader (own, read-only)"
Cohesion: 0.06
Nodes (37): Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token, GPU bricks and local frames (P3): data is re-expressed relative to the brick origin in float64, then rounded to FP32, Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU, Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash, The web application (section 13), STEP, DWG, PDF and STL import were out of scope, Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE, Step 4: GPU speed check at equal error bound (+29 more)

### Community 34 - "Extent"
Cohesion: 0.10
Nodes (21): Extent, edges_not_measured, faces_beyond_edges, max, min, valid, Reach, arcs (+13 more)

### Community 35 - "primitive.cpp"
Cohesion: 0.12
Nodes (35): clamp(), direction(), IVec3, x, y, z, Params, bounds() (+27 more)

### Community 36 - "Program"
Cohesion: 0.09
Nodes (18): Compiled, diagnostics, program, FaceSet, InstanceInfo, path, Program, bounds (+10 more)

### Community 37 - "Diagnostics Test Helpers"
Cohesion: 0.11
Nodes (14): codes(), dump(), first(), many_instances(), parse(), Parsed, diags, file (+6 more)

### Community 38 - "Geometry Reader"
Cohesion: 0.11
Nodes (29): P1.6: geometry and topology into brep::Model, Reader::not_a_representation(), Reader::placement_frame(), Reader::remove_cycles(), Reader::rep_has_item(), Reader::scan_items(), Reader::curve(), Reader::direction3() (+21 more)

### Community 39 - "View Page Builder"
Cohesion: 0.11
Nodes (18): html_text(), Placeholders for the title, the report and the model that fg view fills in, view_model_json(), view_page(), ViewStats, chord_tolerance, edges, edges_not_drawn (+10 more)

### Community 40 - "ByteSource"
Cohesion: 0.16
Nodes (8): P1.1: core additions, B-rep data model, byte sources, ByteSource, ImporterRegistry::find(), FileSource::FileSource(), FileSource::read_at(), MemorySource::MemorySource(), MemorySource::read_at(), read_all()

### Community 41 - "Engine Facade"
Cohesion: 0.09
Nodes (12): Hook P1 and P2: engine facade, job context and command log exist from the first import; the project file has a schema version, P1.10: engine facade, importer registry, import as a job, ApiVersion, major, minor, patch, Engine, EngineConfig (+4 more)

### Community 42 - "Diagnostics Counts"
Cohesion: 0.14
Nodes (8): Diagnostics, Counts, kept, total, max_per_code_, totals_, all_messages(), expect_diagnostics()

### Community 43 - "express_attrs.py"
Cohesion: 0.10
Nodes (17): Process decisions (P1 to P9), D1: the text of the ISO STEP standards was not obtained; what could not be verified, Legal and licensing rules (brief section 7), P1 criterion 12: every real file under samples/ loads, Sources for the format: public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files, Layer 2: what the entities mean, a table of entity types and attribute orders, Layer 3: building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree), Not in P1: distance, sign, B-spline evaluation, display, face matching, writing STEP (+9 more)

### Community 44 - "Edge Tessellation"
Cohesion: 0.26
Nodes (19): BSplineCurve, degree, knots, points, weights, cut(), distance_to_chord(), edge_polyline() (+11 more)

### Community 45 - "Schema"
Cohesion: 0.05
Nodes (39): Attrs::Attrs(), Reader::get(), Reader::role(), Attr, index, owner, Schema::get(), Ent (+31 more)

### Community 46 - "part21.cpp"
Cohesion: 0.29
Nodes (7): ExchangeFile::find(), hex_value(), is_digit(), is_letter(), is_lower(), is_upper(), to_upper()

### Community 47 - "Byte Sources"
Cohesion: 0.18
Nodes (4): FileSource, file_, MemorySource, bytes_

### Community 48 - "Fixture Shell Emission"
Cohesion: 0.11
Nodes (13): compose(), emit_solid(), frame_of(), lengths(), flag(), reversed_loop(), rotate(), scaled() (+5 more)

### Community 49 - "Fixture Part Writers"
Cohesion: 0.17
Nodes (5): real(), write_assembly(), extrusion(), rational_curve(), Writer

### Community 51 - "C1: cusp test and sweep tests"
Cohesion: 0.07
Nodes (22): Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell, Question for the user: parametric feature history, API-first, or both?, M1 was the closed-form cusp test, 0.6251 um, Decisions made by the user (U1 to U17), Hook C1 and C2: a sweep is a leaf with the move index as its instance; cells record the first move that cut them, C1: cusp test and sweep tests, C2: guaranteed interval culling for tool sweeps (500,000 cutter locations), Expected cusp height 0.6251 um for R = 2 mm and s = 100 um (+14 more)

### Community 52 - "FaceSet::Data"
Cohesion: 0.08
Nodes (25): FaceSetInfo, bound_only, bounds, closed, exact, faces, id, inside_out (+17 more)

### Community 53 - "Surface and Curve Kinds"
Cohesion: 0.11
Nodes (18): CurveKind, BSpline, Circle, Ellipse, Line, Unsupported, is_exact(), SurfaceKind (+10 more)

### Community 54 - "Importer Registry Tests"
Cohesion: 0.20
Nodes (6): Seen, cancelled, finished, started, TestImporter, seen_

### Community 55 - "reader_test.cpp"
Cohesion: 0.10
Nodes (19): P1 criterion 1: exchange-file parsing, P1 criterion 3: geometry within one unit in the last place, P1 criterion 4: units (the mm, inch and metre models agree), P1 criterion 5: topology checks (closed, oriented, genus; damaged models report their defect), P1 criterion 6: assemblies (tree and transforms, both mechanisms), P1 pass criteria (twelve checks), P1 tests by module, near (+11 more)

### Community 56 - "face_set.cpp"
Cohesion: 0.07
Nodes (32): FaceSet, data_, FaceSetQuery, hierarchy, rays_only, box_distance(), by_rays(), edge_sign() (+24 more)

### Community 57 - "harness.h"
Cohesion: 0.12
Nodes (4): Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document, M0 pass criteria: a clean build and passing tests on both presets, an empty benchmark document, the format check, TEST(), TEST()

### Community 58 - "PFace"
Cohesion: 0.09
Nodes (42): Tri, Maybe, No, Yes, cross(), dot(), prepare_torus(), both() (+34 more)

### Community 59 - "Core Unit Tests"
Cohesion: 0.08
Nodes (4): bytes_of(), random_vec(), TEST(), uniform()

### Community 61 - "write_parts"
Cohesion: 0.14
Nodes (7): Shape, single(), Units, write_parts(), single_unbalanced(), unbalance(), unbalanced_diags()

### Community 62 - "Job Progress"
Cohesion: 0.15
Nodes (12): JobProgress, fraction, stage, state, JobState, Cancelled, Failed, Queued (+4 more)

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
Nodes (16): html_text(), index_page(), inspect(), run(), view(), Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census, Step 3: finish the view, The view (fg view): one self-contained offline HTML page per model under out/view (+8 more)

### Community 68 - "View Index Entries"
Cohesion: 0.13
Nodes (14): Viewed, edges, errors, faces, faces_not_exact, file, not_drawn, note (+6 more)

### Community 69 - "Solid"
Cohesion: 0.13
Nodes (15): both(), compare(), only(), Pair, leaf, solid, twin, Solid (+7 more)

### Community 70 - "Expected Part Data"
Cohesion: 0.13
Nodes (15): XPart, angle, curves, edges, faces, length, measured, name (+7 more)

### Community 71 - "Graph"
Cohesion: 0.08
Nodes (15): Graph, next_node_, next_param_, Param, id, name, value, ParamId (+7 more)

### Community 72 - "Part"
Cohesion: 0.29
Nodes (7): Part, check, model, name, source, stated_tolerance, units

### Community 73 - "Expected Shell Data"
Cohesion: 0.14
Nodes (14): XShell, boundary, closed, e, f, faces, genus, id (+6 more)

### Community 74 - "sqr"
Cohesion: 0.32
Nodes (14): down(), sqr(), sqrt(), up(), rad(), box_value(), capsule_value(), cone_value() (+6 more)

### Community 75 - "reference.cpp"
Cohesion: 0.16
Nodes (20): evaluate(), evaluate_with(), field_range(), max_of(), min_of(), neg_of(), offset_of(), run() (+12 more)

### Community 76 - "Job Context"
Cohesion: 0.18
Nodes (5): JobContext, ImportOptions, max_bytes, null_job_context(), NullJobContext

### Community 77 - "TEST"
Cohesion: 0.13
Nodes (5): import_step(), loaded(), load(), placed(), TEST()

### Community 78 - "File Header"
Cohesion: 0.15
Nodes (11): Header, author, authorization, description, implementation_level, name, organization, originating_system (+3 more)

### Community 79 - "Import Job Internals"
Cohesion: 0.18
Nodes (5): ImportJob::Impl, failure, mutex, result, source

### Community 80 - "Expected Geometry Checks"
Cohesion: 0.24
Nodes (11): by_entity(), expect_geometry(), expect_part(), expect_vec(), is_zero(), scale_of(), within_ulp(), XV3 (+3 more)

### Community 81 - "Expected Geometry Data"
Cohesion: 0.25
Nodes (8): XGeo, id, kind, o, params, x, y, z

### Community 82 - "Expected Face Loops"
Cohesion: 0.18
Nodes (12): same_cycle(), XCoEdge, edge, reversed, XFace, id, loops, same (+4 more)

### Community 83 - "Stretch"
Cohesion: 0.11
Nodes (37): Dir2, c, s, Stretch, a, b, d0, d1 (+29 more)

### Community 84 - "Parameter Value Kinds"
Cohesion: 0.17
Nodes (12): ValueKind, Binary, Derived, Enum, Integer, List, Omitted, Other (+4 more)

### Community 85 - "Model Dump Functions"
Cohesion: 0.52
Nodes (6): cstr(), dump_geo(), dump_part(), frame12(), hx(), vec3()

### Community 86 - "Topology Scratch State"
Cohesion: 0.20
Nodes (8): Scratch, first_face, forward, parent, touched_edges, touched_vertices, uses, vertex_seen

### Community 87 - "face_cloud"
Cohesion: 0.17
Nodes (13): chart(), face_cloud(), FaceCloud, cover, points, loop_points(), on_twin_surface(), solid_points() (+5 more)

### Community 88 - "One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which"
Cohesion: 0.33
Nodes (3): P1.5: units and contexts, lower(), si_exponent()

### Community 89 - "Web Stack Licences"
Cohesion: 0.12
Nodes (15): C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH, Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft, TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4), cpp-httplib (MIT, planned for the service in P4), GoogleTest 1.18.0 (BSD-3-Clause, tests only), Mongoose was checked and excluded (GPL version 2 or commercial), nanobind (BSD-3-Clause, planned for the Python bindings in P2), nlohmann/json (MIT, planned for the service and the project file) (+7 more)

### Community 90 - "Interval"
Cohesion: 0.12
Nodes (28): Root, simple, x, abs(), certainly_less(), hull(), Interval, is() (+20 more)

### Community 91 - "fetch_refs.py"
Cohesion: 0.11
Nodes (7): main(), fetch(), main(), read_manifest(), main(), Out, main()

### Community 92 - "TEST"
Cohesion: 0.14
Nodes (15): encloses(), Exact, err_sign, exact_product(), exact_quotient(), rounded, exact_sqrt(), exact_sum() (+7 more)

### Community 93 - "DistanceClass"
Cohesion: 0.14
Nodes (17): bound_at_best(), DistanceClass, complete, inside, lipschitz, outside, DistanceKind, Exact (+9 more)

### Community 95 - "IAffine"
Cohesion: 0.18
Nodes (12): Placement, back, g, identity, stretch, to_local, IAffine, c (+4 more)

### Community 96 - "Diagnostic Record"
Cohesion: 0.22
Nodes (8): Diagnostic, code, effect, entity_id, entity_type, line, message, severity

### Community 97 - "Fuzz Test"
Cohesion: 0.19
Nodes (8): P1 pass criteria results: all twelve pass (184 of 184 tests on each compiler), 10,000 corrupted copies: no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s, P1 criterion 2: damaged input (10,000 randomly corrupted copies, no crash and no hang), Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings, below(), corrupt(), read_file(), TEST()

### Community 98 - "Damage Records"
Cohesion: 0.22
Nodes (7): Damage, code, data, id, line, name, remain

### Community 99 - "Vec3"
Cohesion: 0.12
Nodes (26): dot(), norm(), operator+(), to_local(), Vec3, x, y, z (+18 more)

### Community 100 - "Component"
Cohesion: 0.14
Nodes (13): Component, children, name, part, source, Occurrence, component, name (+5 more)

### Community 101 - "graph.cpp"
Cohesion: 0.10
Nodes (28): Node, args, id, inputs, kind, name, resources, suppressed (+20 more)

### Community 102 - "surface_cloud"
Cohesion: 0.07
Nodes (22): at(), ball(), Case, k, shape, size, cases(), Cloud (+14 more)

### Community 103 - "Dump"
Cohesion: 0.06
Nodes (24): Digest, Sha256, buffer_, bytes_, filled_, state_, Builder, edge_of (+16 more)

### Community 104 - "Expected Edge Data"
Cohesion: 0.25
Nodes (8): XEdge, curve, id, same, t0, t1, v0, v1

### Community 106 - "Expected Solid Data"
Cohesion: 0.29
Nodes (7): XSolid, box_max, box_min, has_box, id, name, shells

### Community 107 - "XDiag"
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

### Community 111 - "NodeId"
Cohesion: 0.14
Nodes (24): cross(), rotate(), any_perpendicular(), changes_sign_near(), collect(), frame_of(), has_kind(), is_primitive() (+16 more)

### Community 112 - "Frame3"
Cohesion: 0.12
Nodes (17): Arc, a, b, frame, t0, t1, compose(), Frame3 (+9 more)

### Community 114 - "TEST"
Cohesion: 0.13
Nodes (5): box(), codes(), has(), sphere(), TEST()

### Community 116 - "Kind"
Cohesion: 0.11
Nodes (19): Kind, Box, Capsule, Complement, Cone, Cylinder, Difference, FaceSet (+11 more)

### Community 117 - "TEST"
Cohesion: 0.11
Nodes (7): Block, block, g, hole, part, block_with_hole(), TEST()

### Community 118 - "Detail"
Cohesion: 0.12
Nodes (17): Detail, closest, distance, field, has_closest, sample, Sample, error_bound (+9 more)

### Community 119 - "norm"
Cohesion: 0.07
Nodes (25): SurfaceGeom, big, frame, k, kind, r, norm(), sqr_norm() (+17 more)

### Community 120 - "EvalOptions"
Cohesion: 0.13
Nodes (13): Certify, Exact, None, Witness, EvalOptions, certify, exact_budget, exact_tolerance_mm (+5 more)

### Community 121 - "SolidCheck"
Cohesion: 0.15
Nodes (12): ModelCheck, extent_max, extent_min, has_extent, measured_tolerance, solids, SolidCheck, edges_by_kind (+4 more)

### Community 122 - "LeafSample"
Cohesion: 0.14
Nodes (13): Instr, a, b, c, op, LeafSample, closest, face (+5 more)

### Community 123 - "FileInfo"
Cohesion: 0.18
Nodes (11): FileInfo, application_protocol, bytes, complete, format, lines, name, originating_system (+3 more)

### Community 124 - "fg/view_page.html"
Cohesion: 0.11
Nodes (12): The page of fg view is embedded in the tool as bytes at build time, The executable fg, from main.cpp, linked to the command library, The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges, The page writes its counts and status into data attributes of the body for checks from outside, Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind, Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends, A link can open the page on one colouring and one picked edge, Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part (+4 more)

### Community 125 - "Shape"
Cohesion: 0.25
Nodes (8): Shape, Box, Capsule, Cone, Cylinder, Plane, Sphere, Torus

### Community 126 - "Loaded"
Cohesion: 0.15
Nodes (12): at(), Loaded, box, cloud, diagnostics, file, model, program (+4 more)

### Community 127 - "CensusEntry"
Cohesion: 0.09
Nodes (22): Not converted: deferred, unsupported and unknown entity types, each with its count, P1 criterion 7: nothing skipped silently (instances = used + ignored + reported), P1.9: census, accounting, diagnostics, Accounting, ignored, instances, reported, used (+14 more)

### Community 128 - "XFile"
Cohesion: 0.15
Nodes (12): XFile, diags, exact_codes, group, instances, name, occurrences, parts (+4 more)

### Community 129 - "Sample"
Cohesion: 0.33
Nodes (5): Sample, closest, face, gradient, value

### Community 130 - "Hand"
Cohesion: 0.33
Nodes (5): Hand, k, p, shape, value

### Community 131 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.40
Nodes (4): Answer, Outcome, Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?, Source Nodes

### Community 132 - "to_json"
Cohesion: 0.22
Nodes (5): append_key(), append_number(), append_string(), peak_memory_bytes(), to_json()

### Community 133 - "compile.cpp"
Cohesion: 0.13
Nodes (16): LeafRange, lower_ok, upper_ok, value, finish_placement(), intersection(), is_primitive(), leaf_eval() (+8 more)

### Community 134 - "Box3"
Cohesion: 0.24
Nodes (9): Box3, hi, lo, inflate(), edge_box(), face_box(), grown(), prepare_sphere() (+1 more)

### Community 135 - "Level"
Cohesion: 0.67
Nodes (3): Level, empty, one_line

### Community 136 - "Benchmark"
Cohesion: 0.21
Nodes (7): Benchmark, body, name, Registry, benchmarks_, run(), version_string()

### Community 137 - "Options"
Cohesion: 0.17
Nodes (12): is_selected(), Options, commit, filter, list, out_path, repetitions, parse_arguments() (+4 more)

### Community 138 - "Op"
Cohesion: 0.17
Nodes (10): Op, Leaf, Max, MaxRange, Min, MinRange, Neg, Offset (+2 more)

### Community 139 - "FaceSet::Data"
Cohesion: 0.06
Nodes (32): FaceSet::Data, boxes, edges, exact, faces, flip, info, nodes (+24 more)

### Community 140 - "TEST"
Cohesion: 0.10
Nodes (18): TEST(), random_case(), random_direction(), random_frame(), random_surface(), between(), query_points(), random_point() (+10 more)

### Community 141 - "FacePoint"
Cohesion: 0.18
Nodes (10): FacePoint, face, normal, on_edge, point, nearest_face(), NearestFace, distance (+2 more)

### Community 142 - "LeafKind"
Cohesion: 0.11
Nodes (19): Leaf, bounds, instance, kind, params, place, resource, source (+11 more)

### Community 143 - "run_benchmarks"
Cohesion: 0.29
Nodes (4): The harness records the compiler and the build type with every run, run_benchmarks(), The bench folder comes before the tests, because the harness has unit tests of its own, Project version 0.0.1, passed to the library as definitions

### Community 144 - "NodeId"
Cohesion: 0.22
Nodes (12): NodeId, v, compile(), box_between(), cylinder_at(), half_space(), moved(), twin_of() (+4 more)

### Community 145 - "string_view"
Cohesion: 0.25
Nodes (5): ParseLimits, max_nesting, NameEq, NameHash, parse_exchange_file()

### Community 146 - "Result"
Cohesion: 0.25
Nodes (8): Result, accuracy, metrics, name, no_accuracy_reason, repetitions, seconds_median, seconds_min

### Community 147 - "CodeCount"
Cohesion: 0.29
Nodes (5): CodeCount, code, kept, total, Diagnostics::by_code()

### Community 148 - "The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn"
Cohesion: 0.29
Nodes (6): Measured on the 37 public files: 9.2% of the edges are B-splines and 1,478 of 7,987 faces (18.5%) are not exact yet, Faces: 46.8% cylinder, 30.3% plane, 11.6% cone, 4.6% torus, 3.9% sphere, 2.9% B-spline. Edges: 50.9% line, 38.7% circle, 9.2% B-spline, 1,478 faces (18.5%) are not exact yet: on a B-spline surface or bounded by a B-spline edge, The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn, One reader fault was found on the real files and fixed: a saved view was read as an assembly placement, Views of the public files: 6 loaded fully, 30 partly, 1 has no solid (tessellated geometry only)

### Community 149 - "Foot"
Cohesion: 0.33
Nodes (6): Foot, apex, distance, normal, point, side

### Community 151 - "Nearest"
Cohesion: 0.40
Nodes (4): Nearest, distance, point, where

### Community 152 - "Sweep"
Cohesion: 0.40
Nodes (5): Sweep, Full, Half, Major, Minor

### Community 153 - "BuildInfo"
Cohesion: 0.50
Nodes (4): BuildInfo, build_type, compiler, library_version

### Community 154 - "Units"
Cohesion: 0.33
Nodes (6): Units, angle_name, angle_to_rad, length_name, length_to_mm, stated

### Community 156 - "Tally"
Cohesion: 0.33
Nodes (6): Tally, certified, failures, points, twin_certified, widest

## Knowledge Gaps
- **1016 isolated node(s):** `faces`, `exact`, `bound_only`, `unbounded`, `closed` (+1011 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1510 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **11 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Reader` connect `Reader Core` to `STEP Attribute Names`, `Exchange-File Records`, `Product Readiness and Identity`, `Core Headers and Tests`, `reader.cpp`, `The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn`, `Assembly Representation Mapping`, `Inspect Report Writer`, `Reader::loose_solids`, `Assembly Reader`, `Geometry Reader`, `Diagnostics Counts`, `express_attrs.py`, `Schema`, `reader_test.cpp`, `Part`, `Job Context`, `Census State`, `Units Context`, `Placement Result`?**
  _High betweenness centrality (0.137) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Reader` (e.g. with `R3: a saved view (draughting model) places nothing` and `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields`) actually correct?**
  _`Reader` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `faces`, `exact`, `bound_only` to the rest of the system?**
  _1016 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.06606606606606606 - nodes in this community are weakly interconnected._
- **Why does `Vec3` connect `Vec3` to `Sample`, `Hand`, `compile.cpp`, `Box3`, `Python Tools and Fixtures`, `FaceSet::Data`, `TEST`, `FacePoint`, `B-rep Topology Types`, `NodeId`, `Inspect Report Writer`, `Spline and Edge Tests`, `Extent`, `primitive.cpp`, `Program`, `Geometry Reader`, `Edge Tessellation`, `FaceSet::Data`, `face_set.cpp`, `Core Unit Tests`, `B-spline Forms`, `Solid`, `reference.cpp`, `TEST`, `Expected Geometry Checks`, `Stretch`, `face_cloud`, `Interval`, `model.h`, `surface_cloud`, `Dump`, `NodeId`, `Frame3`, `Detail`, `norm`, `SolidCheck`, `LeafSample`, `Loaded`?**
  _High betweenness centrality (0.091) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Parser` (e.g. with `Process P7: the exchange-file syntax follows a publicly hosted committee draft of the format's third edition` and `Layer 1: the exchange file (ISO 10303-21) read into a table of instances`) actually correct?**
  _`Parser` has 3 INFERRED edges - model-reasoned connections that need verification._
- **Should `STEP Attribute Names` be split into smaller, more focused modules?**
  _Cohesion score 0.023529411764705882 - nodes in this community are weakly interconnected._
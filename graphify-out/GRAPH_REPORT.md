# Graph Report - fieldgeom  (2026-12-05)

## Corpus Check
- 170 files · ~264,684 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 52 file(s) not represented in the graph (top: .stp 42, .cmake 5, (none) 4)
- WARNING: 52 of 248 files seen (21%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 3847 nodes · 9435 edges · 171 communities (159 shown, 12 thin omitted)
- Extraction: 88% EXTRACTED · 12% INFERRED · 0% AMBIGUOUS · INFERRED: 1118 edges (avg confidence: 0.87)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `002511fa`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Parser
- STEP Attribute Names
- What the reading changed, and what each source contributed (section 15)
- Explainer Pages
- Exchange-File Records
- Obtained: 53 documents, sorted by first author, each title linked to where it can be read
- Reader Core
- Reference documents and reading rules (brief section 11)
- Python Tools and Fixtures
- JSON Writer
- docs/OPEN_QUESTIONS.md
- Context
- Brief, Phases and Plan
- harness.cpp
- Product Readiness and Identity
- B-rep Topology Types
- TEST
- Core Headers and Tests
- reader.cpp
- Builder
- Fixture Solid Builders
- Fixture Generator Geometry
- Assembly Representation Mapping
- Engine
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
- ApiVersion
- Diagnostics Counts
- express_attrs.py
- Edge Tessellation
- Schema
- part21.cpp
- Byte Sources
- Fixture Shell Emission
- Fixture Part Writers
- P2: B-rep to field, CPU float64 reference
- FaceSetInfo
- Surface and Curve Kinds
- Importer Registry Tests
- TEST
- face_set.cpp
- TEST
- PFace
- Core Unit Tests
- write_parts
- Job::Core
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
- P1: STEP reader (own, read-only)
- Expected Geometry Checks
- Expected Geometry Data
- Expected Face Loops
- Stretch
- Parameter Value Kinds
- Ring
- Topology Scratch State
- face_cloud
- One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which
- Web Stack Licences
- Interval
- fetch_refs.py
- TEST
- DistanceClass
- reader_test.cpp
- IAffine
- Diagnostic Record
- Fuzz Test
- Damage Records
- Vec3
- FileInfo
- graph.cpp
- surface_cloud
- Sha256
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
- Closest
- TEST
- EvalJob::Impl
- Dump
- LeafSample
- probe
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
- engine.cpp
- LeafKind
- run_benchmarks
- NodeId
- string_view
- RefPart
- TEST
- view_slices.cpp
- Foot
- SurfaceGeom
- Nearest
- Stretch
- express_attrs.py
- Builder
- Tally
- cstdio
- SliceRequest
- random_part
- Slices
- FaceSetSample
- Node
- Edge
- PEdge
- first
- SignBy
- FaceSet::build
- R5: bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed
- PVertex
- KnownPoint

## God Nodes (most connected - your core abstractions)
1. `Reader` - 170 edges
2. `Vec3` - 128 edges
3. `Attrs` - 87 edges
4. `IVec3` - 75 edges
5. `Parser` - 74 edges
6. `Interval` - 69 edges
7. `Graph` - 63 edges
8. `JsonWriter` - 60 edges
9. `Obtained: 53 documents, sorted by first author, each title linked to where it can be read` - 54 edges
10. `ImportResult` - 53 edges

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

## Communities (171 total, 12 thin omitted)

### Community 0 - "Parser"
Cohesion: 0.07
Nodes (23): Layer 1: the exchange file (ISO 10303-21) read into a table of instances, is_ignored(), Parser, begin_, end_, eof_, error_, error_line_ (+15 more)

### Community 1 - "STEP Attribute Names"
Cohesion: 0.02
Nodes (85): Attrs, axis, basis_curve, bound, bound_orientation, cfs_faces, circle_radius, closed_shell_element (+77 more)

### Community 2 - "What the reading changed, and what each source contributed (section 15)"
Cohesion: 0.06
Nodes (40): Closest point on an edge curve: line and circle in closed form, ellipse by an interval-isolated quartic, Distance to one trimmed face: the interior term (foot points) and the boundary term (edges), Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box, Closed-form foot points on plane, sphere, cylinder, cone and torus, Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992, Checks at import: every edge used twice, Euler characteristic, outward normals, In-trim test: is a surface point inside the face? Three-valued, decided along the surface's coordinate curves, Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell (+32 more)

### Community 3 - "Explainer Pages"
Cohesion: 0.08
Nodes (28): Node kinds: primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep, Caution: any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for, Each page sits in an iframe whose height follows a message (fgH) posted through shim.js, Part one: B-rep versus field (w01 to w05), Part three: fields through the whole stack (w11), Part two: CPU versus GPU (w06 to w10), Eleven explainer pages, one line each on what it shows, Served by GitHub Pages from docs/ on main (docs/.nojekyll) (+20 more)

### Community 4 - "Exchange-File Records"
Cohesion: 0.07
Nodes (33): ExchangeFile, cancelled, complete, data_sections, header, header_records, id_index, instances (+25 more)

### Community 5 - "Obtained: 53 documents, sorted by first author, each title linked to where it can be read"
Cohesion: 0.08
Nodes (51): Certify::Exact: a failed check escalates to a branch-and-bound closest-point search, Inverted trajectory: the swept field is the smallest tool distance over the motion, Spatial cache (section 7): the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU, Stock = base minus the union of sweeps: exact inside, lower bound outside, Stock update and provenance (Phase 2): first_cut_move is recorded at insertion time, Subdivision: a cell is split when its pruned program has too many leaves; the hierarchy is wide and shallow, Sweep methods: LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4, Sweeps (section 8, Phase 2): ToolProfile, Motion and SweepMethod behind an interface (+43 more)

### Community 6 - "Reader Core"
Cohesion: 0.04
Nodes (28): Reader, built_as_, built_stamp_, cancelled_, component_group_, component_of_product_, contexts_, ctx_ (+20 more)

### Community 7 - "Reference documents and reading rules (brief section 11)"
Cohesion: 0.07
Nodes (45): Composition rules for distance classes: union, intersection, difference, offset, sweep, Distance classes (section 3.2): EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound, Mass properties as enclosures computed from ranges, Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle, Ranges (section 6.3): the leaf's own range intersected with the centre value plus or minus the rate bound, Question for the user: parametric feature history, API-first, or both?, C2: no STEP export in the product; a design leaves only as a mesh, a drawing or a toolpath, D3: the review of libfive and nTop is still owed before M7 (+37 more)

### Community 8 - "Python Tools and Fixtures"
Cohesion: 0.11
Nodes (6): model_names(), read_file(), read_model(), TEST(), TEST_P(), update_wanted()

### Community 9 - "JSON Writer"
Cohesion: 0.08
Nodes (23): JsonWriter, after_key_, levels_, out_, append_string(), json_string(), JsonWriter::before_value(), JsonWriter::begin_array() (+15 more)

### Community 10 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.05
Nodes (42): Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only, Transforms are folded into leaves, so evaluation never walks a transform stack, Deliberately left open (section 16), MinRange and MaxRange take a contiguous run of leaves (assembly occurrences, stock moves), From graph to program (section 5): compile gives an immutable program of leaves and a tape, Not given yet: a stable face name across re-imports, and names for the pieces of a split face, P4 as drafted: orbit view of GPU meshes, sections, click-to-probe, error-bound heat map, deviation against an uploaded STL, a runbook, Ask the user for three real files: prismatic, with fillets and chamfers, with freeform surfaces (+34 more)

### Community 11 - "Context"
Cohesion: 0.11
Nodes (16): Accuracy, bound_mm, error_mm, Context, Metric, name, unit, value (+8 more)

### Community 12 - "Brief, Phases and Plan"
Cohesion: 0.07
Nodes (30): Kill criterion after M3: stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, Milestones M0 to M7, Version 1: a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7, Reading list in priority A (read fully) and B (skim), Step-first draft: Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it, Reading split by phase: Phase 1 papers read now, the rest when their phase begins, Plan: Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5), How to build: tools/build.ps1 (default and clang-cl presets, -Bench, -Format, -Clean) (+22 more)

### Community 13 - "harness.cpp"
Cohesion: 0.11
Nodes (6): Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document, M0 pass criteria: a clean build and passing tests on both presets, an empty benchmark document, the format check, Version, major_version, minor_version, patch_version

### Community 14 - "Product Readiness and Identity"
Cohesion: 0.06
Nodes (34): Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins), Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId, Engine API (section 12): what product-ready from day one means in code, Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status, Field graph (section 3): nodes, parameters and ids, Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core, Client service (fg_service executable, P4): HTTP and event stream over the facade, Client web (TypeScript browser UI, P4): uses the service protocol only (+26 more)

### Community 15 - "B-rep Topology Types"
Cohesion: 0.07
Nodes (30): CoEdge, edge, reversed, Face, complete, loops, name, same_sense (+22 more)

### Community 16 - "TEST"
Cohesion: 0.09
Nodes (6): full_tier(), solid_points(), expect_honest(), half_width(), magnitude(), TEST()

### Community 18 - "reader.cpp"
Cohesion: 0.12
Nodes (22): Reader::rep_has_item(), Inst, read(), Reader::diag(), Reader::enum_text(), Reader::follow(), Reader::follow_item(), Reader::follow_optional() (+14 more)

### Community 19 - "Builder"
Cohesion: 0.05
Nodes (37): PatchInfo, face, has_face, known, part, path, root, solid (+29 more)

### Community 20 - "Fixture Solid Builders"
Cohesion: 0.21
Nodes (15): box_solid(), bracket_solid(), cone_apex_solid(), cone_bare_apex_solid(), cut_cylinder_solid(), cylinder_solid(), frustum_solid(), Geo (+7 more)

### Community 21 - "Fixture Generator Geometry"
Cohesion: 0.18
Nodes (20): add(), box_void_solid(), check_solid(), cross(), curve_param(), curve_point(), curve_tangent(), div() (+12 more)

### Community 22 - "Assembly Representation Mapping"
Cohesion: 0.06
Nodes (28): Reader::resolve_mapped(), built_, Group, component, part, products, reps, usage_only (+20 more)

### Community 23 - "Engine"
Cohesion: 0.11
Nodes (18): P1.10: engine facade, importer registry, import as a job, Engine, config_, EngineConfig, threads, ImportJob, LoadJob, ImportOptions (+10 more)

### Community 24 - "Inspect Report Writer"
Cohesion: 0.10
Nodes (32): ModelExtent, chord_tolerance, complete, placed_parts, solids, tight, total, to_string() (+24 more)

### Community 26 - "CAM, CMM and Queries"
Cohesion: 0.10
Nodes (31): Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact, Machine models: a chain of axes with solids that are fields; collision is query::clearance, Post-processors: one per target controller behind one interface; the G-code reader is the inverse, Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties, Controller-neutral toolpath format: moves with the tool axis as a direction; arcs stay arcs, C4: the Mazak machine: control options and sample programs are needed for Q3, Hook C3: the toolpath format keeps arcs and the tool axis; stock is a field node; a setup has a frame, Hook C4: a strategy is a function registered by name that returns a toolpath (+23 more)

### Community 27 - ".lower"
Cohesion: 0.18
Nodes (12): Resources, Context, identity, path, scale, to_local, describe(), Lowering (+4 more)

### Community 28 - "ShellCheck"
Cohesion: 0.08
Nodes (25): ModelCheck, extent_max, extent_min, has_extent, measured_tolerance, solids, ShellCheck, boundary_edges (+17 more)

### Community 29 - "Assembly Reader"
Cohesion: 0.13
Nodes (13): inverse(), pair_key(), Reader::add_occurrence(), Reader::adopt(), Reader::build_part(), Reader::component_for_group(), Reader::component_for_product(), Reader::loose_solids() (+5 more)

### Community 30 - "SourceRef"
Cohesion: 0.07
Nodes (30): Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model, P1 goal: read a STEP file into neutral B-rep data, check it, and say exactly what is in it, Curve, frame, kind, params, source, spline (+22 more)

### Community 31 - "Spline and Edge Tests"
Cohesion: 0.08
Nodes (4): by_definition(), high(), low(), TEST()

### Community 32 - "CLI Tests"
Cohesion: 0.06
Nodes (18): count(), data(), fresh_folder(), json_number(), load(), Loaded, engine, scene (+10 more)

### Community 33 - "P1: STEP reader (own, read-only)"
Cohesion: 0.08
Nodes (24): What a result from a face set promises: certified, with rounding, in-trim and tolerance terms, Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token, Floating point (section 6.4): float64, no fast-math, outward rounding with nextafter, degenerate intervals, GPU bricks and local frames (P3): data is re-expressed relative to the brick origin in float64, then rounded to FP32, Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU, Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash, Pipeline: importers, project, graph, compile to a program (flat tape), evaluator, spatial cache, queries, The fourteen positions that needed approval (+16 more)

### Community 34 - "Extent"
Cohesion: 0.13
Nodes (14): Extent, edges_not_measured, faces_beyond_edges, max, min, valid, Reach, arcs (+6 more)

### Community 35 - "primitive.cpp"
Cohesion: 0.13
Nodes (31): clamp(), direction(), Params, bounds(), box_foot(), capsule_foot(), check(), cone_foot() (+23 more)

### Community 36 - "Program"
Cohesion: 0.09
Nodes (18): Compiled, diagnostics, program, FaceSet, InstanceInfo, path, Program, bounds (+10 more)

### Community 37 - "Diagnostics Test Helpers"
Cohesion: 0.17
Nodes (9): codes(), dump(), many_instances(), RecordingJob, cancel_after_, fractions, polls_, stages (+1 more)

### Community 38 - "Geometry Reader"
Cohesion: 0.16
Nodes (20): P1.6: geometry and topology into brep::Model, Reader::not_a_representation(), Reader::placement_frame(), Reader::resolve_usage(), Reader::scan_items(), Reader::curve(), Reader::direction3(), Reader::frame() (+12 more)

### Community 39 - "View Page Builder"
Cohesion: 0.10
Nodes (20): html_text(), matrix(), Placeholders for the title, the report and the model that fg view fills in, view_model_json(), view_page(), ViewStats, chord_tolerance, edges (+12 more)

### Community 40 - "ByteSource"
Cohesion: 0.10
Nodes (11): Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult, STL is the second importer (P4): a triangle mesh is a face set of planar faces, ImporterRegistry, importers_, Importer, ByteSource, ImporterRegistry::add(), ImporterRegistry::find() (+3 more)

### Community 41 - "ApiVersion"
Cohesion: 0.33
Nodes (4): ApiVersion, major, minor, patch

### Community 42 - "Diagnostics Counts"
Cohesion: 0.11
Nodes (12): Diagnostics, CodeCount, code, kept, total, Counts, kept, total (+4 more)

### Community 43 - "express_attrs.py"
Cohesion: 0.12
Nodes (11): Process decisions (P1 to P9), D1: the text of the ISO STEP standards was not obtained; what could not be verified, Measured on the 37 public files: 9.2% of the edges are B-splines and 1,478 of 7,987 faces (18.5%) are not exact yet, Legal and licensing rules (brief section 7), Faces: 46.8% cylinder, 30.3% plane, 11.6% cone, 4.6% torus, 3.9% sphere, 2.9% B-spline. Edges: 50.9% line, 38.7% circle, 9.2% B-spline, 1,478 faces (18.5%) are not exact yet: on a B-spline surface or bounded by a B-spline edge, The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn, Sources for the format: public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files (+3 more)

### Community 44 - "Edge Tessellation"
Cohesion: 0.22
Nodes (21): BSplineCurve, degree, knots, points, weights, cut(), distance_to_chord(), edge_polyline() (+13 more)

### Community 45 - "Schema"
Cohesion: 0.06
Nodes (34): Attrs::Attrs(), Schema::get(), Ent, None, role, EntityInfo, ancestors, attrs (+26 more)

### Community 46 - "part21.cpp"
Cohesion: 0.29
Nodes (7): ExchangeFile::find(), hex_value(), is_digit(), is_letter(), is_lower(), is_upper(), to_upper()

### Community 47 - "Byte Sources"
Cohesion: 0.14
Nodes (6): FileSource, file_, MemorySource, bytes_, FileSource::read_at(), MemorySource::read_at()

### Community 48 - "Fixture Shell Emission"
Cohesion: 0.12
Nodes (19): compose(), cstr(), dump_geo(), dump_part(), emit_solid(), lengths(), flag(), frame12() (+11 more)

### Community 49 - "Fixture Part Writers"
Cohesion: 0.20
Nodes (4): real(), extrusion(), rational_curve(), Writer

### Community 51 - "P2: B-rep to field, CPU float64 reference"
Cohesion: 0.05
Nodes (40): What the tests must show before the face set is relied on (section 4.11), Face table of an imported solid: STEP entity id, name, surface kind and geometric signature, M1 was the closed-form cusp test, 0.6251 um, fg probe (planned): distance, sign, face and instance id, bound and status at a point, Slimmed P2: criteria 1 to 18 and 22, no Python bindings, Step 2: P2 slimmed, with slices (fg probe), Hook M4: motion is expressed as tool poses over time, independent of any machine, Hook M6: accessibility is a query with a bound, not a voxel map (+32 more)

### Community 52 - "FaceSetInfo"
Cohesion: 0.18
Nodes (11): FaceSetInfo, bound_only, bounds, closed, exact, faces, id, inside_out (+3 more)

### Community 53 - "Surface and Curve Kinds"
Cohesion: 0.11
Nodes (18): CurveKind, BSpline, Circle, Ellipse, Line, Unsupported, is_exact(), SurfaceKind (+10 more)

### Community 54 - "Importer Registry Tests"
Cohesion: 0.20
Nodes (6): Seen, cancelled, finished, started, TestImporter, seen_

### Community 55 - "TEST"
Cohesion: 0.19
Nodes (6): near, import(), read_file(), spline_surface(), TEST(), with_spline_surface()

### Community 56 - "face_set.cpp"
Cohesion: 0.07
Nodes (32): FaceSet, data_, FaceSetQuery, hierarchy, rays_only, box_distance(), by_rays(), edge_sign() (+24 more)

### Community 58 - "PFace"
Cohesion: 0.09
Nodes (40): Tri, Maybe, No, Yes, cross(), dot(), both(), PFace (+32 more)

### Community 59 - "Core Unit Tests"
Cohesion: 0.08
Nodes (4): bytes_of(), random_vec(), TEST(), uniform()

### Community 61 - "write_parts"
Cohesion: 0.13
Nodes (8): Shape, single(), Units, write_assembly(), write_parts(), single_unbalanced(), unbalance(), unbalanced_diags()

### Community 62 - "Job::Core"
Cohesion: 0.06
Nodes (23): Job, core_, JobProgress, fraction, stage, state, JobState, Cancelled (+15 more)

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
Cohesion: 0.08
Nodes (4): data(), report_of(), some_points(), TEST()

### Community 67 - "Step 1 Commands and Report"
Cohesion: 0.32
Nodes (8): html_text(), index_page(), inspect(), run(), view(), Largest file (5.83 MB): fg inspect --json takes 129 ms and 24.1 MB of peak memory, What exists after P1: the reader, fg inspect, fg view, the engine facade, Step 1 done: fg inspect, fg view and the engine API

### Community 68 - "View Index Entries"
Cohesion: 0.13
Nodes (14): Viewed, edges, errors, faces, faces_not_exact, file, not_drawn, note (+6 more)

### Community 69 - "Solid"
Cohesion: 0.07
Nodes (20): to_string(), both(), compare(), load(), only(), Pair, leaf, solid (+12 more)

### Community 70 - "Expected Part Data"
Cohesion: 0.13
Nodes (15): XPart, angle, curves, edges, faces, length, measured, name (+7 more)

### Community 71 - "Graph"
Cohesion: 0.09
Nodes (18): Graph, next_node_, next_param_, Node, args, id, inputs, kind (+10 more)

### Community 72 - "Part"
Cohesion: 0.15
Nodes (13): Part, check, model, name, source, stated_tolerance, units, Units (+5 more)

### Community 73 - "Expected Shell Data"
Cohesion: 0.14
Nodes (14): XShell, boundary, closed, e, f, faces, genus, id (+6 more)

### Community 74 - "sqr"
Cohesion: 0.25
Nodes (16): down(), operator-(), product(), sqr(), sqrt(), up(), rad(), box_value() (+8 more)

### Community 75 - "reference.cpp"
Cohesion: 0.12
Nodes (25): Detail, closest, distance, field, has_closest, sample, evaluate(), evaluate_with() (+17 more)

### Community 76 - "Job Context"
Cohesion: 0.15
Nodes (7): Hook P1 and P2: engine facade, job context and command log exist from the first import; the project file has a schema version, JobContext, Share, from_, to_, null_job_context(), NullJobContext

### Community 77 - "TEST"
Cohesion: 0.11
Nodes (7): names(), scene_of(), ScenePtr, TEST(), tower(), import_step(), loaded()

### Community 78 - "File Header"
Cohesion: 0.15
Nodes (11): Header, author, authorization, description, implementation_level, name, organization, originating_system (+3 more)

### Community 79 - "P1: STEP reader (own, read-only)"
Cohesion: 0.14
Nodes (29): Layers and modules (kernel, import, product, client) and their dependency order, Module api (fg::api): engine facade, job system, importer and exporter registry, Client bindings (Python fieldgeom, P2): nanobind wrappers over the facade, Module brep (fg::brep): neutral B-rep data, topology validation, the face-set kernel, Module cache (fg::cache): spatial index interface and implementations, Client cli (fg executable, P1), Module compile (fg::compile): lowering a graph to a program (tape), Module core (fg): vectors, transforms, Interval, ids, diagnostics, job context (+21 more)

### Community 80 - "Expected Geometry Checks"
Cohesion: 0.31
Nodes (10): expect_geometry(), expect_part(), expect_vec(), is_zero(), scale_of(), within_ulp(), XV3, x (+2 more)

### Community 81 - "Expected Geometry Data"
Cohesion: 0.15
Nodes (12): XGeo, id, kind, o, params, x, y, z (+4 more)

### Community 82 - "Expected Face Loops"
Cohesion: 0.16
Nodes (13): by_entity(), same_cycle(), XCoEdge, edge, reversed, XFace, id, loops (+5 more)

### Community 83 - "Stretch"
Cohesion: 0.19
Nodes (29): hull(), inflate(), IVec3, x, y, z, norm(), aim() (+21 more)

### Community 84 - "Parameter Value Kinds"
Cohesion: 0.17
Nodes (12): ValueKind, Binary, Derived, Enum, Integer, List, Omitted, Other (+4 more)

### Community 85 - "Ring"
Cohesion: 0.09
Nodes (22): all_diagnostics(), Box, a, b, curve, text, circle(), count_at() (+14 more)

### Community 86 - "Topology Scratch State"
Cohesion: 0.14
Nodes (10): ResourceId, hash, Scratch, first_face, forward, parent, touched_edges, touched_vertices (+2 more)

### Community 87 - "face_cloud"
Cohesion: 0.10
Nodes (22): chart(), face_cloud(), FaceCloud, cover, points, FacePoint, face, normal (+14 more)

### Community 88 - "One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which"
Cohesion: 0.25
Nodes (4): Reader::product_name(), lower(), Reader::unit_factor(), si_exponent()

### Community 89 - "Web Stack Licences"
Cohesion: 0.09
Nodes (19): C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH, Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft, TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4), cpp-httplib (MIT, planned for the service in P4), GoogleTest 1.18.0 (BSD-3-Clause, tests only), Mongoose was checked and excluded (GPL version 2 or commercial), nanobind (BSD-3-Clause, planned for the Python bindings in P2), nlohmann/json (MIT, planned for the service and the project file) (+11 more)

### Community 90 - "Interval"
Cohesion: 0.12
Nodes (29): Root, simple, x, abs(), certainly_less(), hull(), Interval, is() (+21 more)

### Community 91 - "fetch_refs.py"
Cohesion: 0.11
Nodes (7): main(), fetch(), main(), read_manifest(), main(), Out, main()

### Community 92 - "TEST"
Cohesion: 0.14
Nodes (15): encloses(), Exact, err_sign, exact_product(), exact_quotient(), rounded, exact_sqrt(), exact_sum() (+7 more)

### Community 93 - "DistanceClass"
Cohesion: 0.15
Nodes (16): bound_at_best(), DistanceClass, complete, inside, lipschitz, outside, DistanceKind, Exact (+8 more)

### Community 94 - "reader_test.cpp"
Cohesion: 0.14
Nodes (15): P1 pass criteria results: all twelve pass (184 of 184 tests on each compiler), 10,000 corrupted copies: no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s, P1 criterion 1: exchange-file parsing, P1 criterion 2: damaged input (10,000 randomly corrupted copies, no crash and no hang), P1 criterion 3: geometry within one unit in the last place, P1 criterion 4: units (the mm, inch and metre models agree), P1 criterion 5: topology checks (closed, oriented, genus; damaged models report their defect), P1 criterion 6: assemblies (tree and transforms, both mechanisms) (+7 more)

### Community 95 - "IAffine"
Cohesion: 0.16
Nodes (12): Placement, back, g, identity, stretch, to_local, IAffine, c (+4 more)

### Community 96 - "Diagnostic Record"
Cohesion: 0.22
Nodes (8): Diagnostic, code, effect, entity_id, entity_type, line, message, severity

### Community 97 - "Fuzz Test"
Cohesion: 0.28
Nodes (4): below(), corrupt(), read_file(), TEST()

### Community 98 - "Damage Records"
Cohesion: 0.22
Nodes (7): Damage, code, data, id, line, name, remain

### Community 99 - "Vec3"
Cohesion: 0.15
Nodes (25): cross(), dot(), is_finite(), norm(), operator+(), Vec3, x, y (+17 more)

### Community 100 - "FileInfo"
Cohesion: 0.05
Nodes (41): Transform, Assembly, components, roots, Component, children, name, part (+33 more)

### Community 101 - "graph.cpp"
Cohesion: 0.13
Nodes (19): ParamId, v, check_node(), describe(), error(), Graph::active_inputs(), Graph::add_param(), Graph::find_param() (+11 more)

### Community 102 - "surface_cloud"
Cohesion: 0.13
Nodes (21): at(), ball(), Case, k, shape, size, cases(), Cloud (+13 more)

### Community 103 - "Sha256"
Cohesion: 0.11
Nodes (11): Digest, Sha256, buffer_, bytes_, filled_, state_, sha256(), Sha256::block() (+3 more)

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
Cohesion: 0.16
Nodes (21): changes_sign_near(), collect(), frame_of(), has_kind(), is_primitive(), kernel_sizes(), nearest(), Placed (+13 more)

### Community 112 - "Frame3"
Cohesion: 0.14
Nodes (16): Arc, a, b, frame, t0, t1, compose(), Frame3 (+8 more)

### Community 114 - "TEST"
Cohesion: 0.14
Nodes (7): box(), codes(), has(), kinds(), sides(), sphere(), TEST()

### Community 116 - "Kind"
Cohesion: 0.11
Nodes (19): Kind, Box, Capsule, Complement, Cone, Cylinder, Difference, FaceSet (+11 more)

### Community 117 - "TEST"
Cohesion: 0.11
Nodes (7): Block, block, g, hole, part, block_with_hole(), TEST()

### Community 118 - "Closest"
Cohesion: 0.08
Nodes (24): PatchId, face, instance, node, Sample, error_bound, gradient, patch (+16 more)

### Community 119 - "TEST"
Cohesion: 0.12
Nodes (12): make_stretch(), poly(), random_case(), random_direction(), random_frame(), random_surface(), sweep_of(), TEST() (+4 more)

### Community 120 - "EvalJob::Impl"
Cohesion: 0.07
Nodes (26): EvalJob, Certify, Exact, None, Witness, EvalOptions, certify, exact_budget (+18 more)

### Community 121 - "Dump"
Cohesion: 0.25
Nodes (7): Dump, bytes_, edge_numbers_, hash_, next_edge_, next_vertex_, vertex_numbers_

### Community 122 - "LeafSample"
Cohesion: 0.14
Nodes (13): Instr, a, b, c, op, LeafSample, closest, face (+5 more)

### Community 123 - "probe"
Cohesion: 0.17
Nodes (15): name(), Named, face, info, occurrence, part, surface, number() (+7 more)

### Community 124 - "fg/view_page.html"
Cohesion: 0.10
Nodes (14): The page of fg view is embedded in the tool as bytes at build time, The page writes its counts and status into data attributes of the body for checks from outside, Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind, Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends, A link can open the page on one colouring and one picked edge, Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part, Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census, WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection (+6 more)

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
Cohesion: 0.12
Nodes (15): expect_accounting(), expect_assembly(), expect_diagnostics(), expected_files(), file_label(), GeneratedFile, TEST_P(), XFile (+7 more)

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
Cohesion: 0.17
Nodes (9): append_key(), append_number(), append_string(), BuildInfo, build_type, compiler, library_version, peak_memory_bytes() (+1 more)

### Community 133 - "compile.cpp"
Cohesion: 0.13
Nodes (15): LeafRange, lower_ok, upper_ok, value, finish_placement(), is_primitive(), leaf_eval(), leaf_range() (+7 more)

### Community 134 - "Box3"
Cohesion: 0.27
Nodes (7): Box3, hi, lo, edge_box(), face_box(), grown(), intersection()

### Community 135 - "Level"
Cohesion: 0.67
Nodes (3): Level, empty, one_line

### Community 136 - "Benchmark"
Cohesion: 0.31
Nodes (8): Benchmark, body, name, is_selected(), Registry, benchmarks_, run(), run_benchmarks()

### Community 137 - "Options"
Cohesion: 0.18
Nodes (11): Options, commit, filter, list, out_path, repetitions, parse_arguments(), ParseOutcome (+3 more)

### Community 138 - "Op"
Cohesion: 0.17
Nodes (10): Op, Leaf, Max, MaxRange, Min, MinRange, Neg, Offset (+2 more)

### Community 139 - "FaceSet::Data"
Cohesion: 0.14
Nodes (13): FaceSet::Data, boxes, edges, exact, faces, flip, info, nodes (+5 more)

### Community 140 - "TEST"
Cohesion: 0.12
Nodes (4): Scalar, Graph::add(), Graph::value(), TEST()

### Community 142 - "LeafKind"
Cohesion: 0.11
Nodes (19): Leaf, bounds, instance, kind, params, place, resource, source (+11 more)

### Community 143 - "run_benchmarks"
Cohesion: 0.24
Nodes (4): The harness records the compiler and the build type with every run, The bench folder comes before the tests, because the harness has unit tests of its own, Project version 0.0.1, passed to the library as definitions, version_string()

### Community 144 - "NodeId"
Cohesion: 0.33
Nodes (10): NodeId, v, compile(), part_twin(), box_between(), cylinder_at(), half_space(), moved() (+2 more)

### Community 145 - "string_view"
Cohesion: 0.25
Nodes (5): ParseLimits, max_nesting, NameEq, NameHash, parse_exchange_file()

### Community 146 - "RefPart"
Cohesion: 0.15
Nodes (13): assembly_points(), box_of(), reference(), RefPart, part, path, program, Truth (+5 more)

### Community 148 - "view_slices.cpp"
Cohesion: 0.30
Nodes (8): base64(), evaluate_slices(), plan_slices(), put(), put_f32_up(), put_f64(), vector(), view_slices_json()

### Community 149 - "Foot"
Cohesion: 0.33
Nodes (6): Foot, apex, distance, normal, point, side

### Community 150 - "SurfaceGeom"
Cohesion: 0.16
Nodes (10): SurfaceGeom, big, frame, k, kind, r, prepare(), cone_distance() (+2 more)

### Community 151 - "Nearest"
Cohesion: 0.40
Nodes (4): Nearest, distance, point, where

### Community 152 - "Stretch"
Cohesion: 0.07
Nodes (31): Dir2, c, s, Stretch, a, b, d0, d1 (+23 more)

### Community 153 - "express_attrs.py"
Cohesion: 0.26
Nodes (9): cmd_check(), table_full(), cmd_show(), describe(), Entity, full_order(), main(), parse_schema() (+1 more)

### Community 154 - "Builder"
Cohesion: 0.27
Nodes (5): Builder, edge_of, edge_ok, vertex_bad, ref()

### Community 156 - "Tally"
Cohesion: 0.33
Nodes (6): Tally, certified, failures, points, twin_certified, widest

### Community 157 - "cstdio"
Cohesion: 0.17
Nodes (3): The executable fg, from main.cpp, linked to the command library, FileSource::FileSource(), MemorySource::MemorySource()

### Community 158 - "SliceRequest"
Cohesion: 0.18
Nodes (9): SliceRequest, height, nx, ny, plane, width, probe(), slice() (+1 more)

### Community 159 - "random_part"
Cohesion: 0.21
Nodes (12): random_frame(), random_part(), random_scene(), random_tree(), Scene, graph, root, SceneOptions (+4 more)

### Community 160 - "Slices"
Cohesion: 0.20
Nodes (8): Slices, Slice, at, axis, request, samples, list, note

### Community 161 - "FaceSetSample"
Cohesion: 0.20
Nodes (9): FaceSetSample, closest, face, gradient, has_closest, lower_ok, sign_by, upper_ok (+1 more)

### Community 162 - "Node"
Cohesion: 0.22
Nodes (8): Node, box, child, count, first, TrimUse, along, edge

### Community 163 - "Edge"
Cohesion: 0.25
Nodes (8): Edge, curve, same_sense, source, t0, t1, v0, v1

### Community 164 - "PEdge"
Cohesion: 0.25
Nodes (7): PEdge, face, seam, st, uses, v0, v1

### Community 165 - "first"
Cohesion: 0.29
Nodes (5): first(), parse(), Parsed, diags, file

### Community 166 - "SignBy"
Cohesion: 0.40
Nodes (5): SignBy, Features, None, Rays, Surface

### Community 168 - "R5: bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed"
Cohesion: 0.50
Nodes (3): The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges, Unverified: the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves, Not verified, and known limits: no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only

### Community 169 - "PVertex"
Cohesion: 0.50
Nodes (4): PVertex, decided, normal, point

### Community 170 - "KnownPoint"
Cohesion: 0.67
Nodes (3): KnownPoint, inside, point

## Knowledge Gaps
- **1086 isolated node(s):** `file`, `page`, `status`, `note`, `parts` (+1081 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1630 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **12 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Reader` connect `Reader Core` to `STEP Attribute Names`, `Exchange-File Records`, `Core Headers and Tests`, `reader.cpp`, `Assembly Representation Mapping`, `Assembly Reader`, `Geometry Reader`, `View Page Builder`, `Diagnostics Counts`, `express_attrs.py`, `Schema`, `TEST`, `Part`, `Job Context`, `P1: STEP reader (own, read-only)`, `One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which`, `Census State`, `Units Context`, `Placement Result`, `fg/view_page.html`?**
  _High betweenness centrality (0.123) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Reader` (e.g. with `R3: a saved view (draughting model) places nothing` and `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields`) actually correct?**
  _`Reader` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `file`, `page`, `status` to the rest of the system?**
  _1086 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.06606606606606606 - nodes in this community are weakly interconnected._
- **Why does `Vec3` connect `Vec3` to `Sample`, `Hand`, `compile.cpp`, `Box3`, `B-rep Topology Types`, `NodeId`, `TEST`, `RefPart`, `view_slices.cpp`, `SurfaceGeom`, `Stretch`, `Inspect Report Writer`, `Builder`, `ShellCheck`, `SliceRequest`, `Spline and Edge Tests`, `FaceSetSample`, `Extent`, `primitive.cpp`, `Program`, `Geometry Reader`, `PVertex`, `KnownPoint`, `Edge Tessellation`, `face_set.cpp`, `Core Unit Tests`, `algorithm`, `B-spline Forms`, `API Tests`, `Solid`, `reference.cpp`, `Expected Geometry Checks`, `Stretch`, `Ring`, `face_cloud`, `Interval`, `IAffine`, `FileInfo`, `surface_cloud`, `Real Files Tests`, `NodeId`, `Frame3`, `Closest`, `TEST`, `EvalJob::Impl`, `Dump`, `LeafSample`, `probe`, `Loaded`?**
  _High betweenness centrality (0.113) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Parser` (e.g. with `Process P7: the exchange-file syntax follows a publicly hosted committee draft of the format's third edition` and `Layer 1: the exchange file (ISO 10303-21) read into a table of instances`) actually correct?**
  _`Parser` has 3 INFERRED edges - model-reasoned connections that need verification._
- **Should `STEP Attribute Names` be split into smaller, more focused modules?**
  _Cohesion score 0.023529411764705882 - nodes in this community are weakly interconnected._
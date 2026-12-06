# Graph Report - fieldgeom  (2026-12-05)

## Corpus Check
- 179 files · ~278,887 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 52 file(s) not represented in the graph (top: .stp 42, .cmake 5, (none) 4)
- WARNING: 52 of 258 files seen (20%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 4006 nodes · 9842 edges · 156 communities (144 shown, 12 thin omitted)
- Extraction: 88% EXTRACTED · 12% INFERRED · 0% AMBIGUOUS · INFERRED: 1142 edges (avg confidence: 0.87)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `b718c762`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Parser
- STEP Attribute Names
- P3: GPU evaluation
- Explainer Pages
- Exchange-File Records
- Obtained: 53 documents, sorted by first author, each title linked to where it can be read
- Reader Core
- Reference documents and reading rules (brief section 11)
- report_test.cpp
- JSON Writer
- docs/OPEN_QUESTIONS.md
- harness.cpp
- Brief, Phases and Plan
- version.h
- Product Readiness and Identity
- B-rep Topology Types
- TEST
- graph.cpp
- Builder
- Fixture Solid Builders
- Fixture Generator Geometry
- Assembly Representation Mapping
- Engine
- Inspect Report Writer
- Parser Tests
- Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties
- .lower
- ShellCheck
- Assembly Reader
- view_slices_json
- One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which
- CLI Tests
- The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces
- Extent
- primitive.cpp
- Program
- Diagnostics Test Helpers
- Geometry Reader
- View Page Builder
- Importer
- ApiVersion
- Diagnostics Counts
- JsonValue
- Edge Tessellation
- Schema
- Hooks: what each earlier item must leave in place so that Phase 4 is cheap
- Byte Sources
- Fixture Shell Emission
- Fixture Part Writers
- TEST
- Process decisions (P1 to P9)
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
- Detail
- Viewed
- Solid
- Expected Part Data
- Graph
- Part
- Expected Shell Data
- Job
- reference.cpp
- Persistent identity (patch_id): each surface patch maps back to its face and assembly instance
- TEST
- File Header
- NodeId
- Expected Geometry Checks
- Expected Geometry Data
- Expected Face Loops
- Stretch
- Parameter Value Kinds
- TEST
- TEST
- Context
- job.cpp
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
- Component
- sqr
- surface_cloud
- Sha256
- Expected Edge Data
- Real Files Tests
- Reference
- XDiag
- Census State
- Context
- Model
- scene_support.h
- SolidCheck
- View Check Script
- TEST
- Kind
- between
- run_benchmarks
- P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`
- EvalJob::Impl
- Dump
- LeafSample
- probe
- fg/view_page.html
- Shape
- Occurrence
- CensusEntry
- XFile
- Sample
- RefPart
- Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?
- Options
- compile.cpp
- Box3
- Level
- FileInfo
- cstdio
- Named
- FaceSet::Data
- Result
- vector
- LeafKind
- Reader::unit_factor
- CMakeLists.txt
- bench_harness_test.cpp
- Truth
- Placement
- Foot
- TEST
- Nearest
- express_attrs.py
- JobContext
- SliceRequest
- first

## God Nodes (most connected - your core abstractions)
1. `Reader` - 170 edges
2. `Vec3` - 131 edges
3. `Attrs` - 87 edges
4. `IVec3` - 75 edges
5. `Graph` - 74 edges
6. `Parser` - 74 edges
7. `Interval` - 69 edges
8. `JsonWriter` - 63 edges
9. `Diagnostics` - 54 edges
10. `Obtained: 53 documents, sorted by first author, each title linked to where it can be read` - 54 edges

## Surprising Connections (you probably didn't know these)
- `R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable` --rationale_for--> `Diagnostics`  [INFERRED]
  docs/DECISIONS.md → include/fieldgeom/core/diagnostic.h
- `Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings` --semantically_similar_to--> `The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn`  [INFERRED] [semantically similar]
  README.md → docs/reports/P1.md
- `inspect()` --implements--> `Step 1: finish P1, with the edge view (fg inspect and fg view)`  [INFERRED]
  apps/fg/cli.cpp → docs/COST_PLAN.md
- `inspect()` --implements--> `P1.11: fg inspect and its stored reports, with bounding boxes in mm`  [INFERRED]
  apps/fg/cli.cpp → docs/TASKS.md
- `U17: the view index calls a file without a solid "no solid", not "failed"` --rationale_for--> `index_page()`  [INFERRED]
  docs/DECISIONS.md → apps/fg/cli.cpp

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

## Communities (156 total, 12 thin omitted)

### Community 0 - "Parser"
Cohesion: 0.09
Nodes (37): Layer 1: the exchange file (ISO 10303-21) read into a table of instances, ParseLimits, max_nesting, append_real(), append_utf8(), ExchangeFile::find(), hex_value(), is_digit() (+29 more)

### Community 1 - "STEP Attribute Names"
Cohesion: 0.02
Nodes (85): Attrs, axis, basis_curve, bound, bound_orientation, cfs_faces, circle_radius, closed_shell_element (+77 more)

### Community 2 - "P3: GPU evaluation"
Cohesion: 0.09
Nodes (24): Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token, GPU bricks and local frames (P3): data is re-expressed relative to the brick origin in float64, then rounded to FP32, Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU, Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash, The web application (section 13), Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE, Step 4: GPU speed check at equal error bound, The CUDA Toolkit is not installed; it needs approval, asked when P3 is next (+16 more)

### Community 3 - "Explainer Pages"
Cohesion: 0.06
Nodes (30): Node kinds: primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep, Each page sits in an iframe whose height follows a message (fgH) posted through shim.js, Part one: B-rep versus field (w01 to w05), Part three: fields through the whole stack (w11), Part two: CPU versus GPU (w06 to w10), Eleven explainer pages, one line each on what it shows, Served by GitHub Pages from docs/ on main (docs/.nojekyll), The pictures in img/ are what the top README shows, taken from the pages in a headless browser (+22 more)

### Community 4 - "Exchange-File Records"
Cohesion: 0.05
Nodes (46): ExchangeFile, cancelled, complete, data_sections, header, header_records, id_index, instances (+38 more)

### Community 5 - "Obtained: 53 documents, sorted by first author, each title linked to where it can be read"
Cohesion: 0.08
Nodes (67): Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992, Inverted trajectory: the swept field is the smallest tool distance over the motion, What the reading changed, and what each source contributed (section 15), Fallback and independent check: ray crossing parity; the generalized winding number is the replacement, Spatial cache (section 7): the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU, Stock update and provenance (Phase 2): first_cut_move is recorded at insertion time, Subdivision: a cell is split when its pruned program has too many leaves; the hierarchy is wide and shallow, Sweep methods: LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4 (+59 more)

### Community 6 - "Reader Core"
Cohesion: 0.05
Nodes (27): Reader, built_as_, built_stamp_, cancelled_, component_group_, component_of_product_, contexts_, ctx_ (+19 more)

### Community 7 - "Reference documents and reading rules (brief section 11)"
Cohesion: 0.07
Nodes (40): Composition rules for distance classes: union, intersection, difference, offset, sweep, Distance classes (section 3.2): EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound, Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId, Mass properties as enclosures computed from ranges, Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle, Ranges (section 6.3): the leaf's own range intersected with the centre value plus or minus the rate bound, Question for the user: parametric feature history, API-first, or both?, Reading split by phase: Phase 1 papers read now, the rest when their phase begins (+32 more)

### Community 8 - "report_test.cpp"
Cohesion: 0.08
Nodes (13): P1 criterion 9: fg inspect --json equals the stored report, P1 criterion 10: determinism across runs, thread counts and compilers, Box, max, min, placed, model_names(), read_file() (+5 more)

### Community 9 - "JSON Writer"
Cohesion: 0.08
Nodes (24): JsonWriter, after_key_, levels_, out_, append_string(), json_string(), JsonWriter::before_value(), JsonWriter::begin_array() (+16 more)

### Community 10 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.06
Nodes (34): Deliberately left open (section 16), Not given yet: a stable face name across re-imports, and names for the pieces of a split face, P4 as drafted: orbit view of GPU meshes, sections, click-to-probe, error-bound heat map, deviation against an uploaded STL, a runbook, Ask the user for three real files: prismatic, with fillets and chamfers, with freeform surfaces, Deferred until the user says go: P4, P5, P6 and the Python bindings, Estimated total of the four steps: 14.5 to 26 hours, about $377 to $676 (estimates, not measurements), fg probe (planned): distance, sign, face and instance id, bound and status at a point, GATE S1 (hard): step 2 starts only when the user explicitly says so (+26 more)

### Community 11 - "harness.cpp"
Cohesion: 0.17
Nodes (7): append_key(), append_number(), append_string(), peak_memory_bytes(), to_json(), main(), probe_model()

### Community 12 - "Brief, Phases and Plan"
Cohesion: 0.05
Nodes (45): Kill criterion after M3: stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, Milestones M0 to M7, Version 1: a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7, Reading list in priority A (read fully) and B (skim), Step-first draft: Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it, Plan: Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5), How to build: tools/build.ps1 (default and clang-cl presets, -Bench, -Format, -Clean), A4: what the user's "approved" covers (+37 more)

### Community 13 - "version.h"
Cohesion: 0.29
Nodes (5): Project version 0.0.1, passed to the library as definitions, Version, major_version, minor_version, patch_version

### Community 14 - "Product Readiness and Identity"
Cohesion: 0.07
Nodes (43): Engine API (section 12): what product-ready from day one means in code, Field graph (section 3): nodes, parameters and ids, Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult, Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core, Layers and modules (kernel, import, product, client) and their dependency order, Module api (fg::api): engine facade, job system, importer and exporter registry, Client bindings (Python fieldgeom, P2): nanobind wrappers over the facade, Module brep (fg::brep): neutral B-rep data, topology validation, the face-set kernel (+35 more)

### Community 15 - "B-rep Topology Types"
Cohesion: 0.06
Nodes (38): CoEdge, edge, reversed, Edge, curve, same_sense, source, t0 (+30 more)

### Community 16 - "TEST"
Cohesion: 0.04
Nodes (37): face_cloud(), FaceCloud, cover, points, FacePoint, face, normal, on_edge (+29 more)

### Community 18 - "graph.cpp"
Cohesion: 0.14
Nodes (20): check_node(), describe(), error(), Graph::active_inputs(), Graph::add(), Graph::add_face_set(), Graph::add_param(), Graph::find() (+12 more)

### Community 19 - "Builder"
Cohesion: 0.05
Nodes (36): PatchInfo, face, has_face, known, part, path, root, solid (+28 more)

### Community 20 - "Fixture Solid Builders"
Cohesion: 0.21
Nodes (15): box_solid(), bracket_solid(), cone_apex_solid(), cone_bare_apex_solid(), cut_cylinder_solid(), cylinder_solid(), frustum_solid(), Geo (+7 more)

### Community 21 - "Fixture Generator Geometry"
Cohesion: 0.18
Nodes (20): add(), box_void_solid(), check_solid(), cross(), curve_param(), curve_point(), curve_tangent(), div() (+12 more)

### Community 22 - "Assembly Representation Mapping"
Cohesion: 0.07
Nodes (27): built_, Group, component, part, products, reps, usage_only, Mapped (+19 more)

### Community 23 - "Engine"
Cohesion: 0.10
Nodes (12): P1.10: engine facade, importer registry, import as a job, Engine, config_, EngineConfig, threads, ImporterRegistry, importers_, ImportJob (+4 more)

### Community 24 - "Inspect Report Writer"
Cohesion: 0.11
Nodes (33): ImportResult, accounting, assembly, cancelled, census, diagnostics, file, parts (+25 more)

### Community 26 - "Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties"
Cohesion: 0.11
Nodes (24): A link can open the page on one colouring and one picked edge, Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part, Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model, Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact, Machine models: a chain of axes with solids that are fields; collision is query::clearance, Post-processors: one per target controller behind one interface; the G-code reader is the inverse, Product readiness (section 14): how each part of the Phase 4 product fits the core without redesign, Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties (+16 more)

### Community 27 - ".lower"
Cohesion: 0.17
Nodes (12): Resources, Context, identity, path, scale, to_local, describe(), Lowering (+4 more)

### Community 28 - "ShellCheck"
Cohesion: 0.14
Nodes (13): ShellCheck, boundary_edges, closed, edges, faces, genus, incomplete_faces, loops (+5 more)

### Community 29 - "Assembly Reader"
Cohesion: 0.18
Nodes (11): inverse(), pair_key(), Reader::add_occurrence(), Reader::adopt(), Reader::build_part(), Reader::component_for_group(), Reader::component_for_product(), Reader::placement_from_mapped_item() (+3 more)

### Community 30 - "view_slices_json"
Cohesion: 0.13
Nodes (16): Slices, Slice, at, axis, request, samples, base64(), evaluate_slices() (+8 more)

### Community 31 - "One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which"
Cohesion: 0.16
Nodes (5): P1.6: geometry and topology into brep::Model, Reader::bound(), Reader::face(), Reader::shell(), Reader::solid()

### Community 32 - "CLI Tests"
Cohesion: 0.06
Nodes (20): count(), data(), fresh_folder(), json_number(), load(), load_path(), Loaded, engine (+12 more)

### Community 33 - "The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces"
Cohesion: 0.05
Nodes (50): Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins), Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only, Certify::Exact: a failed check escalates to a branch-and-bound closest-point search, Closest point on an edge curve: line and circle in closed form, ellipse by an interval-isolated quartic, Distance to one trimmed face: the interior term (foot points) and the boundary term (edges), Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box, What a result from a face set promises: certified, with rounding, in-trim and tolerance terms, What the tests must show before the face set is relied on (section 4.11) (+42 more)

### Community 34 - "Extent"
Cohesion: 0.09
Nodes (20): Extent, edges_not_measured, faces_beyond_edges, max, min, valid, Reach, Arc (+12 more)

### Community 35 - "primitive.cpp"
Cohesion: 0.12
Nodes (35): clamp(), direction(), IVec3, x, y, z, Params, bounds() (+27 more)

### Community 36 - "Program"
Cohesion: 0.13
Nodes (15): Compiled, diagnostics, program, FaceSet, InstanceInfo, path, Program, bounds (+7 more)

### Community 37 - "Diagnostics Test Helpers"
Cohesion: 0.17
Nodes (9): all_messages(), codes(), dump(), many_instances(), RecordingJob, cancel_after_, fractions, polls_ (+1 more)

### Community 38 - "Geometry Reader"
Cohesion: 0.13
Nodes (27): Reader::loose_solids(), Reader::not_a_representation(), Reader::placement_frame(), Reader::rep_has_item(), Reader::resolve_usage(), Reader::scan_items(), Reader::curve(), Reader::direction3() (+19 more)

### Community 39 - "View Page Builder"
Cohesion: 0.10
Nodes (19): html_text(), matrix(), Placeholders for the title, the report and the model that fg view fills in, view_model_json(), view_page(), ViewStats, chord_tolerance, edges (+11 more)

### Community 40 - "Importer"
Cohesion: 0.25
Nodes (3): Importer, ImporterRegistry::add(), make_importer()

### Community 41 - "ApiVersion"
Cohesion: 0.33
Nodes (4): ApiVersion, major, minor, patch

### Community 42 - "Diagnostics Counts"
Cohesion: 0.11
Nodes (12): Diagnostics, CodeCount, code, kept, total, Counts, kept, total (+4 more)

### Community 43 - "JsonValue"
Cohesion: 0.05
Nodes (42): JsonError, column, line, message, JsonLimits, max_bytes, max_depth, JsonValue (+34 more)

### Community 44 - "Edge Tessellation"
Cohesion: 0.28
Nodes (18): BSplineCurve, degree, knots, points, weights, cut(), distance_to_chord(), edge_polyline() (+10 more)

### Community 45 - "Schema"
Cohesion: 0.06
Nodes (34): Attrs::Attrs(), Schema::get(), Ent, None, role, EntityInfo, ancestors, attrs (+26 more)

### Community 46 - "Hooks: what each earlier item must leave in place so that Phase 4 is cheap"
Cohesion: 0.08
Nodes (25): Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell, Stock = base minus the union of sweeps: exact inside, lower bound outside, M1 was the closed-form cusp test, 0.6251 um, Hook C1 and C2: a sweep is a leaf with the move index as its instance; cells record the first move that cut them, Hook C4: a strategy is a function registered by name that returns a toolpath, Hook M4: motion is expressed as tool poses over time, independent of any machine, Hook M5: curves traced on fields are a reusable result type with identity, Hook M6: accessibility is a query with a bound, not a voxel map (+17 more)

### Community 47 - "Byte Sources"
Cohesion: 0.14
Nodes (6): FileSource, file_, MemorySource, bytes_, FileSource::read_at(), MemorySource::read_at()

### Community 48 - "Fixture Shell Emission"
Cohesion: 0.12
Nodes (19): compose(), cstr(), dump_geo(), dump_part(), emit_solid(), lengths(), flag(), frame12() (+11 more)

### Community 49 - "Fixture Part Writers"
Cohesion: 0.20
Nodes (4): real(), extrusion(), rational_curve(), Writer

### Community 50 - "TEST"
Cohesion: 0.11
Nodes (6): bits(), edited(), points(), same_bits(), stored(), TEST()

### Community 51 - "Process decisions (P1 to P9)"
Cohesion: 0.10
Nodes (5): Process decisions (P1 to P9), Working agreements (brief section 8), P2 criterion 7: the sign equals the Boolean twin's at 100,000 points per model, What an item's report contains, Test rules (seven)

### Community 52 - "FaceSetInfo"
Cohesion: 0.08
Nodes (25): FaceSetInfo, bound_only, bounds, closed, exact, faces, id, inside_out (+17 more)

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
Nodes (32): FaceSet, data_, FaceSetQuery, hierarchy, rays_only, by_rays(), edge_sign(), FaceSet::eval() (+24 more)

### Community 58 - "PFace"
Cohesion: 0.09
Nodes (41): Tri, Maybe, No, Yes, cross(), dot(), prepare_torus(), both() (+33 more)

### Community 59 - "Core Unit Tests"
Cohesion: 0.08
Nodes (4): bytes_of(), random_vec(), TEST(), uniform()

### Community 61 - "write_parts"
Cohesion: 0.13
Nodes (8): Shape, single(), Units, write_assembly(), write_parts(), single_unbalanced(), unbalance(), unbalanced_diags()

### Community 62 - "Job::Core"
Cohesion: 0.08
Nodes (19): JobProgress, fraction, stage, state, JobState, Cancelled, Failed, Queued (+11 more)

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

### Community 67 - "Detail"
Cohesion: 0.06
Nodes (30): Detail, closest, distance, field, has_closest, sample, PatchId, face (+22 more)

### Community 68 - "Viewed"
Cohesion: 0.09
Nodes (26): html_text(), index_page(), inspect(), run(), view(), Viewed, edges, errors (+18 more)

### Community 69 - "Solid"
Cohesion: 0.06
Nodes (25): import_step(), loaded(), both(), compare(), load(), only(), Pair, leaf (+17 more)

### Community 70 - "Expected Part Data"
Cohesion: 0.13
Nodes (15): XPart, angle, curves, edges, faces, length, measured, name (+7 more)

### Community 71 - "Graph"
Cohesion: 0.07
Nodes (23): Graph, next_node_, next_param_, Node, args, id, inputs, kind (+15 more)

### Community 72 - "Part"
Cohesion: 0.12
Nodes (16): Part, check, model, name, source, stated_tolerance, units, Probe (+8 more)

### Community 73 - "Expected Shell Data"
Cohesion: 0.14
Nodes (14): XShell, boundary, closed, e, f, faces, genus, id (+6 more)

### Community 74 - "Job"
Cohesion: 0.14
Nodes (7): Job, core_, LoadJob, Job::cancel(), progress, Job::failure(), Job::wait()

### Community 75 - "reference.cpp"
Cohesion: 0.16
Nodes (20): evaluate(), evaluate_with(), field_range(), max_of(), min_of(), neg_of(), offset_of(), run() (+12 more)

### Community 76 - "Persistent identity (patch_id): each surface patch maps back to its face and assembly instance"
Cohesion: 0.15
Nodes (14): Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status, Face table of an imported solid: STEP entity id, name, surface kind and geometric signature, What each status promises: certified, bound-only, unknown, STEP, DWG, PDF and STL import were out of scope, fieldgeom column: STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a certified bound, queries on the field itself, Every answer names the STEP face that produced it, Hook P2: every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph, Q5.1 Inspection plan (+6 more)

### Community 77 - "TEST"
Cohesion: 0.13
Nodes (4): names(), scene_of(), ScenePtr, TEST()

### Community 78 - "File Header"
Cohesion: 0.15
Nodes (11): Header, author, authorization, description, implementation_level, name, organization, originating_system (+3 more)

### Community 79 - "NodeId"
Cohesion: 0.15
Nodes (18): NodeId, v, Shape, graph, root, compile(), any_perpendicular(), part_twin() (+10 more)

### Community 80 - "Expected Geometry Checks"
Cohesion: 0.23
Nodes (11): by_entity(), expect_geometry(), expect_part(), expect_vec(), is_zero(), scale_of(), within_ulp(), XV3 (+3 more)

### Community 81 - "Expected Geometry Data"
Cohesion: 0.15
Nodes (12): XGeo, id, kind, o, params, x, y, z (+4 more)

### Community 82 - "Expected Face Loops"
Cohesion: 0.12
Nodes (18): XCoEdge, edge, reversed, XFace, id, loops, same, surface (+10 more)

### Community 83 - "Stretch"
Cohesion: 0.10
Nodes (42): Dir2, c, s, Stretch, a, b, d0, d1 (+34 more)

### Community 84 - "Parameter Value Kinds"
Cohesion: 0.17
Nodes (12): ValueKind, Binary, Derived, Enum, Integer, List, Omitted, Other (+4 more)

### Community 85 - "TEST"
Cohesion: 0.04
Nodes (29): cross(), all_diagnostics(), Box, a, b, curve, text, by_definition() (+21 more)

### Community 86 - "TEST"
Cohesion: 0.11
Nodes (7): Block, block, g, hole, part, block_with_hole(), TEST()

### Community 87 - "Context"
Cohesion: 0.15
Nodes (12): Accuracy, bound_mm, error_mm, BuildInfo, build_type, compiler, library_version, Context (+4 more)

### Community 89 - "Web Stack Licences"
Cohesion: 0.10
Nodes (18): C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH, Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft, TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4), cpp-httplib (MIT, planned for the service in P4), GoogleTest 1.18.0 (BSD-3-Clause, tests only), Mongoose was checked and excluded (GPL version 2 or commercial), nanobind (BSD-3-Clause, planned for the Python bindings in P2), nlohmann/json (MIT, planned for the service and the project file) (+10 more)

### Community 90 - "Interval"
Cohesion: 0.12
Nodes (31): Root, simple, x, abs(), certainly_less(), hull(), Interval, is() (+23 more)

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
Cohesion: 0.27
Nodes (8): P1 criterion 1: exchange-file parsing, P1 criterion 3: geometry within one unit in the last place, P1 criterion 4: units (the mm, inch and metre models agree), P1 criterion 5: topology checks (closed, oriented, genus; damaged models report their defect), P1 criterion 6: assemblies (tree and transforms, both mechanisms), P1 criterion 12: every real file under samples/ loads, P1 pass criteria (twelve checks), P1 tests by module

### Community 95 - "IAffine"
Cohesion: 0.16
Nodes (12): Placement, back, g, identity, stretch, to_local, IAffine, c (+4 more)

### Community 96 - "Diagnostic Record"
Cohesion: 0.22
Nodes (8): Diagnostic, code, effect, entity_id, entity_type, line, message, severity

### Community 97 - "Fuzz Test"
Cohesion: 0.17
Nodes (8): P1 pass criteria results: all twelve pass (184 of 184 tests on each compiler), 10,000 corrupted copies: no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s, P1 criterion 2: damaged input (10,000 randomly corrupted copies, no crash and no hang), Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings, below(), corrupt(), read_file(), TEST()

### Community 98 - "Damage Records"
Cohesion: 0.22
Nodes (7): Damage, code, data, id, line, name, remain

### Community 99 - "Vec3"
Cohesion: 0.06
Nodes (45): Surface, box, boxed, frame, kind, params, source, compose() (+37 more)

### Community 100 - "Component"
Cohesion: 0.15
Nodes (12): Assembly, components, roots, Component, children, name, part, source (+4 more)

### Community 101 - "sqr"
Cohesion: 0.32
Nodes (14): down(), sqr(), sqrt(), up(), rad(), box_value(), capsule_value(), cone_value() (+6 more)

### Community 102 - "surface_cloud"
Cohesion: 0.08
Nodes (23): at(), ball(), Case, k, shape, size, cases(), Cloud (+15 more)

### Community 103 - "Sha256"
Cohesion: 0.08
Nodes (16): Digest, Sha256, buffer_, bytes_, filled_, state_, sha256(), Sha256::block() (+8 more)

### Community 104 - "Expected Edge Data"
Cohesion: 0.25
Nodes (8): XEdge, curve, id, same, t0, t1, v0, v1

### Community 106 - "Reference"
Cohesion: 0.09
Nodes (14): Certify, Exact, None, Witness, EvalOptions, certify, exact_budget, exact_tolerance_mm (+6 more)

### Community 107 - "XDiag"
Cohesion: 0.40
Nodes (5): XDiag, code, id, line, n

### Community 108 - "Census State"
Cohesion: 0.40
Nodes (5): State, Ignored, Reported, Unseen, Used

### Community 109 - "Context"
Cohesion: 0.50
Nodes (3): Context, stated, units

### Community 110 - "Model"
Cohesion: 0.09
Nodes (32): P1.1: core additions, B-rep data model, byte sources, P1.7: validation and measured tolerance, Curve, frame, kind, params, source, spline (+24 more)

### Community 111 - "scene_support.h"
Cohesion: 0.14
Nodes (21): changes_sign_near(), collect(), frame_of(), has_kind(), is_primitive(), kernel_sizes(), nearest(), Placed (+13 more)

### Community 112 - "SolidCheck"
Cohesion: 0.15
Nodes (12): ModelCheck, extent_max, extent_min, has_extent, measured_tolerance, solids, SolidCheck, edges_by_kind (+4 more)

### Community 114 - "TEST"
Cohesion: 0.12
Nodes (7): box(), codes(), has(), kinds(), sides(), sphere(), TEST()

### Community 116 - "Kind"
Cohesion: 0.11
Nodes (19): Kind, Box, Capsule, Complement, Cone, Cylinder, Difference, FaceSet (+11 more)

### Community 117 - "between"
Cohesion: 0.12
Nodes (13): TEST(), between(), random_point(), unit(), random_frame(), random_part(), random_scene(), random_tree() (+5 more)

### Community 118 - "run_benchmarks"
Cohesion: 0.24
Nodes (8): Benchmark, body, name, is_selected(), Registry, benchmarks_, run(), run_benchmarks()

### Community 119 - "P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`"
Cohesion: 0.14
Nodes (13): P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`, Part 2b: fields without STEP, the shape file, Pass criteria, Pass criteria, Real files (criterion 22), Reported without a gate, Reported without a gate, Seeds (+5 more)

### Community 120 - "EvalJob::Impl"
Cohesion: 0.09
Nodes (22): EvalJob, Engine::evaluate(), EvalJob::EvalJob(), EvalJob::Impl, options, points, samples, scene (+14 more)

### Community 121 - "Dump"
Cohesion: 0.08
Nodes (21): Scratch, first_face, forward, parent, touched_edges, touched_vertices, uses, vertex_seen (+13 more)

### Community 122 - "LeafSample"
Cohesion: 0.09
Nodes (21): Instr, a, b, c, op, LeafSample, closest, face (+13 more)

### Community 123 - "probe"
Cohesion: 0.26
Nodes (9): name(), number(), probe(), read_points(), side_of(), text_of(), vector(), write_json() (+1 more)

### Community 124 - "fg/view_page.html"
Cohesion: 0.08
Nodes (18): The page of fg view is embedded in the tool as bytes at build time, The executable fg, from main.cpp, linked to the command library, The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges, The page writes its counts and status into data attributes of the body for checks from outside, Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind, Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends, Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census, WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection (+10 more)

### Community 125 - "Shape"
Cohesion: 0.25
Nodes (8): Shape, Box, Capsule, Cone, Cylinder, Plane, Sphere, Torus

### Community 126 - "Occurrence"
Cohesion: 0.22
Nodes (10): Transform, Occurrence, component, name, source, to_parent, Placed, component (+2 more)

### Community 127 - "CensusEntry"
Cohesion: 0.09
Nodes (22): Not converted: deferred, unsupported and unknown entity types, each with its count, P1 criterion 7: nothing skipped silently (instances = used + ignored + reported), P1.9: census, accounting, diagnostics, Accounting, ignored, instances, reported, used (+14 more)

### Community 128 - "XFile"
Cohesion: 0.12
Nodes (14): expect_accounting(), expect_assembly(), expected_files(), file_label(), GeneratedFile, TEST_P(), XFile, diags (+6 more)

### Community 129 - "Sample"
Cohesion: 0.33
Nodes (5): Sample, closest, face, gradient, value

### Community 130 - "RefPart"
Cohesion: 0.22
Nodes (9): assembly_points(), box_of(), reference(), RefPart, part, path, program, tower() (+1 more)

### Community 131 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.40
Nodes (4): Answer, Outcome, Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?, Source Nodes

### Community 132 - "Options"
Cohesion: 0.18
Nodes (11): Options, commit, filter, list, out_path, repetitions, parse_arguments(), ParseOutcome (+3 more)

### Community 133 - "compile.cpp"
Cohesion: 0.14
Nodes (15): LeafRange, lower_ok, upper_ok, value, finish_placement(), is_primitive(), leaf_eval(), leaf_range() (+7 more)

### Community 134 - "Box3"
Cohesion: 0.24
Nodes (9): Box3, hi, lo, inflate(), box_distance(), edge_box(), face_box(), grown() (+1 more)

### Community 135 - "Level"
Cohesion: 0.67
Nodes (3): Level, empty, one_line

### Community 136 - "FileInfo"
Cohesion: 0.18
Nodes (11): FileInfo, application_protocol, bytes, complete, format, lines, name, originating_system (+3 more)

### Community 138 - "Named"
Cohesion: 0.25
Nodes (7): Named, face, info, node, occurrence, part, surface

### Community 139 - "FaceSet::Data"
Cohesion: 0.06
Nodes (32): FaceSet::Data, boxes, edges, exact, faces, flip, info, nodes (+24 more)

### Community 140 - "Result"
Cohesion: 0.25
Nodes (8): Result, accuracy, metrics, name, no_accuracy_reason, repetitions, seconds_median, seconds_min

### Community 142 - "LeafKind"
Cohesion: 0.11
Nodes (19): Leaf, bounds, instance, kind, params, place, resource, source (+11 more)

### Community 143 - "Reader::unit_factor"
Cohesion: 0.39
Nodes (3): lower(), Reader::unit_factor(), si_exponent()

### Community 145 - "bench_harness_test.cpp"
Cohesion: 0.29
Nodes (3): Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document, M0 pass criteria: a clean build and passing tests on both presets, an empty benchmark document, the format check, TEST()

### Community 146 - "Truth"
Cohesion: 0.33
Nodes (5): Truth, margin, nearest, second, value

### Community 147 - "Placement"
Cohesion: 0.50
Nodes (4): Placement, Failed, Ok, Unsupported

### Community 149 - "Foot"
Cohesion: 0.33
Nodes (6): Foot, apex, distance, normal, point, side

### Community 150 - "TEST"
Cohesion: 0.06
Nodes (28): SurfaceGeom, big, frame, k, kind, r, prepare(), at() (+20 more)

### Community 151 - "Nearest"
Cohesion: 0.40
Nodes (4): Nearest, distance, point, where

### Community 153 - "express_attrs.py"
Cohesion: 0.13
Nodes (16): D1: the text of the ISO STEP standards was not obtained; what could not be verified, Unverified: the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves, Legal and licensing rules (brief section 7), Not verified, and known limits: no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only, Sources for the format: public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files, Layer 2: what the entities mean, a table of entity types and attribute orders, P1.0: verify the public format sources and sample terms (entity table: 135 entities, no mismatch), cmd_check() (+8 more)

### Community 157 - "JobContext"
Cohesion: 0.17
Nodes (11): JobContext, ImportOptions, max_bytes, ByteSource, Engine::import(), Engine::load(), ImporterRegistry::find(), build_scene() (+3 more)

### Community 158 - "SliceRequest"
Cohesion: 0.19
Nodes (9): SliceRequest, height, nx, ny, plane, width, probe(), slice() (+1 more)

### Community 165 - "first"
Cohesion: 0.25
Nodes (6): first(), parse(), Parsed, diags, file, wrap()

## Knowledge Gaps
- **1113 isolated node(s):** `file`, `page`, `status`, `note`, `parts` (+1108 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1697 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **12 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Reader` connect `Reader Core` to `STEP Attribute Names`, `Exchange-File Records`, `Product Readiness and Identity`, `Reader::unit_factor`, `cstdint`, `Placement`, `Assembly Representation Mapping`, `Inspect Report Writer`, `Assembly Reader`, `JobContext`, `One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which`, `The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces`, `Geometry Reader`, `Diagnostics Counts`, `Schema`, `TEST`, `Part`, `Census State`, `Context`, `fg/view_page.html`?**
  _High betweenness centrality (0.100) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Reader` (e.g. with `R3: a saved view (draughting model) places nothing` and `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields`) actually correct?**
  _`Reader` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `file`, `page`, `status` to the rest of the system?**
  _1113 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.08547008547008547 - nodes in this community are weakly interconnected._
- **Why does `Vec3` connect `Vec3` to `Sample`, `RefPart`, `compile.cpp`, `Box3`, `report_test.cpp`, `FaceSet::Data`, `B-rep Topology Types`, `TEST`, `TEST`, `Inspect Report Writer`, `view_slices_json`, `SliceRequest`, `Extent`, `primitive.cpp`, `Geometry Reader`, `Edge Tessellation`, `TEST`, `FaceSetInfo`, `face_set.cpp`, `Core Unit Tests`, `algorithm`, `B-spline Forms`, `API Tests`, `Detail`, `Solid`, `reference.cpp`, `NodeId`, `Expected Geometry Checks`, `Stretch`, `TEST`, `Interval`, `IAffine`, `surface_cloud`, `Sha256`, `Real Files Tests`, `Reference`, `Model`, `scene_support.h`, `SolidCheck`, `between`, `EvalJob::Impl`, `Dump`, `LeafSample`, `probe`?**
  _High betweenness centrality (0.079) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `Graph` (e.g. with `name()` and `view_slices_json()`) actually correct?**
  _`Graph` has 5 INFERRED edges - model-reasoned connections that need verification._
- **Should `STEP Attribute Names` be split into smaller, more focused modules?**
  _Cohesion score 0.023529411764705882 - nodes in this community are weakly interconnected._
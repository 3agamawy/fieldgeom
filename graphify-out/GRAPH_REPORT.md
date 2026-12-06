# Graph Report - fieldgeom  (2026-12-05)

## Corpus Check
- 177 files · ~275,672 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 52 file(s) not represented in the graph (top: .stp 42, .cmake 5, (none) 4)
- WARNING: 52 of 256 files seen (20%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 3983 nodes · 9784 edges · 160 communities (147 shown, 13 thin omitted)
- Extraction: 88% EXTRACTED · 12% INFERRED · 0% AMBIGUOUS · INFERRED: 1132 edges (avg confidence: 0.87)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `04ba23d0`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Parser
- STEP Attribute Names
- Decisions made by the user (U1 to U17)
- Explainer Pages
- Exchange-File Records
- Obtained: 53 documents, sorted by first author, each title linked to where it can be read
- Reader Core
- Reference documents and reading rules (brief section 11)
- Python Tools and Fixtures
- JSON Writer
- docs/OPEN_QUESTIONS.md
- harness.cpp
- Brief, Phases and Plan
- fg/main.cpp
- Product Readiness and Identity
- B-rep Topology Types
- TEST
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
- Curve
- Spline and Edge Tests
- CLI Tests
- The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces
- Extent
- primitive.cpp
- Program
- Diagnostics Test Helpers
- Geometry Reader
- View Page Builder
- ByteSource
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
- P2 pass criteria (22 checks)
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
- Leaf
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
- ModelExtent
- surface_cloud
- Sha256
- Expected Edge Data
- Real Files Tests
- Reference
- XDiag
- Census State
- Context
- check.cpp
- NodeId
- TEST_P
- View Check Script
- TEST
- Kind
- TEST
- Closest
- P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`
- EvalJob::Impl
- Dump
- LeafSample
- probe
- fg/view_page.html
- Shape
- walk
- CensusEntry
- XFile
- Sample
- Hand
- Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?
- .primitive
- compile.cpp
- Box3
- Level
- Size
- put
- Op
- FaceSet::Data
- TEST
- real_files_test.cpp
- LeafKind
- points
- Context
- TEST
- LeafRange
- Range
- Foot
- TEST
- Nearest
- Sweep
- express_attrs.py
- Builder
- ByteSource
- SliceRequest
- Edge
- first
- FaceSet::build

## God Nodes (most connected - your core abstractions)
1. `Reader` - 170 edges
2. `Vec3` - 131 edges
3. `Attrs` - 87 edges
4. `IVec3` - 75 edges
5. `Parser` - 74 edges
6. `Interval` - 69 edges
7. `Graph` - 68 edges
8. `JsonWriter` - 61 edges
9. `Diagnostics` - 54 edges
10. `Obtained: 53 documents, sorted by first author, each title linked to where it can be read` - 54 edges

## Surprising Connections (you probably didn't know these)
- `R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable` --rationale_for--> `Diagnostics`  [INFERRED]
  docs/DECISIONS.md → include/fieldgeom/core/diagnostic.h
- `Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings` --semantically_similar_to--> `The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn`  [INFERRED] [semantically similar]
  README.md → docs/reports/P1.md
- `R3: a saved view (draughting model) places nothing` --rationale_for--> `Reader`  [INFERRED]
  docs/DECISIONS.md → src/step/reader_impl.h
- `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields` --rationale_for--> `Reader`  [INFERRED]
  docs/DECISIONS.md → src/step/reader_impl.h
- `Reader` --implements--> `Layer 3: building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)`  [INFERRED]
  src/step/reader_impl.h → docs/specs/P1.md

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

## Communities (160 total, 13 thin omitted)

### Community 0 - "Parser"
Cohesion: 0.09
Nodes (37): Layer 1: the exchange file (ISO 10303-21) read into a table of instances, ParseLimits, max_nesting, append_real(), append_utf8(), ExchangeFile::find(), hex_value(), is_digit() (+29 more)

### Community 1 - "STEP Attribute Names"
Cohesion: 0.02
Nodes (85): Attrs, axis, basis_curve, bound, bound_orientation, cfs_faces, circle_radius, closed_shell_element (+77 more)

### Community 2 - "Decisions made by the user (U1 to U17)"
Cohesion: 0.09
Nodes (24): GPU bricks and local frames (P3): data is re-expressed relative to the brick origin in float64, then rounded to FP32, Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell, Spatial cache (section 7): the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU, Question for the user: parametric feature history, API-first, or both?, Step 4: GPU speed check at equal error bound, Decisions made by the user (U1 to U17), OpenVDB with NanoVDB (Apache-2.0, a candidate compared with a hash grid at gate G1), The CUDA Toolkit is not installed; it needs approval, asked when P3 is next (+16 more)

### Community 3 - "Explainer Pages"
Cohesion: 0.06
Nodes (30): Node kinds: primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep, Each page sits in an iframe whose height follows a message (fgH) posted through shim.js, Part one: B-rep versus field (w01 to w05), Part three: fields through the whole stack (w11), Part two: CPU versus GPU (w06 to w10), Eleven explainer pages, one line each on what it shows, Served by GitHub Pages from docs/ on main (docs/.nojekyll), The pictures in img/ are what the top README shows, taken from the pages in a headless browser (+22 more)

### Community 4 - "Exchange-File Records"
Cohesion: 0.07
Nodes (36): ExchangeFile, cancelled, complete, data_sections, header, header_records, id_index, instances (+28 more)

### Community 5 - "Obtained: 53 documents, sorted by first author, each title linked to where it can be read"
Cohesion: 0.07
Nodes (68): Composition rules for distance classes: union, intersection, difference, offset, sweep, Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992, Inverted trajectory: the swept field is the smallest tool distance over the motion, What the reading changed, and what each source contributed (section 15), Fallback and independent check: ray crossing parity; the generalized winding number is the replacement, Stock = base minus the union of sweeps: exact inside, lower bound outside, Stock update and provenance (Phase 2): first_cut_move is recorded at insertion time, Sweep methods: LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4 (+60 more)

### Community 6 - "Reader Core"
Cohesion: 0.04
Nodes (28): Reader, built_as_, built_stamp_, cancelled_, component_group_, component_of_product_, contexts_, ctx_ (+20 more)

### Community 7 - "Reference documents and reading rules (brief section 11)"
Cohesion: 0.11
Nodes (24): Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle, Not given yet: a stable face name across re-imports, and names for the pieces of a split face, D2: four reference papers are still missing; none blocks a decision in Phase 1 or 2, D3: the review of libfive and nTop is still owed before M7, M7: CAD modeling layer, Reference documents and reading rules (brief section 11), Three of the four are free to read and refuse only automated clients; Dekkers is paywalled, Four reference documents are still missing on 2026-12-04; none blocks a Phase 1 or Phase 2 decision (+16 more)

### Community 9 - "JSON Writer"
Cohesion: 0.13
Nodes (19): append_string(), json_string(), JsonWriter::before_value(), JsonWriter::begin_array(), JsonWriter::begin_object(), JsonWriter::close(), JsonWriter::count(), JsonWriter::end_array() (+11 more)

### Community 10 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.05
Nodes (42): Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only, Transforms are folded into leaves, so evaluation never walks a transform stack, Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash, Deliberately left open (section 16), MinRange and MaxRange take a contiguous run of leaves (assembly occurrences, stock moves), From graph to program (section 5): compile gives an immutable program of leaves and a tape, Ask the user for three real files: prismatic, with fillets and chamfers, with freeform surfaces, GATE S1 (hard): step 2 starts only when the user explicitly says so (+34 more)

### Community 11 - "harness.cpp"
Cohesion: 0.05
Nodes (47): The harness records the compiler and the build type with every run, Accuracy, bound_mm, error_mm, append_key(), append_number(), append_string(), Benchmark (+39 more)

### Community 12 - "Brief, Phases and Plan"
Cohesion: 0.06
Nodes (36): Kill criterion after M3: stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, Milestones M0 to M7, Version 1: a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7, Reading list in priority A (read fully) and B (skim), Step-first draft: Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it, Reading split by phase: Phase 1 papers read now, the rest when their phase begins, Plan: Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5), How to build: tools/build.ps1 (default and clang-cl presets, -Bench, -Format, -Clean) (+28 more)

### Community 13 - "fg/main.cpp"
Cohesion: 0.08
Nodes (12): The executable fg, from main.cpp, linked to the command library, Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document, The bench folder comes before the tests, because the harness has unit tests of its own, Project version 0.0.1, passed to the library as definitions, M0 pass criteria: a clean build and passing tests on both presets, an empty benchmark document, the format check, Version, major_version, minor_version (+4 more)

### Community 14 - "Product Readiness and Identity"
Cohesion: 0.07
Nodes (41): Engine API (section 12): what product-ready from day one means in code, Field graph (section 3): nodes, parameters and ids, Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult, Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core, Layers and modules (kernel, import, product, client) and their dependency order, Module api (fg::api): engine facade, job system, importer and exporter registry, Client bindings (Python fieldgeom, P2): nanobind wrappers over the facade, Module brep (fg::brep): neutral B-rep data, topology validation, the face-set kernel (+33 more)

### Community 15 - "B-rep Topology Types"
Cohesion: 0.05
Nodes (44): Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model, P1 goal: read a STEP file into neutral B-rep data, check it, and say exactly what is in it, CoEdge, edge, reversed, Face, complete, loops (+36 more)

### Community 16 - "TEST"
Cohesion: 0.04
Nodes (37): face_cloud(), FaceCloud, cover, points, FacePoint, face, normal, on_edge (+29 more)

### Community 18 - "reader.cpp"
Cohesion: 0.17
Nodes (9): read(), Reader::diag(), Reader::follow(), Reader::label(), Reader::Reader(), Reader::src(), Reader::type_text(), Reader::unusable() (+1 more)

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
Cohesion: 0.11
Nodes (16): P1.10: engine facade, importer registry, import as a job, Engine, config_, EngineConfig, threads, ImportJob, LoadJob, ImportOptions (+8 more)

### Community 24 - "Inspect Report Writer"
Cohesion: 0.09
Nodes (28): JsonWriter, after_key_, levels_, out_, to_string(), box(), box_text(), closed() (+20 more)

### Community 26 - "CAM, CMM and Queries"
Cohesion: 0.07
Nodes (40): Certify::Exact: a failed check escalates to a branch-and-bound closest-point search, Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact, Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId, Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status, What a result from a face set promises: certified, with rounding, in-trim and tolerance terms, Face table of an imported solid: STEP entity id, name, surface kind and geometric signature, Machine models: a chain of axes with solids that are fields; collision is query::clearance, Mass properties as enclosures computed from ranges (+32 more)

### Community 27 - ".lower"
Cohesion: 0.24
Nodes (5): Resources, Lowering, Slot, at, box

### Community 28 - "ShellCheck"
Cohesion: 0.08
Nodes (25): ModelCheck, extent_max, extent_min, has_extent, measured_tolerance, solids, ShellCheck, boundary_edges (+17 more)

### Community 29 - "Assembly Reader"
Cohesion: 0.13
Nodes (11): inverse(), pair_key(), Reader::add_occurrence(), Reader::adopt(), Reader::build_part(), Reader::component_for_group(), Reader::component_for_product(), Reader::loose_solids() (+3 more)

### Community 30 - "Curve"
Cohesion: 0.14
Nodes (13): Curve, frame, kind, params, source, spline, Surface, box (+5 more)

### Community 31 - "Spline and Edge Tests"
Cohesion: 0.08
Nodes (6): by_definition(), high(), low(), one_edge(), one_spline_edge(), TEST()

### Community 32 - "CLI Tests"
Cohesion: 0.06
Nodes (18): count(), data(), fresh_folder(), json_number(), load(), Loaded, engine, scene (+10 more)

### Community 33 - "The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces"
Cohesion: 0.05
Nodes (47): Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins), Distance classes (section 3.2): EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound, Closest point on an edge curve: line and circle in closed form, ellipse by an interval-isolated quartic, Distance to one trimmed face: the interior term (foot points) and the boundary term (edges), Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box, What the tests must show before the face set is relied on (section 4.11), Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token, Floating point (section 6.4): float64, no fast-math, outward rounding with nextafter, degenerate intervals (+39 more)

### Community 34 - "Extent"
Cohesion: 0.09
Nodes (20): Extent, edges_not_measured, faces_beyond_edges, max, min, valid, Reach, Arc (+12 more)

### Community 35 - "primitive.cpp"
Cohesion: 0.13
Nodes (31): clamp(), direction(), Params, bounds(), box_foot(), capsule_foot(), check(), cone_foot() (+23 more)

### Community 36 - "Program"
Cohesion: 0.16
Nodes (13): Compiled, diagnostics, program, FaceSet, InstanceInfo, path, Program, bounds (+5 more)

### Community 37 - "Diagnostics Test Helpers"
Cohesion: 0.17
Nodes (9): codes(), dump(), many_instances(), RecordingJob, cancel_after_, fractions, polls_, stages (+1 more)

### Community 38 - "Geometry Reader"
Cohesion: 0.14
Nodes (28): P1.6: geometry and topology into brep::Model, Reader::not_a_representation(), Reader::placement_frame(), Reader::product_name(), Reader::rep_has_item(), Reader::resolve_usage(), Reader::scan_items(), Reader::curve() (+20 more)

### Community 39 - "View Page Builder"
Cohesion: 0.10
Nodes (20): html_text(), matrix(), Placeholders for the title, the report and the model that fg view fills in, view_model_json(), view_page(), ViewStats, chord_tolerance, edges (+12 more)

### Community 40 - "ByteSource"
Cohesion: 0.13
Nodes (6): ImporterRegistry, importers_, Importer, ImporterRegistry::add(), ImporterRegistry::find(), make_importer()

### Community 41 - "ApiVersion"
Cohesion: 0.33
Nodes (4): ApiVersion, major, minor, patch

### Community 42 - "Diagnostics Counts"
Cohesion: 0.11
Nodes (13): Diagnostics, CodeCount, code, kept, total, Counts, kept, total (+5 more)

### Community 43 - "JsonValue"
Cohesion: 0.05
Nodes (42): JsonError, column, line, message, JsonLimits, max_bytes, max_depth, JsonValue (+34 more)

### Community 44 - "Edge Tessellation"
Cohesion: 0.22
Nodes (21): BSplineCurve, degree, knots, points, weights, cut(), distance_to_chord(), edge_polyline() (+13 more)

### Community 45 - "Schema"
Cohesion: 0.05
Nodes (40): Attrs::Attrs(), Reader::is(), Reader::is_view(), Reader::role(), Attr, index, owner, Schema::get() (+32 more)

### Community 46 - "Hooks: what each earlier item must leave in place so that Phase 4 is cheap"
Cohesion: 0.11
Nodes (17): M1 was the closed-form cusp test, 0.6251 um, Hook C1 and C2: a sweep is a leaf with the move index as its instance; cells record the first move that cut them, Hook C4: a strategy is a function registered by name that returns a toolpath, Hook M4: motion is expressed as tool poses over time, independent of any machine, Hook M5: curves traced on fields are a reusable result type with identity, Hook M6: accessibility is a query with a bound, not a voxel map, Hook M7: feature history as a view, sketch profiles, blends, mass properties, meshing, names for split faces, Hook P2: selections are stored as lists of PatchId, not as screen state (+9 more)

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
Cohesion: 0.13
Nodes (6): Scalar, block_with_hole(), edited(), one_of_everything(), stored(), TEST()

### Community 51 - "P2 pass criteria (22 checks)"
Cohesion: 0.08
Nodes (18): Slimmed P2: criteria 1 to 18 and 22, no Python bindings, Brute-force reference: surface samples are kept only where the composite field changes sign, Property tests on random scenes of two to eight primitives, P2 criterion 7: the sign equals the Boolean twin's at 100,000 points per model, P2 criteria 8 and 9: distance against closed forms and against brute force, P2 criterion 10: the largest error bound on the test models is at most 1 nm (a target until measured), P2 criteria 13 and 14: special positions, and the fallback, P2 criterion 16: bound-only faces never give a confident wrong answer (+10 more)

### Community 52 - "FaceSetInfo"
Cohesion: 0.08
Nodes (25): FaceSetInfo, bound_only, bounds, closed, exact, faces, id, inside_out (+17 more)

### Community 53 - "Surface and Curve Kinds"
Cohesion: 0.10
Nodes (20): CurveKind, BSpline, Circle, Ellipse, Line, Unsupported, is_exact(), SurfaceKind (+12 more)

### Community 54 - "Importer Registry Tests"
Cohesion: 0.20
Nodes (6): Seen, cancelled, finished, started, TestImporter, seen_

### Community 55 - "TEST"
Cohesion: 0.19
Nodes (6): near, import(), read_file(), spline_surface(), TEST(), with_spline_surface()

### Community 56 - "face_set.cpp"
Cohesion: 0.07
Nodes (31): FaceSet, data_, FaceSetQuery, hierarchy, rays_only, by_rays(), edge_sign(), FaceSet::eval() (+23 more)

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
Cohesion: 0.09
Nodes (18): JobProgress, fraction, stage, state, JobState, Cancelled, Failed, Queued (+10 more)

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
Cohesion: 0.12
Nodes (17): Detail, closest, distance, field, has_closest, sample, Sample, error_bound (+9 more)

### Community 68 - "Viewed"
Cohesion: 0.06
Nodes (38): html_text(), index_page(), inspect(), run(), view(), Viewed, edges, errors (+30 more)

### Community 69 - "Solid"
Cohesion: 0.06
Nodes (27): half_space(), import_step(), twin_of(), loaded(), both(), compare(), load(), only() (+19 more)

### Community 70 - "Expected Part Data"
Cohesion: 0.13
Nodes (15): XPart, angle, curves, edges, faces, length, measured, name (+7 more)

### Community 71 - "Graph"
Cohesion: 0.06
Nodes (40): Graph, next_node_, next_param_, Node, args, id, inputs, kind (+32 more)

### Community 72 - "Part"
Cohesion: 0.15
Nodes (13): Part, check, model, name, source, stated_tolerance, units, Units (+5 more)

### Community 73 - "Expected Shell Data"
Cohesion: 0.14
Nodes (14): XShell, boundary, closed, e, f, faces, genus, id (+6 more)

### Community 74 - "Job"
Cohesion: 0.13
Nodes (6): EvalJob, Job, core_, EvalJob::samples(), Job::cancel(), Job::failure()

### Community 75 - "reference.cpp"
Cohesion: 0.16
Nodes (20): evaluate(), evaluate_with(), field_range(), max_of(), min_of(), neg_of(), offset_of(), run() (+12 more)

### Community 76 - "Job Context"
Cohesion: 0.24
Nodes (5): Hook P1 and P2: engine facade, job context and command log exist from the first import; the project file has a schema version, JobContext, Share, from_, to_

### Community 77 - "TEST"
Cohesion: 0.07
Nodes (18): assembly_points(), box_of(), names(), reference(), RefPart, part, path, program (+10 more)

### Community 78 - "File Header"
Cohesion: 0.15
Nodes (11): Header, author, authorization, description, implementation_level, name, organization, originating_system (+3 more)

### Community 79 - "P1: STEP reader (own, read-only)"
Cohesion: 0.11
Nodes (18): P4 as drafted: orbit view of GPU meshes, sections, click-to-probe, error-bound heat map, deviation against an uploaded STL, a runbook, Deferred until the user says go: P4, P5, P6 and the Python bindings, Estimated total of the four steps: 14.5 to 26 hours, about $377 to $676 (estimates, not measurements), Step 1: finish P1, with the edge view (fg inspect and fg view), Step 3: finish the view, A stop report of at most 12 lines after each step, The view (fg view): one self-contained offline HTML page per model under out/view, Hook P1: the importer returns diagnostics, census, units, the assembly tree and the source entity of every face (+10 more)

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
Cohesion: 0.12
Nodes (41): Stretch, a, b, d0, d1, frame, kind, sweep (+33 more)

### Community 84 - "Parameter Value Kinds"
Cohesion: 0.17
Nodes (12): ValueKind, Binary, Derived, Enum, Integer, List, Omitted, Other (+4 more)

### Community 85 - "Ring"
Cohesion: 0.09
Nodes (22): all_diagnostics(), Box, a, b, curve, text, circle(), count_at() (+14 more)

### Community 86 - "Topology Scratch State"
Cohesion: 0.20
Nodes (8): Scratch, first_face, forward, parent, touched_edges, touched_vertices, uses, vertex_seen

### Community 87 - "Leaf"
Cohesion: 0.14
Nodes (14): Leaf, bounds, instance, kind, params, place, resource, source (+6 more)

### Community 88 - "One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which"
Cohesion: 0.18
Nodes (4): null_job_context(), NullJobContext, lower(), si_exponent()

### Community 89 - "Web Stack Licences"
Cohesion: 0.11
Nodes (18): C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH, Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft, fg probe (planned): distance, sign, face and instance id, bound and status at a point, Step 2: P2 slimmed, with slices (fg probe), TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4), cpp-httplib (MIT, planned for the service in P4), GoogleTest 1.18.0 (BSD-3-Clause, tests only), Mongoose was checked and excluded (GPL version 2 or commercial) (+10 more)

### Community 90 - "Interval"
Cohesion: 0.12
Nodes (39): Root, simple, x, abs(), certainly_less(), down(), hull(), Interval (+31 more)

### Community 91 - "fetch_refs.py"
Cohesion: 0.11
Nodes (7): main(), fetch(), main(), read_manifest(), main(), Out, main()

### Community 92 - "TEST"
Cohesion: 0.14
Nodes (15): encloses(), Exact, err_sign, exact_product(), exact_quotient(), rounded, exact_sqrt(), exact_sum() (+7 more)

### Community 93 - "DistanceClass"
Cohesion: 0.17
Nodes (15): bound_at_best(), DistanceClass, complete, inside, lipschitz, outside, DistanceKind, Exact (+7 more)

### Community 94 - "reader_test.cpp"
Cohesion: 0.17
Nodes (14): P1 pass criteria results: all twelve pass (184 of 184 tests on each compiler), 10,000 corrupted copies: no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s, P1 criterion 1: exchange-file parsing, P1 criterion 2: damaged input (10,000 randomly corrupted copies, no crash and no hang), P1 criterion 3: geometry within one unit in the last place, P1 criterion 4: units (the mm, inch and metre models agree), P1 criterion 5: topology checks (closed, oriented, genus; damaged models report their defect), P1 criterion 6: assemblies (tree and transforms, both mechanisms) (+6 more)

### Community 95 - "IAffine"
Cohesion: 0.31
Nodes (6): IAffine, c, m, then(), then_divide(), world_to_frame()

### Community 96 - "Diagnostic Record"
Cohesion: 0.22
Nodes (8): Diagnostic, code, effect, entity_id, entity_type, line, message, severity

### Community 97 - "Fuzz Test"
Cohesion: 0.24
Nodes (4): below(), corrupt(), read_file(), TEST()

### Community 98 - "Damage Records"
Cohesion: 0.22
Nodes (7): Damage, code, data, id, line, name, remain

### Community 99 - "Vec3"
Cohesion: 0.09
Nodes (37): compose(), cross(), dot(), Frame3, origin, x, y, z (+29 more)

### Community 100 - "FileInfo"
Cohesion: 0.06
Nodes (35): Assembly, components, roots, Component, children, name, part, source (+27 more)

### Community 101 - "ModelExtent"
Cohesion: 0.14
Nodes (9): ModelExtent, chord_tolerance, complete, placed_parts, solids, tight, total, visit() (+1 more)

### Community 102 - "surface_cloud"
Cohesion: 0.06
Nodes (23): at(), ball(), Case, k, shape, size, cases(), Cloud (+15 more)

### Community 103 - "Sha256"
Cohesion: 0.12
Nodes (11): Digest, Sha256, buffer_, bytes_, filled_, state_, sha256(), Sha256::block() (+3 more)

### Community 104 - "Expected Edge Data"
Cohesion: 0.25
Nodes (8): XEdge, curve, id, same, t0, t1, v0, v1

### Community 106 - "Reference"
Cohesion: 0.18
Nodes (5): Evaluator, make_reference_evaluator(), Reference, program_, threads_

### Community 107 - "XDiag"
Cohesion: 0.40
Nodes (5): XDiag, code, id, line, n

### Community 108 - "Census State"
Cohesion: 0.40
Nodes (5): State, Ignored, Reported, Unseen, Used

### Community 109 - "Context"
Cohesion: 0.21
Nodes (7): Context, stated, units, Placement, Failed, Ok, Unsupported

### Community 110 - "check.cpp"
Cohesion: 0.35
Nodes (9): P1.7: validation and measured tolerance, check(), check_shell(), number(), planar_area(), point_at(), ref(), valid() (+1 more)

### Community 111 - "NodeId"
Cohesion: 0.07
Nodes (35): NodeId, v, Shape, graph, root, compile(), part_twin(), box_between() (+27 more)

### Community 112 - "TEST_P"
Cohesion: 0.28
Nodes (5): model_names(), read_file(), read_model(), TEST_P(), update_wanted()

### Community 114 - "TEST"
Cohesion: 0.14
Nodes (7): box(), codes(), has(), kinds(), sides(), sphere(), TEST()

### Community 116 - "Kind"
Cohesion: 0.11
Nodes (19): Kind, Box, Capsule, Complement, Cone, Cylinder, Difference, FaceSet (+11 more)

### Community 117 - "TEST"
Cohesion: 0.10
Nodes (18): TEST(), random_case(), random_direction(), random_frame(), random_surface(), between(), query_points(), random_point() (+10 more)

### Community 118 - "Closest"
Cohesion: 0.08
Nodes (22): Certify, Exact, None, Witness, EvalOptions, certify, exact_budget, exact_tolerance_mm (+14 more)

### Community 119 - "P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`"
Cohesion: 0.25
Nodes (7): P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`, Pass criteria, Real files (criterion 22), Reported without a gate, Seeds, What exists, Where the tests are weaker than the spec asked, and what is not built

### Community 120 - "EvalJob::Impl"
Cohesion: 0.10
Nodes (20): Engine::evaluate(), EvalJob::EvalJob(), EvalJob::Impl, options, points, samples, scene, threads (+12 more)

### Community 121 - "Dump"
Cohesion: 0.24
Nodes (7): Dump, bytes_, edge_numbers_, hash_, next_edge_, next_vertex_, vertex_numbers_

### Community 122 - "LeafSample"
Cohesion: 0.14
Nodes (13): Instr, a, b, c, op, LeafSample, closest, face (+5 more)

### Community 123 - "probe"
Cohesion: 0.17
Nodes (15): name(), Named, face, info, occurrence, part, surface, number() (+7 more)

### Community 124 - "fg/view_page.html"
Cohesion: 0.09
Nodes (17): The page of fg view is embedded in the tool as bytes at build time, The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges, The page writes its counts and status into data attributes of the body for checks from outside, Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind, Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends, A link can open the page on one colouring and one picked edge, Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part, Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census (+9 more)

### Community 125 - "Shape"
Cohesion: 0.25
Nodes (8): Shape, Box, Capsule, Cone, Cylinder, Plane, Sphere, Torus

### Community 126 - "walk"
Cohesion: 0.25
Nodes (6): Transform, Box, max, min, placed, walk()

### Community 127 - "CensusEntry"
Cohesion: 0.09
Nodes (22): Not converted: deferred, unsupported and unknown entity types, each with its count, P1 criterion 7: nothing skipped silently (instances = used + ignored + reported), P1.9: census, accounting, diagnostics, Accounting, ignored, instances, reported, used (+14 more)

### Community 128 - "XFile"
Cohesion: 0.12
Nodes (14): expect_accounting(), expect_assembly(), expected_files(), file_label(), GeneratedFile, TEST_P(), XFile, diags (+6 more)

### Community 129 - "Sample"
Cohesion: 0.33
Nodes (5): Sample, closest, face, gradient, value

### Community 130 - "Hand"
Cohesion: 0.33
Nodes (5): Hand, k, p, shape, value

### Community 131 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.40
Nodes (4): Answer, Outcome, Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?, Source Nodes

### Community 133 - "compile.cpp"
Cohesion: 0.33
Nodes (7): finish_placement(), is_primitive(), leaf_eval(), leaf_range(), shape_of(), to_own(), to_world()

### Community 134 - "Box3"
Cohesion: 0.24
Nodes (9): Box3, hi, lo, inflate(), box_distance(), edge_box(), face_box(), grown() (+1 more)

### Community 135 - "Level"
Cohesion: 0.67
Nodes (3): Level, empty, one_line

### Community 136 - "Size"
Cohesion: 0.33
Nodes (4): Size, name, zero_ok, sizes_of()

### Community 137 - "put"
Cohesion: 0.40
Nodes (3): digest_of(), points_around(), put()

### Community 138 - "Op"
Cohesion: 0.25
Nodes (8): Op, Leaf, Max, MaxRange, Min, MinRange, Neg, Offset

### Community 139 - "FaceSet::Data"
Cohesion: 0.06
Nodes (32): FaceSet::Data, boxes, edges, exact, faces, flip, info, nodes (+24 more)

### Community 140 - "TEST"
Cohesion: 0.14
Nodes (3): codes(), ops(), TEST()

### Community 142 - "LeafKind"
Cohesion: 0.18
Nodes (11): LeafKind, Box, Capsule, Cone, Cylinder, FaceSet, Plane, Revolve (+3 more)

### Community 143 - "points"
Cohesion: 0.33
Nodes (3): bits(), points(), same_bits()

### Community 144 - "Context"
Cohesion: 0.40
Nodes (5): Context, identity, path, scale, to_local

### Community 146 - "LeafRange"
Cohesion: 0.50
Nodes (4): LeafRange, lower_ok, upper_ok, value

### Community 147 - "Range"
Cohesion: 0.67
Nodes (3): Range, hi, lo

### Community 149 - "Foot"
Cohesion: 0.33
Nodes (6): Foot, apex, distance, normal, point, side

### Community 150 - "TEST"
Cohesion: 0.06
Nodes (22): SurfaceGeom, big, frame, k, kind, r, prepare(), at() (+14 more)

### Community 151 - "Nearest"
Cohesion: 0.40
Nodes (4): Nearest, distance, point, where

### Community 152 - "Sweep"
Cohesion: 0.21
Nodes (8): Dir2, c, s, Sweep, Full, Half, Major, Minor

### Community 153 - "express_attrs.py"
Cohesion: 0.24
Nodes (10): P1.0: verify the public format sources and sample terms (entity table: 135 entities, no mismatch), cmd_check(), table_full(), cmd_show(), describe(), Entity, full_order(), main() (+2 more)

### Community 154 - "Builder"
Cohesion: 0.23
Nodes (7): Builder, edge_of, edge_ok, vertex_bad, prepare_torus(), ref(), travel()

### Community 157 - "ByteSource"
Cohesion: 0.25
Nodes (5): P1.1: core additions, B-rep data model, byte sources, ByteSource, FileSource::FileSource(), MemorySource::MemorySource(), read_all()

### Community 158 - "SliceRequest"
Cohesion: 0.18
Nodes (9): SliceRequest, height, nx, ny, plane, width, probe(), slice() (+1 more)

### Community 163 - "Edge"
Cohesion: 0.17
Nodes (12): Edge, curve, same_sense, source, t0, t1, v0, v1 (+4 more)

### Community 165 - "first"
Cohesion: 0.29
Nodes (5): first(), parse(), Parsed, diags, file

## Knowledge Gaps
- **1112 isolated node(s):** `Null`, `Bool`, `Number`, `String`, `Array` (+1107 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1688 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **13 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Reader` connect `Reader Core` to `STEP Attribute Names`, `Exchange-File Records`, `Geometry Reader`, `View Page Builder`, `Part`, `docs/OPEN_QUESTIONS.md`, `Diagnostics Counts`, `Job Context`, `Context`, `Product Readiness and Identity`, `Schema`, `Census State`, `cstdint`, `reader.cpp`, `Assembly Representation Mapping`, `TEST`, `fg/view_page.html`, `Assembly Reader`?**
  _High betweenness centrality (0.111) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Reader` (e.g. with `R3: a saved view (draughting model) places nothing` and `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields`) actually correct?**
  _`Reader` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `Null`, `Bool`, `Number` to the rest of the system?**
  _1112 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.08547008547008547 - nodes in this community are weakly interconnected._
- **Why does `Vec3` connect `Vec3` to `Sample`, `Hand`, `compile.cpp`, `Box3`, `put`, `FaceSet::Data`, `B-rep Topology Types`, `TEST`, `cstdint`, `points`, `TEST`, `Inspect Report Writer`, `Builder`, `ShellCheck`, `SliceRequest`, `Spline and Edge Tests`, `Extent`, `primitive.cpp`, `Geometry Reader`, `Edge Tessellation`, `FaceSetInfo`, `face_set.cpp`, `Core Unit Tests`, `B-spline Forms`, `API Tests`, `Detail`, `Viewed`, `Solid`, `reference.cpp`, `TEST`, `Expected Geometry Checks`, `Stretch`, `Ring`, `Interval`, `IAffine`, `surface_cloud`, `Real Files Tests`, `Reference`, `check.cpp`, `NodeId`, `TEST`, `Closest`, `EvalJob::Impl`, `Dump`, `LeafSample`, `probe`, `walk`?**
  _High betweenness centrality (0.100) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Parser` (e.g. with `Process P7: the exchange-file syntax follows a publicly hosted committee draft of the format's third edition` and `Layer 1: the exchange file (ISO 10303-21) read into a table of instances`) actually correct?**
  _`Parser` has 3 INFERRED edges - model-reasoned connections that need verification._
- **Should `STEP Attribute Names` be split into smaller, more focused modules?**
  _Cohesion score 0.023529411764705882 - nodes in this community are weakly interconnected._
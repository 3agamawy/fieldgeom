# Graph Report - fieldgeom  (2026-12-05)

## Corpus Check
- 206 files · ~300,535 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 52 file(s) not represented in the graph (top: .stp 42, .cmake 5, (none) 4)

## Summary
- 4448 nodes · 10761 edges · 182 communities (172 shown, 10 thin omitted)
- Extraction: 89% EXTRACTED · 11% INFERRED · 0% AMBIGUOUS · INFERRED: 1226 edges (avg confidence: 0.87)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `536867b9`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Parser
- STEP Attribute Names
- P3: GPU evaluation
- Explainer Pages
- Exchange-File Records
- Obtained: 53 documents, sorted by first author, each title linked to where it can be read
- interactives/index.html
- Reference documents and reading rules (brief section 11)
- report_test.cpp
- JSON Writer
- docs/OPEN_QUESTIONS.md
- harness.cpp
- Brief, Phases and Plan
- P5: freeform faces (trimmed B-spline surfaces with certified lower bounds)
- Product Readiness and Identity
- B-rep Topology Types
- TEST
- cstdint
- Graph
- IVec3
- Fixture Solid Builders
- sqr
- Assembly Representation Mapping
- FileInfo
- Parser Tests
- Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties
- .lower
- TEST
- Assembly Reader
- reader_test.cpp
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
- feature/check.cpp
- TEST
- face_set.cpp
- TEST
- PFace
- TEST
- algorithm
- write_parts
- Model
- Diagnostic Severity
- Dump
- B-spline Forms
- API Tests
- .operator()
- Viewed
- features.cpp
- Expected Part Data
- job.cpp
- Part
- Expected Shell Data
- Job
- ImportResult
- Persistent identity (patch_id): each surface patch maps back to its face and assembly instance
- fg/main.cpp
- File Header
- vector
- feature.cpp
- Expected Geometry Data
- Expected Face Loops
- Stretch
- TEST
- TEST
- TEST
- Feature
- job.cpp
- Web Stack Licences
- FaceName
- fetch_refs.py
- TEST
- DistanceClass
- reader_test.cpp
- IAffine
- Diagnostic Record
- Features
- Damage Records
- Vec3
- harness.cpp
- sqr
- express_attrs.py
- FacePoint
- Expected Edge Data
- Real Files Tests
- One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which
- XDiag
- Census State
- Context
- Status
- scene_support.h
- Occurrence
- KindRule
- TEST
- History
- Why fields, and why on the GPU: seven interactives (modelled, not measured)
- between
- RecordingJob
- P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`
- ImporterRegistry
- Eleven explainer pages, one line each on what it shows
- LeafSample
- oracle_test.cpp
- Scene
- ImportJob
- C1: cusp test and sweep tests
- FaceCheck
- XFile
- PatchId
- RefPart
- Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?
- shim.js
- compile.cpp
- Box3
- history.cpp
- Model
- Box3
- Named
- FaceSet::Data
- interactives/w11-whole-stack.html
- put
- ReferenceCount
- Share
- Tooling decisions (T1 to T12)
- must
- Truth
- load_model
- expect_part
- TEST
- TEST
- probe
- IAffine
- express_attrs.py
- Named
- .ends
- Closest
- plan_slices
- Found
- XEdge
- real_files_test.cpp
- Reader::unit_factor
- Placement
- The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn
- XSolid
- first
- FaceSetQuery
- Foot
- Sample
- Hand
- XDiag
- NOTICE.md
- Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?
- SignBy
- Nearest
- Frame3
- State
- Context
- Range
- check_view.sh

## God Nodes (most connected - your core abstractions)
1. `Reader` - 170 edges
2. `Vec3` - 131 edges
3. `Graph` - 92 edges
4. `Attrs` - 87 edges
5. `IVec3` - 75 edges
6. `Parser` - 74 edges
7. `Interval` - 69 edges
8. `JsonWriter` - 64 edges
9. `NodeId` - 61 edges
10. `Diagnostics` - 56 edges

## Surprising Connections (you probably didn't know these)
- `R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable` --rationale_for--> `Diagnostics`  [INFERRED]
  docs/DECISIONS.md → include/fieldgeom/core/diagnostic.h
- `A6: inside or outside by rays in a file with large gaps: a known limit, not a question for the user` --conceptually_related_to--> `by_rays()`  [INFERRED]
  docs/OPEN_QUESTIONS.md → src/brep/face_set.cpp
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

## Communities (182 total, 10 thin omitted)

### Community 0 - "Parser"
Cohesion: 0.09
Nodes (37): Layer 1: the exchange file (ISO 10303-21) read into a table of instances, ParseLimits, max_nesting, append_real(), append_utf8(), ExchangeFile::find(), hex_value(), is_digit() (+29 more)

### Community 1 - "STEP Attribute Names"
Cohesion: 0.02
Nodes (85): Attrs, axis, basis_curve, bound, bound_orientation, cfs_faces, circle_radius, closed_shell_element (+77 more)

### Community 2 - "P3: GPU evaluation"
Cohesion: 0.05
Nodes (42): JsonError, column, line, message, JsonLimits, max_bytes, max_depth, JsonValue (+34 more)

### Community 3 - "Explainer Pages"
Cohesion: 0.07
Nodes (41): Engine API (section 12): what product-ready from day one means in code, Field graph (section 3): nodes, parameters and ids, Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult, Layers and modules (kernel, import, product, client) and their dependency order, Module api (fg::api): engine facade, job system, importer and exporter registry, Client bindings (Python fieldgeom, P2): nanobind wrappers over the facade, Module brep (fg::brep): neutral B-rep data, topology validation, the face-set kernel, Module cache (fg::cache): spatial index interface and implementations (+33 more)

### Community 4 - "Exchange-File Records"
Cohesion: 0.04
Nodes (52): Question for the user: parametric feature history, API-first, or both?, Kill criterion after M3: stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, Milestones M0 to M7, Version 1: a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7, Reading list in priority A (read fully) and B (skim), STEP, DWG, PDF and STL import were out of scope, Step-first draft: Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it, Reading split by phase: Phase 1 papers read now, the rest when their phase begins (+44 more)

### Community 5 - "Obtained: 53 documents, sorted by first author, each title linked to where it can be read"
Cohesion: 0.05
Nodes (46): ExchangeFile, cancelled, complete, data_sections, header, header_records, id_index, instances (+38 more)

### Community 6 - "interactives/index.html"
Cohesion: 0.15
Nodes (9): Each page sits in an iframe whose height follows a message (fgH) posted through shim.js, Part three: fields through the whole stack (w11), Part two: CPU versus GPU (w06 to w10), Served by GitHub Pages from docs/ on main (docs/.nojekyll), GPU launch and copy overhead decides small jobs, Modelled race of an i7-8700K (6 cores, 8 SIMD lanes) and a GTX 1080 (2,560 lanes) rendering one field, from peak specs, Five devices compared: i7-8700K, GTX 1080, RX 9070 XT (HIP, not CUDA), RTX 5090, H200; peak specs at 40% GPU and 50% CPU efficiency, Too little work leaves most warp slots of a big chip idle (+1 more)

### Community 7 - "Reference documents and reading rules (brief section 11)"
Cohesion: 0.13
Nodes (27): Reader::loose_solids(), Reader::not_a_representation(), Reader::placement_frame(), Reader::rep_has_item(), Reader::resolve_usage(), Reader::scan_items(), Reader::curve(), Reader::direction3() (+19 more)

### Community 8 - "report_test.cpp"
Cohesion: 0.05
Nodes (27): Reader, built_as_, built_stamp_, cancelled_, component_group_, component_of_product_, contexts_, ctx_ (+19 more)

### Community 9 - "JSON Writer"
Cohesion: 0.05
Nodes (42): Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins), Assemblies: a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only, Closest point on an edge curve: line and circle in closed form, ellipse by an interval-isolated quartic, Distance to one trimmed face: the interior term (foot points) and the boundary term (edges), Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box, What the tests must show before the face set is relied on (section 4.11), Floating point (section 6.4): float64, no fast-math, outward rounding with nextafter, degenerate intervals, Transforms are folded into leaves, so evaluation never walks a transform stack (+34 more)

### Community 10 - "docs/OPEN_QUESTIONS.md"
Cohesion: 0.06
Nodes (70): Certify::Exact: a failed check escalates to a branch-and-bound closest-point search, Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992, Inverted trajectory: the swept field is the smallest tool distance over the motion, Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell, What the reading changed, and what each source contributed (section 15), Fallback and independent check: ray crossing parity; the generalized winding number is the replacement, Spatial cache (section 7): the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU, What each status promises: certified, bound-only, unknown (+62 more)

### Community 11 - "harness.cpp"
Cohesion: 0.06
Nodes (34): Attrs::Attrs(), Schema::get(), Ent, None, role, EntityInfo, ancestors, attrs (+26 more)

### Community 12 - "Brief, Phases and Plan"
Cohesion: 0.09
Nodes (33): operator+(), Vec3, x, y, z, box_distance(), by_rays(), edge_sign() (+25 more)

### Community 13 - "P5: freeform faces (trimmed B-spline surfaces with certified lower bounds)"
Cohesion: 0.11
Nodes (20): P4 as drafted: orbit view of GPU meshes, sections, click-to-probe, error-bound heat map, deviation against an uploaded STL, a runbook, Ask the user for three real files: prismatic, with fillets and chamfers, with freeform surfaces, Deferred until the user says go: P4, P5, P6 and the Python bindings, Estimated total of the four steps: 14.5 to 26 hours, about $377 to $676 (estimates, not measurements), fg probe (planned): distance, sign, face and instance id, bound and status at a point, GATE S1 (hard): step 2 starts only when the user explicitly says so, An independent check against Open CASCADE in tests only: discussed and deferred, Step 1: finish P1, with the edge view (fg inspect and fg view) (+12 more)

### Community 14 - "Product Readiness and Identity"
Cohesion: 0.07
Nodes (25): at(), ball(), Case, k, shape, size, cases(), Cloud (+17 more)

### Community 15 - "B-rep Topology Types"
Cohesion: 0.13
Nodes (31): clamp(), direction(), Params, bounds(), box_foot(), capsule_foot(), check(), cone_foot() (+23 more)

### Community 16 - "TEST"
Cohesion: 0.07
Nodes (27): JsonWriter, after_key_, Level, empty, one_line, levels_, out_, append_string() (+19 more)

### Community 17 - "cstdint"
Cohesion: 0.07
Nodes (39): Composition rules for distance classes: union, intersection, difference, offset, sweep, Distance classes (section 3.2): EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound, Deliberately left open (section 16), Mass properties as enclosures computed from ranges, Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle, Ranges (section 6.3): the leaf's own range intersected with the centre value plus or minus the rate bound, Not given yet: a stable face name across re-imports, and names for the pieces of a split face, A2: which CAD systems and STEP exporters do the customers use? (+31 more)

### Community 18 - "Graph"
Cohesion: 0.08
Nodes (23): Graph, next_node_, next_param_, NodeId, v, compile(), Graph::classify(), Graph::value() (+15 more)

### Community 19 - "IVec3"
Cohesion: 0.11
Nodes (49): certainly_less(), hull(), Interval, possibly_less(), dot(), hull(), IVec3, x (+41 more)

### Community 20 - "Fixture Solid Builders"
Cohesion: 0.08
Nodes (44): Root, simple, x, Tri, Maybe, No, Yes, cross() (+36 more)

### Community 21 - "sqr"
Cohesion: 0.23
Nodes (18): abs(), down(), is(), max(), min(), operator-(), product(), sqr() (+10 more)

### Community 22 - "Assembly Representation Mapping"
Cohesion: 0.09
Nodes (11): B4: pass criteria for P3 to P6: go on without waiting while they stay within the test plan, Working agreements (brief section 8), Brute-force reference: surface samples are kept only where the composite field changes sign, Property tests on random scenes of two to eight primitives, Brute-force reference sizes: spacing 0.02 mm, 100 scenes of 200 points, 100,000 points per imported model, P2 tests by module, Outline of the checks for P3 to P6 (not criteria yet), What an item's report contains (+3 more)

### Community 24 - "FileInfo"
Cohesion: 0.07
Nodes (27): FileInfo, application_protocol, bytes, complete, format, lines, name, originating_system (+19 more)

### Community 25 - "Parser Tests"
Cohesion: 0.06
Nodes (20): count(), data(), fresh_folder(), json_number(), load(), load_path(), Loaded, engine (+12 more)

### Community 26 - "Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties"
Cohesion: 0.21
Nodes (15): box_solid(), bracket_solid(), cone_apex_solid(), cone_bare_apex_solid(), cut_cylinder_solid(), cylinder_solid(), frustum_solid(), Geo (+7 more)

### Community 27 - ".lower"
Cohesion: 0.05
Nodes (17): basis(), by_definition(), distance_to_polyline(), Form, degree, knots, name, points (+9 more)

### Community 28 - "TEST"
Cohesion: 0.07
Nodes (29): SurfaceGeom, big, frame, k, kind, r, prepare(), at() (+21 more)

### Community 29 - "Assembly Reader"
Cohesion: 0.06
Nodes (52): Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model, Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact, Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId, Evaluation API (section 6): Sample with value, error_bound, gradient, PatchId and Status, What a result from a face set promises: certified, with rounding, in-trim and tolerance terms, Face table of an imported solid: STEP entity id, name, surface kind and geometric signature, Machine models: a chain of axes with solids that are fields; collision is query::clearance, Post-processors: one per target controller behind one interface; the G-code reader is the inverse (+44 more)

### Community 30 - "reader_test.cpp"
Cohesion: 0.15
Nodes (13): P1 pass criteria results: all twelve pass (184 of 184 tests on each compiler), 10,000 corrupted copies: no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s, P1 criterion 1: exchange-file parsing, P1 criterion 2: damaged input (10,000 randomly corrupted copies, no crash and no hang), P1 criterion 3: geometry within one unit in the last place, P1 criterion 4: units (the mm, inch and metre models agree), P1 criterion 5: topology checks (closed, oriented, genus; damaged models report their defect), P1 criterion 6: assemblies (tree and transforms, both mechanisms) (+5 more)

### Community 31 - "One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which"
Cohesion: 0.10
Nodes (23): Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token, GPU bricks and local frames (P3): data is re-expressed relative to the brick origin in float64, then rounded to FP32, Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU, Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash, The web application (section 13), Step 4: GPU speed check at equal error bound, The CUDA Toolkit is not installed; it needs approval, asked when P3 is next, Development machine: Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB (+15 more)

### Community 32 - "CLI Tests"
Cohesion: 0.11
Nodes (18): Engine::evaluate(), EvalJob::EvalJob(), EvalJob::Impl, options, points, samples, scene, threads (+10 more)

### Community 33 - "The face-set leaf (section 4): an imported solid is one leaf with the exact distance to its trimmed faces"
Cohesion: 0.07
Nodes (33): CoEdge, edge, reversed, Edge, curve, same_sense, source, t0 (+25 more)

### Community 34 - "Extent"
Cohesion: 0.09
Nodes (28): Param, id, name, value, ParamId, v, check_node(), describe() (+20 more)

### Community 35 - "primitive.cpp"
Cohesion: 0.11
Nodes (12): Hook P1 and P2: engine facade, job context and command log exist from the first import; the project file has a schema version, ApiVersion, major, minor, patch, Engine, config_, EngineConfig (+4 more)

### Community 36 - "Program"
Cohesion: 0.06
Nodes (10): Scalar, TEST(), bits(), block_with_hole(), edited(), one_of_everything(), points(), same_bits() (+2 more)

### Community 37 - "Diagnostics Test Helpers"
Cohesion: 0.12
Nodes (25): Detail, closest, distance, field, has_closest, sample, evaluate(), evaluate_with() (+17 more)

### Community 38 - "Geometry Reader"
Cohesion: 0.07
Nodes (27): built_, Group, component, part, products, reps, usage_only, Mapped (+19 more)

### Community 39 - "View Page Builder"
Cohesion: 0.08
Nodes (25): ModelCheck, extent_max, extent_min, has_extent, measured_tolerance, solids, ShellCheck, boundary_edges (+17 more)

### Community 40 - "Importer"
Cohesion: 0.11
Nodes (20): changes_sign_near(), collect(), frame_of(), has_kind(), is_primitive(), kernel_sizes(), nearest(), Placed (+12 more)

### Community 41 - "ApiVersion"
Cohesion: 0.12
Nodes (19): compose(), cstr(), dump_geo(), dump_part(), emit_solid(), lengths(), flag(), frame12() (+11 more)

### Community 42 - "Diagnostics Counts"
Cohesion: 0.07
Nodes (4): dump(), many_instances(), TEST(), wrap()

### Community 43 - "JsonValue"
Cohesion: 0.18
Nodes (13): Resources, Context, identity, path, scale, to_local, describe(), finish_placement() (+5 more)

### Community 44 - "Edge Tessellation"
Cohesion: 0.13
Nodes (28): Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census, The inspection tool: fg inspect <file> [--json], P1.11: fg inspect and its stored reports, with bounding boxes in mm, to_string(), box(), box_text(), closed(), edges_by_kind() (+20 more)

### Community 45 - "Schema"
Cohesion: 0.08
Nodes (4): data(), report_of(), some_points(), TEST()

### Community 46 - "Hooks: what each earlier item must leave in place so that Phase 4 is cheap"
Cohesion: 0.11
Nodes (7): main(), fetch(), main(), read_manifest(), main(), Out, main()

### Community 47 - "Byte Sources"
Cohesion: 0.14
Nodes (15): encloses(), Exact, err_sign, exact_product(), exact_quotient(), rounded, exact_sqrt(), exact_sum() (+7 more)

### Community 48 - "Fixture Shell Emission"
Cohesion: 0.11
Nodes (15): JobState, Cancelled, Failed, Queued, Running, Succeeded, Job::Core, cancel (+7 more)

### Community 49 - "Fixture Part Writers"
Cohesion: 0.18
Nodes (20): add(), box_void_solid(), check_solid(), cross(), curve_param(), curve_point(), curve_tangent(), div() (+12 more)

### Community 50 - "TEST"
Cohesion: 0.09
Nodes (22): all_diagnostics(), Box, a, b, curve, text, circle(), count_at() (+14 more)

### Community 51 - "Process decisions (P1 to P9)"
Cohesion: 0.08
Nodes (4): bytes_of(), random_vec(), TEST(), uniform()

### Community 52 - "FaceSetInfo"
Cohesion: 0.10
Nodes (18): Compiled, diagnostics, program, FaceSet, InstanceInfo, path, Program, bounds (+10 more)

### Community 53 - "Surface and Curve Kinds"
Cohesion: 0.16
Nodes (15): bound_at_best(), DistanceClass, complete, inside, lipschitz, outside, DistanceKind, Exact (+7 more)

### Community 54 - "feature/check.cpp"
Cohesion: 0.07
Nodes (36): CheckOptions, imported_samples, samples, sectors, seed, check(), Checker, leaves_ (+28 more)

### Community 55 - "TEST"
Cohesion: 0.07
Nodes (18): assembly_points(), box_of(), names(), reference(), RefPart, part, path, program (+10 more)

### Community 56 - "face_set.cpp"
Cohesion: 0.06
Nodes (32): The page of fg view is embedded in the tool as bytes at build time, The executable fg, from main.cpp, linked to the command library, html_text(), matrix(), The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges, The page writes its counts and status into data attributes of the body for checks from outside, Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind, Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends (+24 more)

### Community 57 - "TEST"
Cohesion: 0.09
Nodes (20): Extent, edges_not_measured, faces_beyond_edges, max, min, valid, Reach, Arc (+12 more)

### Community 58 - "PFace"
Cohesion: 0.08
Nodes (20): Diagnostic, code, effect, entity_id, entity_type, line, message, severity (+12 more)

### Community 59 - "TEST"
Cohesion: 0.05
Nodes (34): chart(), face_cloud(), FaceCloud, cover, points, full_tier(), import_step(), loop_points() (+26 more)

### Community 60 - "algorithm"
Cohesion: 0.11
Nodes (8): As built in step 2: the facade is interface 0.2.0 and there is no Project yet, EvalJob, Job, core_, LoadJob, EvalJob::samples(), Job::cancel(), Job::failure()

### Community 61 - "write_parts"
Cohesion: 0.17
Nodes (9): SceneOccurrence, child, node, parent, SceneSolid, node, part, set (+1 more)

### Community 62 - "Model"
Cohesion: 0.07
Nodes (31): Curve, frame, kind, params, source, spline, Model, curves (+23 more)

### Community 63 - "Diagnostic Severity"
Cohesion: 0.15
Nodes (11): JobContext, ImportOptions, max_bytes, ByteSource, Engine::import(), Engine::load(), ImporterRegistry::find(), build_scene() (+3 more)

### Community 64 - "Dump"
Cohesion: 0.05
Nodes (32): A6: inside or outside by rays in a file with large gaps: a known limit, not a question for the user, Two defects were found by the check on real files and fixed, each with a test of its own, Digest, Sha256, buffer_, bytes_, filled_, state_ (+24 more)

### Community 65 - "B-spline Forms"
Cohesion: 0.06
Nodes (32): FaceSet::Data, boxes, edges, exact, faces, flip, info, nodes (+24 more)

### Community 66 - "API Tests"
Cohesion: 0.13
Nodes (8): Shape, single(), Units, write_assembly(), write_parts(), single_unbalanced(), unbalance(), unbalanced_diags()

### Community 67 - ".operator()"
Cohesion: 0.10
Nodes (25): AddDatum, datum, AddNode, node, DeclareFeature, feature, RemoveDatum, id (+17 more)

### Community 68 - "Viewed"
Cohesion: 0.14
Nodes (15): LeafRange, lower_ok, upper_ok, value, intersection(), is_primitive(), leaf_eval(), leaf_range() (+7 more)

### Community 69 - "features.cpp"
Cohesion: 0.16
Nodes (18): count_of(), expect_key(), face_text(), feature_text(), features(), finding(), joined(), label() (+10 more)

### Community 70 - "Expected Part Data"
Cohesion: 0.11
Nodes (6): model_names(), read_file(), read_model(), TEST(), TEST_P(), update_wanted()

### Community 72 - "Part"
Cohesion: 0.09
Nodes (22): Not converted: deferred, unsupported and unknown entity types, each with its count, P1 criterion 7: nothing skipped silently (instances = used + ignored + reported), P1.9: census, accounting, diagnostics, Accounting, ignored, instances, reported, used (+14 more)

### Community 73 - "Expected Shell Data"
Cohesion: 0.20
Nodes (18): cross(), dot(), is_finite(), norm(), check(), check_shell(), distance_to(), number() (+10 more)

### Community 74 - "Job"
Cohesion: 0.18
Nodes (11): inverse(), pair_key(), Reader::add_occurrence(), Reader::adopt(), Reader::build_part(), Reader::component_for_group(), Reader::component_for_product(), Reader::placement_from_mapped_item() (+3 more)

### Community 75 - "ImportResult"
Cohesion: 0.08
Nodes (22): Assembly, components, roots, Component, children, name, part, source (+14 more)

### Community 76 - "Persistent identity (patch_id): each surface patch maps back to its face and assembly instance"
Cohesion: 0.12
Nodes (7): box(), codes(), has(), kinds(), sides(), sphere(), TEST()

### Community 77 - "fg/main.cpp"
Cohesion: 0.08
Nodes (13): Test bench.empty_harness: with a filter that matches nothing the harness still writes a valid document, The harness records the compiler and the build type with every run, The bench folder comes before the tests, because the harness has unit tests of its own, Project version 0.0.1, passed to the library as definitions, M0 pass criteria: a clean build and passing tests on both presets, an empty benchmark document, the format check, P1 criterion 9: fg inspect --json equals the stored report, Version, major_version (+5 more)

### Community 78 - "File Header"
Cohesion: 0.14
Nodes (6): FileSource, file_, MemorySource, bytes_, FileSource::read_at(), MemorySource::read_at()

### Community 79 - "vector"
Cohesion: 0.15
Nodes (3): Criterion 23 passes: the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused, Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one, P2 criterion 23: a saved shape reads back as the same shape

### Community 80 - "feature.cpp"
Cohesion: 0.14
Nodes (18): DatumKind, Axis, Frame, Plane, Point, count_references(), datum_arg_count(), datum_name() (+10 more)

### Community 81 - "Expected Geometry Data"
Cohesion: 0.22
Nodes (6): add_capped(), Builder, part_nodes_, part_used_, placed_, rank_

### Community 82 - "Expected Face Loops"
Cohesion: 0.11
Nodes (18): CurveKind, BSpline, Circle, Ellipse, Line, Unsupported, is_exact(), SurfaceKind (+10 more)

### Community 83 - "Stretch"
Cohesion: 0.07
Nodes (27): Kind, Box, Capsule, Complement, Cone, Cylinder, Difference, FaceSet (+19 more)

### Community 84 - "TEST"
Cohesion: 0.06
Nodes (25): both(), compare(), load(), only(), Pair, leaf, solid, twin (+17 more)

### Community 85 - "TEST"
Cohesion: 0.08
Nodes (17): Block, block, g, hole, part, block_with_hole(), TEST(), random_point() (+9 more)

### Community 86 - "TEST"
Cohesion: 0.11
Nodes (6): data(), same_bits(), status_of(), stored(), TEST(), text_of()

### Community 87 - "Feature"
Cohesion: 0.10
Nodes (21): Feature, faces, id, inputs, kind, makers, name, note (+13 more)

### Community 88 - "job.cpp"
Cohesion: 0.12
Nodes (15): expect_accounting(), expect_assembly(), expect_diagnostics(), expected_files(), file_label(), GeneratedFile, TEST_P(), XFile (+7 more)

### Community 89 - "Web Stack Licences"
Cohesion: 0.12
Nodes (16): P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`, Part 2b: fields without STEP, the shape file, Pass criteria, Pass criteria, Real files (criterion 22), Reported without a gate, Reported without a gate, Seeds (+8 more)

### Community 90 - "FaceName"
Cohesion: 0.12
Nodes (18): Face, face, owner, FaceName, number, origin, role, FaceOrigin (+10 more)

### Community 91 - "fetch_refs.py"
Cohesion: 0.20
Nodes (4): real(), extrusion(), rational_curve(), Writer

### Community 92 - "TEST"
Cohesion: 0.12
Nodes (12): PatchInfo, face, has_face, known, part, path, root, solid (+4 more)

### Community 93 - "DistanceClass"
Cohesion: 0.18
Nodes (9): Severity, Error, Info, Warning, Diagnostics::add(), Diagnostics::add_once(), Diagnostics::count(), Diagnostics::Diagnostics() (+1 more)

### Community 94 - "reader_test.cpp"
Cohesion: 0.22
Nodes (21): BSplineCurve, degree, knots, points, weights, cut(), distance_to_chord(), edge_polyline() (+13 more)

### Community 95 - "IAffine"
Cohesion: 0.12
Nodes (15): Totals, closed_solids, edges, edges_by_kind, edges_not_measured, faces, faces_beyond_edges, faces_by_kind (+7 more)

### Community 96 - "Diagnostic Record"
Cohesion: 0.16
Nodes (13): by_entity(), same_cycle(), XCoEdge, edge, reversed, XFace, id, loops (+5 more)

### Community 97 - "Features"
Cohesion: 0.12
Nodes (16): Datum, args, id, kind, name, DatumId, v, Features (+8 more)

### Community 98 - "Damage Records"
Cohesion: 0.13
Nodes (14): Viewed, edges, errors, faces, faces_not_exact, file, not_drawn, note (+6 more)

### Community 99 - "Vec3"
Cohesion: 0.22
Nodes (8): Criterion 24 passes: 9,348 and 7,503 slice samples of the two example shapes equal their probes in every bit, P2 criterion 24: every sampled slice value equals the probe at the same point, bit for bit, P2 criterion 25, the hole test: a 40 x 30 x 12 block minus a 10 mm through hole; the feature layer survives an edit, P2 criterion 26: a hole that is too wide is noticed, P2 criterion 27: names and status; a reference is never silently moved to something else, P2 criterion 28: coverage, every surface leads somewhere, P2 criterion 29, the outside check: volumes of about a dozen SolidCraft reference parts within four standard errors, Pass criteria 23 to 29 for the additions, confirmed on 2026-12-05

### Community 100 - "harness.cpp"
Cohesion: 0.05
Nodes (46): Accuracy, bound_mm, error_mm, append_key(), append_number(), append_string(), Benchmark, body (+38 more)

### Community 101 - "sqr"
Cohesion: 0.17
Nodes (10): As built in step 2: probe, closest_point, slice_points and slice, all taking the compiled program, SliceRequest, height, nx, ny, plane, width, probe() (+2 more)

### Community 102 - "express_attrs.py"
Cohesion: 0.09
Nodes (18): Process decisions (P1 to P9), D1: the text of the ISO STEP standards was not obtained; what could not be verified, Legal and licensing rules (brief section 7), Sources for the format: public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files, Layer 2: what the entities mean, a table of entity types and attribute orders, Layer 3: building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree), Not in P1: distance, sign, B-spline evaluation, display, face matching, writing STEP, Test files from our own Python script: box, cylinder, sphere, torus, cone, bracket, assembly, unit variants, damaged copies (+10 more)

### Community 103 - "FacePoint"
Cohesion: 0.20
Nodes (9): FacePoint, face, normal, on_edge, point, NearestFace, distance, face (+1 more)

### Community 104 - "Expected Edge Data"
Cohesion: 0.13
Nodes (15): XPart, angle, curves, edges, faces, length, measured, name (+7 more)

### Community 105 - "Real Files Tests"
Cohesion: 0.19
Nodes (6): near, import(), read_file(), spline_surface(), TEST(), with_spline_surface()

### Community 106 - "One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which"
Cohesion: 0.16
Nodes (5): P1.6: geometry and topology into brep::Model, Reader::bound(), Reader::face(), Reader::shell(), Reader::solid()

### Community 107 - "XDiag"
Cohesion: 0.25
Nodes (9): html_text(), index_page(), inspect(), run(), view(), A shape file has no edges to draw: the slices then give the size of the view, Largest file (5.83 MB): fg inspect --json takes 129 ms and 24.1 MB of peak memory, What exists after P1: the reader, fg inspect, fg view, the engine facade (+1 more)

### Community 108 - "Census State"
Cohesion: 0.44
Nodes (6): name(), side_of(), text_of(), vector(), write_json(), write_text()

### Community 109 - "Context"
Cohesion: 0.28
Nodes (4): below(), corrupt(), read_file(), TEST()

### Community 110 - "Status"
Cohesion: 0.11
Nodes (17): Coverage, in_features, unrecognised, State, Broken, Changed, Missing, NotChecked (+9 more)

### Community 111 - "scene_support.h"
Cohesion: 0.08
Nodes (23): Instr, a, b, c, op, LeafSample, closest, face (+15 more)

### Community 112 - "Occurrence"
Cohesion: 0.12
Nodes (15): Transform, Occurrence, component, name, source, to_parent, Placed, component (+7 more)

### Community 113 - "KindRule"
Cohesion: 0.12
Nodes (15): Expect, None, Ring, Some, KindRule, kind, meaning, needs_source (+7 more)

### Community 114 - "TEST"
Cohesion: 0.14
Nodes (14): XShell, boundary, closed, e, f, faces, genus, id (+6 more)

### Community 115 - "History"
Cohesion: 0.15
Nodes (5): History, labels_, revisions_, History::redo(), History::undo()

### Community 116 - "Why fields, and why on the GPU: seven interactives (modelled, not measured)"
Cohesion: 0.23
Nodes (7): Node kinds: primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep, The pictures in img/ are what the top README shows, taken from the pages in a headless browser, Warps of 32 points move in lockstep, so lanes wait for the slowest ray, Three timelines for drilling holes, tessellating and drawing: all on CPU, the usual split, and the kernel pushed onto the GPU, Four jobs raced, B-rep kernel on CPU against field on GPU: build the part, edit every hole, measure 1M scan points, redraw one frame, Field graph nodes: primitives, transforms, Booleans, offsets, revolved profile, imported B-rep face sets, Why fields, and why on the GPU: seven interactives (modelled, not measured)

### Community 117 - "between"
Cohesion: 0.15
Nodes (11): Header, author, authorization, description, implementation_level, name, organization, originating_system (+3 more)

### Community 118 - "RecordingJob"
Cohesion: 0.14
Nodes (10): first(), parse(), Parsed, diags, file, RecordingJob, cancel_after_, fractions (+2 more)

### Community 119 - "P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`"
Cohesion: 0.15
Nodes (12): XGeo, id, kind, o, params, x, y, z (+4 more)

### Community 120 - "ImporterRegistry"
Cohesion: 0.13
Nodes (5): ImporterRegistry, importers_, Importer, ImporterRegistry::add(), make_importer()

### Community 121 - "Eleven explainer pages, one line each on what it shows"
Cohesion: 0.21
Nodes (9): Part one: B-rep versus field (w01 to w05), Eleven explainer pages, one line each on what it shows, B-rep kernel column (Open CASCADE, Parasolid): editable B-rep, topology and NURBS, case-by-case surface intersection, Booleans rebuild topology, mostly serial CPU with healing, tessellate then render, The B-rep side changes topology as the hole moves: a second loop inside, or split edge, trimmed arc and six vertices when it crosses the edge, The field side is one function, f(p) = max(box(p), -hole(p)); moving the hole changes one number, Hover probe: the distance, which leaf decided it, and a circle of that radius that holds no surface, B-rep in 3D: 6 faces and 12 edges, 7 and 14 with the hole inside, 8 and 18 when it breaks through, Field in 3D: see-through shells at d = 0.12, 0.24 and 0.36, ray-marched in WebGL (+1 more)

### Community 122 - "LeafSample"
Cohesion: 0.17
Nodes (10): Later, as their own steps: commands that design features, recognising features on imported parts, fillets, shells, patterns, drafts and threads, Changed on 2026-12-05: GATE S1 is open; step 2 is built in parts 2a, 2b and 2c with a cost line after each, and 2d (B-spline edge curves) follows behind its own gate, Added to step 2 on 2026-12-05: part 2a (slimmed P2 with slices), 2b (fields without STEP), 2c (the feature layer), Declaring, not designing: a feature is declared on nodes or faces that exist; building and recognising features are later steps, Face names are stored as data; a name that cannot be found never falls back to the nearest face, The feature catalogue: holes, pockets, slots, steps, bosses, ribs, chamfers, fillets, patterns, shells, drafts, threads and more, Every feature has a status after every edit: ok, changed, broken, not checked, waiting or missing, Part 2c, the feature layer: records over the graph that say what a piece of geometry is; field-native, no B-rep (+2 more)

### Community 123 - "oracle_test.cpp"
Cohesion: 0.19
Nodes (8): Case, hi, id, lo, volume, file_of(), read_file(), TEST()

### Community 124 - "Scene"
Cohesion: 0.17
Nodes (11): As built in step 2: an import becomes one field, api::Scene, Scene, components, diagnostics, features, graph, import, occurrences (+3 more)

### Community 125 - "ImportJob"
Cohesion: 0.17
Nodes (9): Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core, P1.10: engine facade, importer registry, import as a job, ImportJob, JobProgress, fraction, stage, state, ImportJob::result() (+1 more)

### Community 126 - "C1: cusp test and sweep tests"
Cohesion: 0.26
Nodes (8): M1 was the closed-form cusp test, 0.6251 um, C1: cusp test and sweep tests, Expected cusp height 0.6251 um for R = 2 mm and s = 100 um, C1 proposed pass criteria: the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism, The cusp test: a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart, Expected cusp height: R - sqrt(R^2 - (s/2)^2) = 0.000625097686779504 mm, C1 status: a proposal, not approved and not due until Phase 2; the old M1 spec kept as written, P2 foundation: Interval, primitives, graph, compile, the CPU evaluator with the witness check, probe and closest point

### Community 127 - "FaceCheck"
Cohesion: 0.17
Nodes (12): FaceCheck, bound_only, checked, covered, expect, name, resolved, samples (+4 more)

### Community 128 - "XFile"
Cohesion: 0.17
Nodes (9): Certify, Exact, None, Witness, EvalOptions, certify, exact_budget, exact_tolerance_mm (+1 more)

### Community 129 - "PatchId"
Cohesion: 0.17
Nodes (10): PatchId, face, instance, node, Sample, error_bound, gradient, patch (+2 more)

### Community 130 - "RefPart"
Cohesion: 0.17
Nodes (12): ValueKind, Binary, Derived, Enum, Integer, List, Omitted, Other (+4 more)

### Community 131 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.22
Nodes (6): Seen, cancelled, finished, started, TestImporter, seen_

### Community 132 - "shim.js"
Cohesion: 0.29
Nodes (3): The outward normal at the closest point decides inside or outside; at a corner the two faces' normals are added, Faces grouped into nested boxes, split at the median along the longer side, at most four faces per box, Where the imported solid goes next: the face-set leaf and its BVH (not built yet)

### Community 133 - "compile.cpp"
Cohesion: 0.20
Nodes (8): Slices, Slice, at, axis, request, samples, list, note

### Community 134 - "Box3"
Cohesion: 0.31
Nodes (7): base64(), evaluate_slices(), put(), put_f32_up(), put_f64(), vector(), view_slices_json()

### Community 135 - "history.cpp"
Cohesion: 0.40
Nodes (6): Command, Apply, apply(), History::apply(), History::History(), type_of()

### Community 136 - "Model"
Cohesion: 0.29
Nodes (3): Model, edits, scene

### Community 137 - "Box3"
Cohesion: 0.08
Nodes (15): As built in step 2: the volume of a bound-only face is one box, FaceSet, data_, Box3, hi, lo, inflate(), edge_box() (+7 more)

### Community 138 - "Named"
Cohesion: 0.10
Nodes (20): FaceSetInfo, bound_only, bounds, closed, exact, faces, id, inside_out (+12 more)

### Community 139 - "FaceSet::Data"
Cohesion: 0.11
Nodes (19): Leaf, bounds, instance, kind, params, place, resource, source (+11 more)

### Community 141 - "put"
Cohesion: 0.20
Nodes (8): Status, BoundOnly, Certified, Unknown, to_string(), digest_of(), points_around(), put()

### Community 142 - "ReferenceCount"
Cohesion: 0.33
Nodes (5): ReferenceCount, by_name, missing, not_found, waiting

### Community 143 - "Share"
Cohesion: 0.29
Nodes (3): Share, from_, to_

### Community 144 - "Tooling decisions (T1 to T12)"
Cohesion: 0.07
Nodes (26): C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH, Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft, TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4), cpp-httplib (MIT, planned for the service in P4), GoogleTest 1.18.0 (BSD-3-Clause, tests only), Mongoose was checked and excluded (GPL version 2 or commercial), nanobind (BSD-3-Clause, planned for the Python bindings in P2), nlohmann/json (MIT, planned for the service and the project file) (+18 more)

### Community 145 - "must"
Cohesion: 0.43
Nodes (4): block_with_hole(), compiled(), must(), plate_with_two_holes()

### Community 147 - "load_model"
Cohesion: 0.53
Nodes (3): edited(), load_model(), text_of()

### Community 148 - "expect_part"
Cohesion: 0.31
Nodes (10): expect_geometry(), expect_part(), expect_vec(), is_zero(), scale_of(), within_ulp(), XV3, x (+2 more)

### Community 150 - "TEST"
Cohesion: 0.22
Nodes (9): As built in step 2b: the canonical JSON document is the shape file; diff and the store for imported data are not built yet, Serialization: one canonical JSON document that always produces the same bytes, Part 2b: fields without STEP, the shape file; 321 of 321 tests pass on both compilers, Part 2b, fields without STEP: a shape file that fg probe and fg view accept; it is the graph's own canonical JSON, Part 2b is done: a shape can be written as a file without STEP; fg probe and fg view take a shape file, Shape, features, graph (+1 more)

### Community 151 - "probe"
Cohesion: 0.53
Nodes (3): number(), probe(), read_points()

### Community 152 - "IAffine"
Cohesion: 0.18
Nodes (12): Placement, back, g, identity, stretch, to_local, IAffine, c (+4 more)

### Community 153 - "express_attrs.py"
Cohesion: 0.18
Nodes (8): codes(), Damage, code, data, id, line, name, remain

### Community 154 - "Named"
Cohesion: 0.18
Nodes (9): Named, face, feature, info, node, occurrence, owner, part (+1 more)

### Community 155 - ".ends"
Cohesion: 0.25
Nodes (8): Shape, Box, Capsule, Cone, Cylinder, Plane, Sphere, Torus

### Community 156 - "Closest"
Cohesion: 0.25
Nodes (8): Closest, distance, error_bound, found, patch, point, point_error, status

### Community 157 - "plan_slices"
Cohesion: 0.40
Nodes (4): A slice has four layers: distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown), The read-out under the pointer: point, distance, error bound, status, and the part and face or the graph node that is nearest, Slices: cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them, plan_slices()

### Community 158 - "Found"
Cohesion: 0.40
Nodes (5): Found, ByName, Missing, NotFound, Waiting

### Community 159 - "XEdge"
Cohesion: 0.25
Nodes (8): XEdge, curve, id, same, t0, t1, v0, v1

### Community 160 - "real_files_test.cpp"
Cohesion: 0.12
Nodes (6): Real files (criterion 22): 0 disagreements between the sign and the ray count, P1 criterion 12: every real file under samples/ loads, P2 criterion 22: on real files the normal rule agrees with ray parity, FileSource::FileSource(), MemorySource::MemorySource(), The tests are told where samples/ and the test data live

### Community 161 - "Reader::unit_factor"
Cohesion: 0.39
Nodes (3): lower(), Reader::unit_factor(), si_exponent()

### Community 162 - "Placement"
Cohesion: 0.50
Nodes (4): Placement, Failed, Ok, Unsupported

### Community 163 - "The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn"
Cohesion: 0.25
Nodes (6): Measured on the 37 public files: 9.2% of the edges are B-splines and 1,478 of 7,987 faces (18.5%) are not exact yet, Faces: 46.8% cylinder, 30.3% plane, 11.6% cone, 4.6% torus, 3.9% sphere, 2.9% B-spline. Edges: 50.9% line, 38.7% circle, 9.2% B-spline, 1,478 faces (18.5%) are not exact yet: on a B-spline surface or bounded by a B-spline edge, The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn, One reader fault was found on the real files and fixed: a saved view was read as an assembly placement, Views of the public files: 6 loaded fully, 30 partly, 1 has no solid (tessellated geometry only)

### Community 164 - "XSolid"
Cohesion: 0.29
Nodes (7): XSolid, box_max, box_min, has_box, id, name, shells

### Community 166 - "FaceSetQuery"
Cohesion: 0.67
Nodes (3): FaceSetQuery, hierarchy, rays_only

### Community 167 - "Foot"
Cohesion: 0.33
Nodes (6): Foot, apex, distance, normal, point, side

### Community 168 - "Sample"
Cohesion: 0.33
Nodes (5): Sample, closest, face, gradient, value

### Community 169 - "Hand"
Cohesion: 0.33
Nodes (5): Hand, k, p, shape, value

### Community 170 - "XDiag"
Cohesion: 0.33
Nodes (5): XDiag, code, id, line, n

### Community 172 - "Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?"
Cohesion: 0.40
Nodes (4): Answer, Outcome, Q: Why does JobContext link the GPU plan and thesis check to the parser, the reader and the engine facade?, Source Nodes

### Community 173 - "SignBy"
Cohesion: 0.40
Nodes (5): SignBy, Features, None, Rays, Surface

### Community 174 - "Nearest"
Cohesion: 0.40
Nodes (4): Nearest, distance, point, where

### Community 175 - "Frame3"
Cohesion: 0.08
Nodes (30): Dir2, c, s, Stretch, a, b, d0, d1 (+22 more)

### Community 176 - "State"
Cohesion: 0.40
Nodes (5): State, Ignored, Reported, Unseen, Used

### Community 180 - "Context"
Cohesion: 0.50
Nodes (3): Context, stated, units

### Community 183 - "Range"
Cohesion: 0.67
Nodes (3): Range, hi, lo

## Knowledge Gaps
- **1265 isolated node(s):** `file`, `page`, `status`, `note`, `parts` (+1260 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1921 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **10 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Vec3` connect `Brief, Phases and Plan` to `XFile`, `PatchId`, `Box3`, `Reference documents and reading rules (brief section 11)`, `Box3`, `Named`, `put`, `Product Readiness and Identity`, `B-rep Topology Types`, `Graph`, `IVec3`, `Fixture Solid Builders`, `expect_part`, `probe`, `.lower`, `Closest`, `TEST`, `reader_test.cpp`, `CLI Tests`, `Program`, `Diagnostics Test Helpers`, `View Page Builder`, `Sample`, `Hand`, `Importer`, `Edge Tessellation`, `Schema`, `Frame3`, `TEST`, `Process decisions (P1 to P9)`, `TEST`, `TEST`, `TEST`, `Model`, `Dump`, `B-spline Forms`, `Viewed`, `Expected Shell Data`, `TEST`, `TEST`, `reader_test.cpp`, `sqr`, `FacePoint`, `Census State`, `scene_support.h`, `Occurrence`?**
  _High betweenness centrality (0.079) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `Reader` (e.g. with `R3: a saved view (draughting model) places nothing` and `S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields`) actually correct?**
  _`Reader` has 3 INFERRED edges - model-reasoned connections that need verification._
- **What connects `file`, `page`, `status` to the rest of the system?**
  _1265 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Parser` be split into smaller, more focused modules?**
  _Cohesion score 0.08547008547008547 - nodes in this community are weakly interconnected._
- **Why does `Reader` connect `report_test.cpp` to `STEP Attribute Names`, `Explainer Pages`, `Obtained: 53 documents, sorted by first author, each title linked to where it can be read`, `Reference documents and reading rules (brief section 11)`, `harness.cpp`, `string`, `FileInfo`, `Reader::unit_factor`, `Placement`, `The public files (33 NIST, 4 STEPcode): 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn`, `Geometry Reader`, `State`, `Context`, `PFace`, `Diagnostic Severity`, `Job`, `ImportResult`, `express_attrs.py`, `Real Files Tests`, `One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which`?**
  _High betweenness centrality (0.070) - this node is a cross-community bridge._
- **Are the 9 inferred relationships involving `Graph` (e.g. with `write_json()` and `write_text()`) actually correct?**
  _`Graph` has 9 INFERRED edges - model-reasoned connections that need verification._
- **Should `STEP Attribute Names` be split into smaller, more focused modules?**
  _Cohesion score 0.023529411764705882 - nodes in this community are weakly interconnected._
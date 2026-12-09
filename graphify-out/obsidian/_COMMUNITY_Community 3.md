---
type: community
members: 74
---

# Community 3

**Members:** 74 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A project is saved as canonical JSON plus resources named by content hash]] - concept - docs/ARCHITECTURE.md
- [[Added to step 2 on 2026-12-05 part 2a (slimmed P2 with slices), 2b (fields without STEP), 2c (the feature layer)]] - concept - docs/specs/P2.md
- [[As built in step 2b the canonical JSON document is the shape file; diff and the store for imported data are not built yet]] - concept - docs/ARCHITECTURE.md
- [[Client bindings (Python fieldgeom, P2) nanobind wrappers over the facade]] - concept - docs/ARCHITECTURE.md
- [[Client cli (fg executable, P1)]] - concept - docs/ARCHITECTURE.md
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - concept - docs/ARCHITECTURE.md
- [[Client web (TypeScript browser UI, P4) uses the service protocol only]] - concept - docs/ARCHITECTURE.md
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - rationale - docs/ARCHITECTURE.md
- [[Data-model sketches of later records Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan]] - concept - docs/PRODUCT_ROADMAP.md
- [[Edits are commands on the field graph (undo, redo, history)]] - concept - docs/PROJECT_BRIEF.md
- [[Engine API (section 12) what product-ready from day one means in code]] - concept - docs/ARCHITECTURE.md
- [[Every record refers to geometry by node id or PatchId, never by a copy]] - rationale - docs/PRODUCT_ROADMAP.md
- [[Field graph (section 3) nodes, parameters and ids]] - concept - docs/ARCHITECTURE.md
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - rationale - docs/DECISIONS.md
- [[H7 an imported solid is named in a shape file by its content id, and its data is not stored yet]] - rationale - docs/DECISIONS.md
- [[Hook P4 a versioned service protocol; picking returns PatchId and ElementRef; the UI keeps no model state]] - concept - docs/PRODUCT_ROADMAP.md
- [[Importers and exporters are plugins behind interfaces]] - concept - docs/PROJECT_BRIEF.md
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - concept - docs/ARCHITECTURE.md
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - concept - docs/ARCHITECTURE.md
- [[L15 a new module, feature (fgfeature), above eval and beside query in the layering]] - rationale - docs/DECISIONS.md
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - rationale - docs/ARCHITECTURE.md
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - concept - docs/ARCHITECTURE.md
- [[Long-running work runs as cancellable jobs with progress]] - concept - docs/PROJECT_BRIEF.md
- [[Module api (fgapi) engine facade, job system, importer and exporter registry]] - concept - docs/ARCHITECTURE.md
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - concept - docs/ARCHITECTURE.md
- [[Module cache (fgcache) spatial index interface and implementations]] - concept - docs/ARCHITECTURE.md
- [[Module compile (fgcompile) lowering a graph to a program (tape)]] - concept - docs/ARCHITECTURE.md
- [[Module core (fg) vectors, transforms, Interval, ids, diagnostics, job context]] - concept - docs/ARCHITECTURE.md
- [[Module eval (fgeval) evaluator interface, CPU reference backend, certificates]] - concept - docs/ARCHITECTURE.md
- [[Module feature (fgfeature, new in step 2c) the state of every feature and the coverage of the surfaces, worked out from the field; the feature records themselves are in graph]] - concept - docs/ARCHITECTURE.md
- [[Module gpu (fggpu, P3) CUDA backend]] - concept - docs/ARCHITECTURE.md
- [[Module graph (fggraph) nodes, parameters, editing, validation, distance classes, serialization, diff; from step 2c the feature records, the commands and their history]] - concept - docs/ARCHITECTURE.md
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - concept - docs/ARCHITECTURE.md
- [[Module mesh (fgmesh, first version in P4) feature-preserving extraction]] - concept - docs/ARCHITECTURE.md
- [[Module prim (fgprim) one kernel per primitive]] - concept - docs/ARCHITECTURE.md
- [[Module project (fgproject) project model, commands, revisions, stored resources]] - concept - docs/ARCHITECTURE.md
- [[Module query (fgquery) probe, closest point, casts, slices, clearance, deviation, mass properties]] - concept - docs/ARCHITECTURE.md
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - rationale - docs/ARCHITECTURE.md
- [[Module step (fgstep, P1) ISO 10303-21 parser, entity mapping, units, assembly tree]] - concept - docs/ARCHITECTURE.md
- [[Module sweep (fgsweep, Phase 2) tool profile, motion, sweep methods]] - concept - docs/ARCHITECTURE.md
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - rationale - docs/ARCHITECTURE.md
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - rationale - docs/PROJECT_BRIEF.md
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - concept - apps/fg/view_page.html
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - concept - docs/specs/P1.md
- [[P4 upload and viewer, the first client of the engine API]] - concept - docs/PROJECT_BRIEF.md
- [[Part 2b is done a shape can be written as a file without STEP; fg probe and fg view take a shape file]] - concept - docs/TASKS.md
- [[Part 2b, fields without STEP a shape file that fg probe and fg view accept; it is the graph's own canonical JSON]] - concept - docs/specs/P2.md
- [[Part 2b, weaker than asked and not built no store for imported data, empty model tables in the page, fg inspect takes STEP only, no diff]] - concept - docs/reports/P2.md
- [[Part 2b fields without STEP, the shape file; 321 of 321 tests pass on both compilers]] - concept - docs/reports/P2.md
- [[Product-ready from day one the engine and the app are separate]] - rationale - docs/PROJECT_BRIEF.md
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - concept - docs/ARCHITECTURE.md
- [[Project model Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors]] - concept - docs/PROJECT_BRIEF.md
- [[Q2.1 Setups (the stock may be the result of the previous setup)]] - concept - docs/PRODUCT_ROADMAP.md
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - rationale - docs/DECISIONS.md
- [[Results of a job do not depend on scheduling or on the number of threads]] - rationale - docs/ARCHITECTURE.md
- [[S1 the project lives in its own folder fieldgeom with namespace fg]] - rationale - docs/DECISIONS.md
- [[S2 modules and dependency order as in ARCHITECTURE section 2]] - rationale - docs/DECISIONS.md
- [[S3 the graph is an immutable value; an edit returns a new version]] - rationale - docs/DECISIONS.md
- [[S4 line endings are LF, enforced by .gitattributes]] - rationale - docs/DECISIONS.md
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - rationale - docs/DECISIONS.md
- [[S6 every change to a project is a command that produces a new immutable revision]] - rationale - docs/DECISIONS.md
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - rationale - docs/DECISIONS.md
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - rationale - docs/DECISIONS.md
- [[S9 imported data is stored beside the project by content hash, not inside the graph]] - rationale - docs/DECISIONS.md
- [[STL is the second importer (P4) a triangle mesh is a face set of planar faces]] - concept - docs/ARCHITECTURE.md
- [[Serialization one canonical JSON document that always produces the same bytes]] - concept - docs/ARCHITECTURE.md
- [[Service interface (section 12.6) versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash]] - concept - docs/ARCHITECTURE.md
- [[Stable, versioned engine API (C++, Python, service interface)]] - concept - docs/PROJECT_BRIEF.md
- [[Structure decisions (S1 to S9)]] - concept - docs/DECISIONS.md
- [[Test layering which module may include which]] - concept - tests/CMakeLists.txt
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - rationale - docs/ARCHITECTURE.md
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - rationale - docs/ARCHITECTURE.md
- [[U19 step 2 also gets fields without STEP and a feature layer]] - rationale - docs/DECISIONS.md
- [[What stays fixed from Phase 1 to Phase 4 seven properties of the engine]] - concept - docs/PRODUCT_ROADMAP.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_3
SORT file.name ASC
```

## Connections to other communities
- 13 edges to [[_COMMUNITY_Community 47]]
- 9 edges to [[_COMMUNITY_Community 168]]
- 9 edges to [[_COMMUNITY_Community 9]]
- 8 edges to [[_COMMUNITY_Community 204]]
- 7 edges to [[_COMMUNITY_Community 87]]
- 7 edges to [[_COMMUNITY_Community 78]]
- 5 edges to [[_COMMUNITY_Community 36]]
- 4 edges to [[_COMMUNITY_Community 2]]
- 4 edges to [[_COMMUNITY_Community 5]]
- 4 edges to [[_COMMUNITY_Community 33]]
- 3 edges to [[_COMMUNITY_Community 35]]
- 3 edges to [[_COMMUNITY_Community 38]]
- 3 edges to [[_COMMUNITY_Community 225]]
- 3 edges to [[_COMMUNITY_Community 92]]
- 3 edges to [[_COMMUNITY_Community 96]]
- 2 edges to [[_COMMUNITY_Community 62]]
- 2 edges to [[_COMMUNITY_Community 185]]
- 2 edges to [[_COMMUNITY_Community 265]]
- 2 edges to [[_COMMUNITY_Community 88]]
- 2 edges to [[_COMMUNITY_Community 31]]
- 1 edge to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Community 50]]
- 1 edge to [[_COMMUNITY_Community 32]]
- 1 edge to [[_COMMUNITY_Community 21]]
- 1 edge to [[_COMMUNITY_Community 54]]
- 1 edge to [[_COMMUNITY_Community 331]]
- 1 edge to [[_COMMUNITY_Community 152]]
- 1 edge to [[_COMMUNITY_Community 201]]
- 1 edge to [[_COMMUNITY_Community 329]]

## Top bridge nodes
- [[P4 upload and viewer, the first client of the engine API]] - degree 23, connects to 6 communities
- [[What stays fixed from Phase 1 to Phase 4 seven properties of the engine]] - degree 8, connects to 4 communities
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - degree 7, connects to 4 communities
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - degree 26, connects to 3 communities
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - degree 9, connects to 3 communities
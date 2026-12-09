---
type: community
members: 87
---

# Community 3

**Members:** 87 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A project is saved as canonical JSON plus resources named by content hash]] - concept - docs/ARCHITECTURE.md
- [[As built in step 2b the canonical JSON document is the shape file; diff and the store for imported data are not built yet]] - concept - docs/ARCHITECTURE.md
- [[CertifyExact a failed check escalates to a branch-and-bound closest-point search]] - concept - docs/ARCHITECTURE.md
- [[Client bindings (Python fieldgeom, P2) nanobind wrappers over the facade]] - concept - docs/ARCHITECTURE.md
- [[Client cli (fg executable, P1)]] - concept - docs/ARCHITECTURE.md
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - concept - docs/ARCHITECTURE.md
- [[Client web (TypeScript browser UI, P4) uses the service protocol only]] - concept - docs/ARCHITECTURE.md
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - rationale - docs/ARCHITECTURE.md
- [[Data-model sketches of later records Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan]] - concept - docs/PRODUCT_ROADMAP.md
- [[Drawing generation views from patch-id changes, sections as 2D fields, dimensions attached by PatchId]] - concept - docs/ARCHITECTURE.md
- [[Edits are commands on the field graph (undo, redo, history)]] - concept - docs/PROJECT_BRIEF.md
- [[Engine API (section 12) what product-ready from day one means in code]] - concept - docs/ARCHITECTURE.md
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - concept - docs/ARCHITECTURE.md
- [[Every record refers to geometry by node id or PatchId, never by a copy]] - rationale - docs/PRODUCT_ROADMAP.md
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[Field graph (section 3) nodes, parameters and ids]] - concept - docs/ARCHITECTURE.md
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - rationale - docs/DECISIONS.md
- [[H7 an imported solid is named in a shape file by its content id, and its data is not stored yet]] - rationale - docs/DECISIONS.md
- [[Hook P4 a versioned service protocol; picking returns PatchId and ElementRef; the UI keeps no model state]] - concept - docs/PRODUCT_ROADMAP.md
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - rationale - docs/ARCHITECTURE.md
- [[Importers and exporters are plugins behind interfaces]] - concept - docs/PROJECT_BRIEF.md
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - concept - docs/ARCHITECTURE.md
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - concept - docs/ARCHITECTURE.md
- [[L15 a new module, feature (fgfeature), above eval and beside query in the layering]] - rationale - docs/DECISIONS.md
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - rationale - docs/ARCHITECTURE.md
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - concept - docs/ARCHITECTURE.md
- [[Long-running work runs as cancellable jobs with progress]] - concept - docs/PROJECT_BRIEF.md
- [[Mass properties as enclosures computed from ranges]] - concept - docs/ARCHITECTURE.md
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
- [[P2 criteria 1 to 6 (foundation) intervals enclose, kernels, lower bound, declared classes, Booleans and offsets, witness check]] - concept - docs/specs/P2.md
- [[P4 upload and viewer, the first client of the engine API]] - concept - docs/PROJECT_BRIEF.md
- [[Part 2b, weaker than asked and not built no store for imported data, empty model tables in the page, fg inspect takes STEP only, no diff]] - concept - docs/reports/P2.md
- [[Pipeline importers, project, graph, compile to a program (flat tape), evaluator, spatial cache, queries]] - concept - docs/ARCHITECTURE.md
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - concept - docs/ARCHITECTURE.md
- [[Product-ready from day one the engine and the app are separate]] - rationale - docs/PROJECT_BRIEF.md
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - concept - docs/ARCHITECTURE.md
- [[Project model Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors]] - concept - docs/PROJECT_BRIEF.md
- [[Q2.1 Setups (the stock may be the result of the previous setup)]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.1 Inspection plan]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.2 Probe paths]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.3 Deviation reports]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.4 Output for measuring machines]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5 CMM inspection]] - concept - docs/PROJECT_BRIEF.md
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - concept - docs/ARCHITECTURE.md
- [[Queries closest point, ray and sphere cast, engagement volume, collision, clearance]] - concept - docs/PROJECT_BRIEF.md
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - concept - docs/ARCHITECTURE.md
- [[S1 the project lives in its own folder fieldgeom with namespace fg]] - rationale - docs/DECISIONS.md
- [[S2 modules and dependency order as in ARCHITECTURE section 2]] - rationale - docs/DECISIONS.md
- [[S3 the graph is an immutable value; an edit returns a new version]] - rationale - docs/DECISIONS.md
- [[S4 line endings are LF, enforced by .gitattributes]] - rationale - docs/DECISIONS.md
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - rationale - docs/DECISIONS.md
- [[S6 every change to a project is a command that produces a new immutable revision]] - rationale - docs/DECISIONS.md
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - rationale - docs/DECISIONS.md
- [[S9 imported data is stored beside the project by content hash, not inside the graph]] - rationale - docs/DECISIONS.md
- [[STL is the second importer (P4) a triangle mesh is a face set of planar faces]] - concept - docs/ARCHITECTURE.md
- [[Serialization one canonical JSON document that always produces the same bytes]] - concept - docs/ARCHITECTURE.md
- [[Service interface (section 12.6) versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash]] - concept - docs/ARCHITECTURE.md
- [[Stable, versioned engine API (C++, Python, service interface)]] - concept - docs/PROJECT_BRIEF.md
- [[Structure decisions (S1 to S9)]] - concept - docs/DECISIONS.md
- [[Test layering which module may include which]] - concept - tests/CMakeLists.txt
- [[The API is batch-first arrays in, arrays out]] - rationale - docs/ARCHITECTURE.md
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - rationale - docs/ARCHITECTURE.md
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - rationale - docs/ARCHITECTURE.md
- [[The design in one page every solid is a field, and the graph of fields is the model]] - rationale - docs/ARCHITECTURE.md
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - rationale - docs/ARCHITECTURE.md
- [[The fourteen positions that needed approval]] - concept - docs/ARCHITECTURE.md
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - concept - docs/ARCHITECTURE.md
- [[What a result from a face set promises certified, with rounding, in-trim and tolerance terms]] - concept - docs/ARCHITECTURE.md
- [[What stays fixed from Phase 1 to Phase 4 seven properties of the engine]] - concept - docs/PRODUCT_ROADMAP.md
- [[docsARCHITECTURE]] - document - docs/ARCHITECTURE.md
- [[testsCMakeLists.txt]] - document - tests/CMakeLists.txt

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_3
SORT file.name ASC
```

## Connections to other communities
- 25 edges to [[_COMMUNITY_Community 2]]
- 22 edges to [[_COMMUNITY_Community 67]]
- 15 edges to [[_COMMUNITY_Community 47]]
- 14 edges to [[_COMMUNITY_Community 78]]
- 13 edges to [[_COMMUNITY_Community 168]]
- 7 edges to [[_COMMUNITY_Community 200]]
- 6 edges to [[_COMMUNITY_Community 204]]
- 6 edges to [[_COMMUNITY_Community 5]]
- 6 edges to [[_COMMUNITY_Community 36]]
- 5 edges to [[_COMMUNITY_Community 289]]
- 5 edges to [[_COMMUNITY_Community 284]]
- 4 edges to [[_COMMUNITY_Community 87]]
- 4 edges to [[_COMMUNITY_Community 133]]
- 3 edges to [[_COMMUNITY_Community 40]]
- 3 edges to [[_COMMUNITY_Community 83]]
- 2 edges to [[_COMMUNITY_Community 266]]
- 2 edges to [[_COMMUNITY_Community 88]]
- 2 edges to [[_COMMUNITY_Community 225]]
- 1 edge to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Community 80]]
- 1 edge to [[_COMMUNITY_Community 84]]
- 1 edge to [[_COMMUNITY_Community 21]]
- 1 edge to [[_COMMUNITY_Community 35]]
- 1 edge to [[_COMMUNITY_Community 331]]
- 1 edge to [[_COMMUNITY_Community 33]]
- 1 edge to [[_COMMUNITY_Community 149]]
- 1 edge to [[_COMMUNITY_Community 310]]
- 1 edge to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Community 31]]
- 1 edge to [[_COMMUNITY_Community 311]]

## Top bridge nodes
- [[docsARCHITECTURE]] - degree 21, connects to 7 communities
- [[P4 upload and viewer, the first client of the engine API]] - degree 23, connects to 6 communities
- [[The fourteen positions that needed approval]] - degree 15, connects to 6 communities
- [[testsCMakeLists.txt]] - degree 7, connects to 5 communities
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - degree 10, connects to 4 communities
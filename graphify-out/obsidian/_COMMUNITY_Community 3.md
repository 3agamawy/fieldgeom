---
type: community
members: 72
---

# Community 3

**Members:** 72 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A project is saved as canonical JSON plus resources named by content hash]] - concept - docs/ARCHITECTURE.md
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
- [[GoogleTest cases are discovered by CTest and labelled unit]] - concept - tests/CMakeLists.txt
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
- [[P1.0 verify the public format sources and sample terms (entity table 135 entities, no mismatch)]] - concept - docs/TASKS.md
- [[P1.12 real files (37 public files and two of the user's)]] - concept - docs/TASKS.md
- [[P1.2 exchange-file parser, tests first]] - concept - docs/TASKS.md
- [[P1.3 damaged-input and random-corruption tests]] - concept - docs/TASKS.md
- [[P1.4 test-file generator and the 38 generated models]] - concept - docs/TASKS.md
- [[P1.7 validation and measured tolerance]] - concept - docs/TASKS.md
- [[P1.8 assemblies]] - concept - docs/TASKS.md
- [[P1 STEP reader (own, read-only)]] - concept - docs/PROJECT_BRIEF.md
- [[P4 upload and viewer, the first client of the engine API]] - concept - docs/PROJECT_BRIEF.md
- [[Part 2b, weaker than asked and not built no store for imported data, empty model tables in the page, fg inspect takes STEP only, no diff]] - concept - docs/reports/P2.md
- [[Product-ready from day one the engine and the app are separate]] - rationale - docs/PROJECT_BRIEF.md
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - concept - docs/ARCHITECTURE.md
- [[Project model Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors]] - concept - docs/PROJECT_BRIEF.md
- [[Results of a job do not depend on scheduling or on the number of threads]] - rationale - docs/ARCHITECTURE.md
- [[S1 the project lives in its own folder fieldgeom with namespace fg]] - rationale - docs/DECISIONS.md
- [[S2 modules and dependency order as in ARCHITECTURE section 2]] - rationale - docs/DECISIONS.md
- [[S3 the graph is an immutable value; an edit returns a new version]] - rationale - docs/DECISIONS.md
- [[S4 line endings are LF, enforced by .gitattributes]] - rationale - docs/DECISIONS.md
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - rationale - docs/DECISIONS.md
- [[S6 every change to a project is a command that produces a new immutable revision]] - rationale - docs/DECISIONS.md
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - rationale - docs/DECISIONS.md
- [[S9 imported data is stored beside the project by content hash, not inside the graph]] - rationale - docs/DECISIONS.md
- [[STL is the second importer (P4) a triangle mesh is a face set of planar faces]] - concept - docs/ARCHITECTURE.md
- [[Service interface (section 12.6) versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash]] - concept - docs/ARCHITECTURE.md
- [[Stable, versioned engine API (C++, Python, service interface)]] - concept - docs/PROJECT_BRIEF.md
- [[Structure decisions (S1 to S9)]] - concept - docs/DECISIONS.md
- [[T4 property tests use a small in-house seeded generator]] - rationale - docs/DECISIONS.md
- [[Test layering which module may include which]] - concept - tests/CMakeLists.txt
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - concept - docs/specs/TEST_PLAN.md
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - rationale - docs/ARCHITECTURE.md
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - rationale - docs/ARCHITECTURE.md
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - rationale - docs/ARCHITECTURE.md
- [[What stays fixed from Phase 1 to Phase 4 seven properties of the engine]] - concept - docs/PRODUCT_ROADMAP.md
- [[testsCMakeLists.txt]] - document - tests/CMakeLists.txt

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_3
SORT file.name ASC
```

## Connections to other communities
- 17 edges to [[_COMMUNITY_Community 33]]
- 13 edges to [[_COMMUNITY_Community 92]]
- 10 edges to [[_COMMUNITY_Community 168]]
- 8 edges to [[_COMMUNITY_Community 204]]
- 7 edges to [[_COMMUNITY_Community 78]]
- 6 edges to [[_COMMUNITY_Community 47]]
- 6 edges to [[_COMMUNITY_Community 9]]
- 5 edges to [[_COMMUNITY_Community 36]]
- 4 edges to [[_COMMUNITY_Community 88]]
- 4 edges to [[_COMMUNITY_Community 173]]
- 4 edges to [[_COMMUNITY_Community 2]]
- 4 edges to [[_COMMUNITY_Community 284]]
- 3 edges to [[_COMMUNITY_Community 5]]
- 2 edges to [[_COMMUNITY_Community 21]]
- 2 edges to [[_COMMUNITY_Community 185]]
- 2 edges to [[_COMMUNITY_Community 87]]
- 2 edges to [[_COMMUNITY_Community 38]]
- 2 edges to [[_COMMUNITY_Community 84]]
- 2 edges to [[_COMMUNITY_Community 314]]
- 1 edge to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Community 50]]
- 1 edge to [[_COMMUNITY_Community 32]]
- 1 edge to [[_COMMUNITY_Community 54]]
- 1 edge to [[_COMMUNITY_Community 331]]
- 1 edge to [[_COMMUNITY_Community 152]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Community 117]]
- 1 edge to [[_COMMUNITY_Community 149]]
- 1 edge to [[_COMMUNITY_Community 169]]
- 1 edge to [[_COMMUNITY_Community 109]]
- 1 edge to [[_COMMUNITY_Community 225]]
- 1 edge to [[_COMMUNITY_Community 81]]
- 1 edge to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Community 267]]
- 1 edge to [[_COMMUNITY_Community 7]]
- 1 edge to [[_COMMUNITY_Community 62]]

## Top bridge nodes
- [[P1 STEP reader (own, read-only)]] - degree 29, connects to 14 communities
- [[P4 upload and viewer, the first client of the engine API]] - degree 23, connects to 7 communities
- [[testsCMakeLists.txt]] - degree 7, connects to 5 communities
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - degree 9, connects to 4 communities
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - degree 8, connects to 4 communities
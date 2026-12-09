---
type: community
members: 76
---

# Community 3

**Members:** 76 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A project is saved as canonical JSON plus resources named by content hash]] - concept - docs/ARCHITECTURE.md
- [[Added to step 2 on 2026-12-05 part 2a (slimmed P2 with slices), 2b (fields without STEP), 2c (the feature layer)]] - concept - docs/specs/P2.md
- [[An edit passes three converters on the translated side and none on the field side]] - rationale - docs/interactives/w11-whole-stack.html
- [[As built in step 2b the canonical JSON document is the shape file; diff and the store for imported data are not built yet]] - concept - docs/ARCHITECTURE.md
- [[C4 the Mazak machine control options and sample programs are needed for Q3]] - concept - docs/OPEN_QUESTIONS.md
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - concept - docs/ARCHITECTURE.md
- [[Client web (TypeScript browser UI, P4) uses the service protocol only]] - concept - docs/ARCHITECTURE.md
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - rationale - docs/ARCHITECTURE.md
- [[Data-model sketches of later records Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan]] - concept - docs/PRODUCT_ROADMAP.md
- [[Drawing generation views from patch-id changes, sections as 2D fields, dimensions attached by PatchId]] - concept - docs/ARCHITECTURE.md
- [[Edits are commands on the field graph (undo, redo, history)]] - concept - docs/PROJECT_BRIEF.md
- [[Engine API (section 12) what product-ready from day one means in code]] - concept - docs/ARCHITECTURE.md
- [[Every answer names the STEP face that produced it]] - concept - docs/interactives/w03-face-set.html
- [[Every record refers to geometry by node id or PatchId, never by a copy]] - rationale - docs/PRODUCT_ROADMAP.md
- [[Face table of an imported solid STEP entity id, name, surface kind and geometric signature]] - concept - docs/ARCHITECTURE.md
- [[Field graph (section 3) nodes, parameters and ids]] - concept - docs/ARCHITECTURE.md
- [[First post-processor target Mazak ISO on a VARIAXIS 630-5X with an M640M]] - concept - docs/PROJECT_BRIEF.md
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - rationale - docs/DECISIONS.md
- [[H7 an imported solid is named in a shape file by its content id, and its data is not stored yet]] - rationale - docs/DECISIONS.md
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P4 a versioned service protocol; picking returns PatchId and ElementRef; the UI keeps no model state]] - concept - docs/PRODUCT_ROADMAP.md
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - rationale - docs/ARCHITECTURE.md
- [[Importers and exporters are plugins behind interfaces]] - concept - docs/PROJECT_BRIEF.md
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - concept - docs/ARCHITECTURE.md
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - concept - docs/ARCHITECTURE.md
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - rationale - docs/ARCHITECTURE.md
- [[Long-running work runs as cancellable jobs with progress]] - concept - docs/PROJECT_BRIEF.md
- [[Machine models a chain of axes with solids that are fields; collision is queryclearance]] - concept - docs/ARCHITECTURE.md
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - rationale - docs/ARCHITECTURE.md
- [[P4 upload and viewer, the first client of the engine API]] - concept - docs/PROJECT_BRIEF.md
- [[Part 2b is done a shape can be written as a file without STEP; fg probe and fg view take a shape file]] - concept - docs/TASKS.md
- [[Part 2b, fields without STEP a shape file that fg probe and fg view accept; it is the graph's own canonical JSON]] - concept - docs/specs/P2.md
- [[Part 2b, weaker than asked and not built no store for imported data, empty model tables in the page, fg inspect takes STEP only, no diff]] - concept - docs/reports/P2.md
- [[Part 2b fields without STEP, the shape file; 321 of 321 tests pass on both compilers]] - concept - docs/reports/P2.md
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - rationale - docs/PROJECT_BRIEF.md
- [[Post-processors one per target controller behind one interface; the G-code reader is the inverse]] - concept - docs/ARCHITECTURE.md
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - concept - docs/ARCHITECTURE.md
- [[Product-ready from day one the engine and the app are separate]] - rationale - docs/PROJECT_BRIEF.md
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - concept - docs/ARCHITECTURE.md
- [[Project model Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors]] - concept - docs/PROJECT_BRIEF.md
- [[Q2.5 Machine models kinematics, travel limits, collision]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q3.1 Post-processor framework]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q3.2 Mazak ISO post]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q3.3 Verifying the emitted G-code]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q3.4 Posts for our own controllers]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q3 output, post-processors and G-code for our own controllers]] - concept - docs/PROJECT_BRIEF.md
- [[Q4.1 Views and sections]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.2 Dimensions and annotations]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.3 Drawing output (DXF and PDF)]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4 drawings and 2D import]] - concept - docs/PROJECT_BRIEF.md
- [[Q5.1 Inspection plan]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.2 Probe paths]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.3 Deviation reports]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.4 Output for measuring machines]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5 CMM inspection]] - concept - docs/PROJECT_BRIEF.md
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - concept - docs/ARCHITECTURE.md
- [[Queries closest point, ray and sphere cast, engagement volume, collision, clearance]] - concept - docs/PROJECT_BRIEF.md
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - rationale - docs/DECISIONS.md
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
- [[Serialization one canonical JSON document that always produces the same bytes]] - concept - docs/ARCHITECTURE.md
- [[Service interface (section 12.6) versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash]] - concept - docs/ARCHITECTURE.md
- [[Stable, versioned engine API (C++, Python, service interface)]] - concept - docs/PROJECT_BRIEF.md
- [[Structure decisions (S1 to S9)]] - concept - docs/DECISIONS.md
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - rationale - docs/ARCHITECTURE.md
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - rationale - docs/ARCHITECTURE.md
- [[The field graph is the design model parametric, editable, serializable, diffable]] - rationale - docs/PROJECT_BRIEF.md
- [[What stays fixed from Phase 1 to Phase 4 seven properties of the engine]] - concept - docs/PRODUCT_ROADMAP.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_3
SORT file.name ASC
```

## Connections to other communities
- 13 edges to [[_COMMUNITY_Community 2]]
- 13 edges to [[_COMMUNITY_Community 47]]
- 12 edges to [[_COMMUNITY_Community 108]]
- 12 edges to [[_COMMUNITY_Community 204]]
- 10 edges to [[_COMMUNITY_Community 168]]
- 10 edges to [[_COMMUNITY_Community 5]]
- 9 edges to [[_COMMUNITY_Community 33]]
- 7 edges to [[_COMMUNITY_Community 9]]
- 6 edges to [[_COMMUNITY_Community 78]]
- 5 edges to [[_COMMUNITY_Community 36]]
- 4 edges to [[_COMMUNITY_Community 88]]
- 3 edges to [[_COMMUNITY_Community 169]]
- 2 edges to [[_COMMUNITY_Community 255]]
- 2 edges to [[_COMMUNITY_Community 185]]
- 1 edge to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Community 50]]
- 1 edge to [[_COMMUNITY_Community 32]]
- 1 edge to [[_COMMUNITY_Community 21]]
- 1 edge to [[_COMMUNITY_Community 54]]
- 1 edge to [[_COMMUNITY_Community 331]]
- 1 edge to [[_COMMUNITY_Community 152]]
- 1 edge to [[_COMMUNITY_Community 219]]
- 1 edge to [[_COMMUNITY_Community 109]]
- 1 edge to [[_COMMUNITY_Community 31]]
- 1 edge to [[_COMMUNITY_Community 7]]

## Top bridge nodes
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - degree 14, connects to 7 communities
- [[P4 upload and viewer, the first client of the engine API]] - degree 23, connects to 6 communities
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - degree 19, connects to 6 communities
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - degree 13, connects to 5 communities
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - degree 9, connects to 5 communities
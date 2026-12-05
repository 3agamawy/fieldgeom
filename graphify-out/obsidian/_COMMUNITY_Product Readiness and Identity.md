---
type: community
members: 49
---

# Product Readiness and Identity

**Members:** 49 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 17
- [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]]: 12
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 10
- [[docsDECISIONS|docs/DECISIONS.md]]: 4
- [[docsCOST_PLAN|docs/COST_PLAN.md]]: 1
- [[docsENVIRONMENT|docs/ENVIRONMENT.md]]: 1
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 1
- [[archivePROJECT_BRIEF_v2_step_first_draft|docs/archive/PROJECT_BRIEF_v2_step_first_draft.md]]: 1
- [[interactivesw03-face-set.html|docs/interactives/w03-face-set.html]]: 1
- [[specsP2|docs/specs/P2.md]]: 1
<!-- context:end -->

## Members
- [[A project is saved as canonical JSON plus resources named by content hash]] - concept - docs/ARCHITECTURE.md
- [[B2 Node.js with npm install, before P4]] - concept - docs/OPEN_QUESTIONS.md
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - rationale - docs/ARCHITECTURE.md
- [[Data-model sketches of later records Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan]] - concept - docs/PRODUCT_ROADMAP.md
- [[Deferred until the user says go P4, P5, P6 and the Python bindings]] - concept - docs/COST_PLAN.md
- [[Drawing generation views from patch-id changes, sections as 2D fields, dimensions attached by PatchId]] - concept - docs/ARCHITECTURE.md
- [[Edits are commands on the field graph (undo, redo, history)]] - concept - docs/PROJECT_BRIEF.md
- [[Engine API (section 12) what product-ready from day one means in code]] - concept - docs/ARCHITECTURE.md
- [[Every answer names the STEP face that produced it]] - concept - docs/interactives/w03-face-set.html
- [[Every record refers to geometry by node id or PatchId, never by a copy]] - rationale - docs/PRODUCT_ROADMAP.md
- [[Face table of an imported solid STEP entity id, name, surface kind and geometric signature]] - concept - docs/ARCHITECTURE.md
- [[Field graph (section 3) nodes, parameters and ids]] - concept - docs/ARCHITECTURE.md
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P4 a versioned service protocol; picking returns PatchId and FeatureRef; the UI keeps no model state]] - concept - docs/PRODUCT_ROADMAP.md
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - rationale - docs/ARCHITECTURE.md
- [[Importers and exporters are plugins behind interfaces]] - concept - docs/PROJECT_BRIEF.md
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - concept - docs/ARCHITECTURE.md
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - concept - docs/ARCHITECTURE.md
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - rationale - docs/ARCHITECTURE.md
- [[Long-running work runs as cancellable jobs with progress]] - concept - docs/PROJECT_BRIEF.md
- [[Node.js and npm are not installed; needed for P4]] - concept - docs/ENVIRONMENT.md
- [[P2 criterion 12 face and instance identity equals the brute-force nearest face]] - concept - docs/specs/P2.md
- [[P4 as drafted orbit view of GPU meshes, sections, click-to-probe, error-bound heat map, deviation against an uploaded STL, a runbook]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[P4 upload and viewer, the first client of the engine API]] - concept - docs/PROJECT_BRIEF.md
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - rationale - docs/PROJECT_BRIEF.md
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - concept - docs/ARCHITECTURE.md
- [[Product-ready from day one the engine and the app are separate]] - rationale - docs/PROJECT_BRIEF.md
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - concept - docs/ARCHITECTURE.md
- [[Project model Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors]] - concept - docs/PROJECT_BRIEF.md
- [[Q2.1 Setups (the stock may be the result of the previous setup)]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.1 Views and sections]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.2 Dimensions and annotations]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.3 Drawing output (DXF and PDF)]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.4 DXF, DWG and PDF import]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4 drawings and 2D import]] - concept - docs/PROJECT_BRIEF.md
- [[Q5.1 Inspection plan]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q5.3 Deviation reports]] - concept - docs/PRODUCT_ROADMAP.md
- [[Results of a job do not depend on scheduling or on the number of threads]] - rationale - docs/ARCHITECTURE.md
- [[S3 the graph is an immutable value; an edit returns a new version]] - rationale - docs/DECISIONS.md
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - rationale - docs/DECISIONS.md
- [[S6 every change to a project is a command that produces a new immutable revision]] - rationale - docs/DECISIONS.md
- [[S9 imported data is stored beside the project by content hash, not inside the graph]] - rationale - docs/DECISIONS.md
- [[STL is the second importer (P4) a triangle mesh is a face set of planar faces]] - concept - docs/ARCHITECTURE.md
- [[Serialization one canonical JSON document that always produces the same bytes]] - concept - docs/ARCHITECTURE.md
- [[Service interface (section 12.6) versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash]] - concept - docs/ARCHITECTURE.md
- [[Stable, versioned engine API (C++, Python, service interface)]] - concept - docs/PROJECT_BRIEF.md
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - rationale - docs/ARCHITECTURE.md
- [[The field graph is the design model parametric, editable, serializable, diffable]] - rationale - docs/PROJECT_BRIEF.md
- [[What stays fixed from Phase 1 to Phase 4 seven properties of the engine]] - concept - docs/PRODUCT_ROADMAP.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Product_Readiness_and_Identity
SORT file.name ASC
```

## Connections to other communities
- 13 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 13 edges to [[_COMMUNITY_Community 18]]
- 11 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 10 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 8 edges to [[_COMMUNITY_Reference Rules and Papers]]
- 6 edges to [[_COMMUNITY_Community 10]]
- 6 edges to [[_COMMUNITY_Explainer Pages]]
- 4 edges to [[_COMMUNITY_Community 121]]
- 3 edges to [[_COMMUNITY_Reading List Papers]]
- 2 edges to [[_COMMUNITY_Importer Interface]]
- 2 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 2 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 2 edges to [[_COMMUNITY_Web Stack Licences]]
- 1 edge to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_Diagnostic Record]]
- 1 edge to [[_COMMUNITY_Job Progress]]
- 1 edge to [[_COMMUNITY_Engine Import Jobs]]
- 1 edge to [[_COMMUNITY_Job Context]]
- 1 edge to [[_COMMUNITY_Engine Facade]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Community 61]]
- 1 edge to [[_COMMUNITY_Community 94]]
- 1 edge to [[_COMMUNITY_View Page Builder]]

## Top bridge nodes
- [[P4 upload and viewer, the first client of the engine API]] - degree 23, connects to 8 communities
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - degree 19, connects to 6 communities
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - degree 13, connects to 4 communities
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - degree 9, connects to 4 communities
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - degree 8, connects to 4 communities
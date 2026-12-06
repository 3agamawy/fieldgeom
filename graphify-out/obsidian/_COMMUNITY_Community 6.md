---
type: community
members: 67
---

# Community 6

**Members:** 67 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[3D-native, no 2D slicing]] - rationale - docs/PROJECT_BRIEF.md
- [[A project is saved as canonical JSON plus resources named by content hash]] - concept - docs/ARCHITECTURE.md
- [[ADF  brick cache (sparse adaptive structure, derived)]] - concept - docs/PROJECT_BRIEF.md
- [[Ask before copying third-party code or adopting a constraining licence; prefer permissive ones]] - rationale - docs/PROJECT_BRIEF.md
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - concept - docs/ARCHITECTURE.md
- [[Client web (TypeScript browser UI, P4) uses the service protocol only]] - concept - docs/ARCHITECTURE.md
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - rationale - docs/ARCHITECTURE.md
- [[Data-model sketches of later records Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan]] - concept - docs/PRODUCT_ROADMAP.md
- [[Decisions already made (brief section 2)]] - concept - docs/PROJECT_BRIEF.md
- [[Deferred until the user says go P4, P5, P6 and the Python bindings]] - concept - docs/COST_PLAN.md
- [[Design principles]] - concept - README.md
- [[Edits are commands on the field graph (undo, redo, history)]] - concept - docs/PROJECT_BRIEF.md
- [[Engine API (section 12) what product-ready from day one means in code]] - concept - docs/ARCHITECTURE.md
- [[Evaluation API value, gradient, error_bound, patch_id and status (certified, bound-only, unknown)]] - concept - docs/PROJECT_BRIEF.md
- [[Every record refers to geometry by node id or PatchId, never by a copy]] - rationale - docs/PRODUCT_ROADMAP.md
- [[Every result carries an error bound]] - rationale - docs/PROJECT_BRIEF.md
- [[Face table of an imported solid STEP entity id, name, surface kind and geometric signature]] - concept - docs/ARCHITECTURE.md
- [[Field graph (section 3) nodes, parameters and ids]] - concept - docs/ARCHITECTURE.md
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[H7 an imported solid is named in a shape file by its content id, and its data is not stored yet]] - rationale - docs/DECISIONS.md
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P4 a versioned service protocol; picking returns PatchId and ElementRef; the UI keeps no model state]] - concept - docs/PRODUCT_ROADMAP.md
- [[Importers and exporters are plugins behind interfaces]] - concept - docs/PROJECT_BRIEF.md
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - concept - docs/ARCHITECTURE.md
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - concept - docs/ARCHITECTURE.md
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - rationale - docs/ARCHITECTURE.md
- [[Long-running work runs as cancellable jobs with progress]] - concept - docs/PROJECT_BRIEF.md
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - rationale - docs/ARCHITECTURE.md
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - rationale - docs/DECISIONS.md
- [[P2 criterion 15 file tolerance, the bound holds on perturbed models]] - concept - docs/specs/P2.md
- [[P4 as drafted orbit view of GPU meshes, sections, click-to-probe, error-bound heat map, deviation against an uploaded STL, a runbook]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[P4 upload and viewer, the first client of the engine API]] - concept - docs/PROJECT_BRIEF.md
- [[Part 2b, weaker than asked and not built no store for imported data, empty model tables in the page, fg inspect takes STEP only, no diff]] - concept - docs/reports/P2.md
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - rationale - docs/PROJECT_BRIEF.md
- [[Product-ready from day one the engine and the app are separate]] - rationale - docs/PROJECT_BRIEF.md
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - concept - docs/ARCHITECTURE.md
- [[Project model Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors]] - concept - docs/PROJECT_BRIEF.md
- [[Q4.4 DXF, DWG and PDF import]] - concept - docs/PRODUCT_ROADMAP.md
- [[Results of a job do not depend on scheduling or on the number of threads]] - rationale - docs/ARCHITECTURE.md
- [[S1 the project lives in its own folder fieldgeom with namespace fg]] - rationale - docs/DECISIONS.md
- [[S2 modules and dependency order as in ARCHITECTURE section 2]] - rationale - docs/DECISIONS.md
- [[S3 the graph is an immutable value; an edit returns a new version]] - rationale - docs/DECISIONS.md
- [[S4 line endings are LF, enforced by .gitattributes]] - rationale - docs/DECISIONS.md
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - rationale - docs/DECISIONS.md
- [[S6 every change to a project is a command that produces a new immutable revision]] - rationale - docs/DECISIONS.md
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - rationale - docs/DECISIONS.md
- [[S9 imported data is stored beside the project by content hash, not inside the graph]] - rationale - docs/DECISIONS.md
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - rationale - docs/PROJECT_BRIEF.md
- [[STEP, DWG, PDF and STL import were out of scope]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[STL is the second importer (P4) a triangle mesh is a face set of planar faces]] - concept - docs/ARCHITECTURE.md
- [[Service interface (section 12.6) versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash]] - concept - docs/ARCHITECTURE.md
- [[Sign convention warning several papers use positive inside]] - concept - docs/refs/READING_LIST.md
- [[Sign convention negative inside (union = min)]] - rationale - docs/PROJECT_BRIEF.md
- [[Source of truth analytic composite fields]] - rationale - docs/PROJECT_BRIEF.md
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - concept - docs/PROJECT_BRIEF.md
- [[Stable, versioned engine API (C++, Python, service interface)]] - concept - docs/PROJECT_BRIEF.md
- [[Structure decisions (S1 to S9)]] - concept - docs/DECISIONS.md
- [[Technical requirements (brief section 3)]] - concept - docs/PROJECT_BRIEF.md
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - rationale - docs/ARCHITECTURE.md
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - concept - docs/specs/P2.md
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - rationale - docs/ARCHITECTURE.md
- [[The field graph is the design model parametric, editable, serializable, diffable]] - rationale - docs/PROJECT_BRIEF.md
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - rationale - docs/ARCHITECTURE.md
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - concept - apps/fg/view_page.html
- [[Units millimetres internally, STEP units converted on import]] - rationale - docs/PROJECT_BRIEF.md
- [[What stays fixed from Phase 1 to Phase 4 seven properties of the engine]] - concept - docs/PRODUCT_ROADMAP.md
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - concept - docs/interactives/w01-stack.html

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_6
SORT file.name ASC
```

## Connections to other communities
- 13 edges to [[_COMMUNITY_Community 18]]
- 11 edges to [[_COMMUNITY_Community 5]]
- 11 edges to [[_COMMUNITY_Community 64]]
- 10 edges to [[_COMMUNITY_Community 17]]
- 10 edges to [[_COMMUNITY_Explainer Pages]]
- 9 edges to [[_COMMUNITY_Community 2]]
- 8 edges to [[_COMMUNITY_Community 10]]
- 8 edges to [[_COMMUNITY_Community 25]]
- 6 edges to [[_COMMUNITY_Community 0]]
- 6 edges to [[_COMMUNITY_Community 121]]
- 6 edges to [[_COMMUNITY_Community 32]]
- 5 edges to [[_COMMUNITY_Community 43]]
- 3 edges to [[_COMMUNITY_B-spline Forms]]
- 2 edges to [[_COMMUNITY_Community 169]]
- 2 edges to [[_COMMUNITY_Community 109]]
- 2 edges to [[_COMMUNITY_Community 148]]
- 2 edges to [[_COMMUNITY_Community 40]]
- 1 edge to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Geometry Reader]]
- 1 edge to [[_COMMUNITY_Community 156]]
- 1 edge to [[_COMMUNITY_Exchange-File Records]]
- 1 edge to [[_COMMUNITY_Community 45]]
- 1 edge to [[_COMMUNITY_Community 58]]
- 1 edge to [[_COMMUNITY_Community 158]]
- 1 edge to [[_COMMUNITY_Community 110]]
- 1 edge to [[_COMMUNITY_Community 68]]
- 1 edge to [[_COMMUNITY_Community 133]]
- 1 edge to [[_COMMUNITY_Fixture Shell Emission]]
- 1 edge to [[_COMMUNITY_Community 95]]

## Top bridge nodes
- [[P4 upload and viewer, the first client of the engine API]] - degree 23, connects to 8 communities
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - degree 19, connects to 6 communities
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - degree 9, connects to 6 communities
- [[Technical requirements (brief section 3)]] - degree 8, connects to 6 communities
- [[Decisions already made (brief section 2)]] - degree 15, connects to 3 communities
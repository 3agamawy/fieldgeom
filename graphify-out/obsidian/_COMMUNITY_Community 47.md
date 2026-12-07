---
type: community
members: 50
---

# Community 47

**Members:** 50 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A2 which CAD systems and STEP exporters do the customers use]] - concept - docs/OPEN_QUESTIONS.md
- [[ADF  brick cache (sparse adaptive structure, derived)]] - concept - docs/PROJECT_BRIEF.md
- [[B4 pass criteria for P3 to P6 go on without waiting while they stay within the test plan]] - concept - docs/OPEN_QUESTIONS.md
- [[C3 the NanoVDB licence is Apache 2.0; nothing is built on it]] - concept - docs/OPEN_QUESTIONS.md
- [[C4 simple toolpath generators on the field]] - concept - docs/PROJECT_BRIEF.md
- [[C5 matching faces between two exports of the same part]] - concept - docs/OPEN_QUESTIONS.md
- [[D2 four reference papers are still missing; none blocks a decision in Phase 1 or 2]] - concept - docs/OPEN_QUESTIONS.md
- [[D3 the review of libfive and nTop is still owed before M7]] - concept - docs/OPEN_QUESTIONS.md
- [[Deliberately left open (section 16)]] - concept - docs/ARCHITECTURE.md
- [[Design principles]] - concept - README.md
- [[Drawing generation views from patch-id changes, sections as 2D fields, dimensions attached by PatchId]] - concept - docs/ARCHITECTURE.md
- [[Every record refers to geometry by node id or PatchId, never by a copy]] - rationale - docs/PRODUCT_ROADMAP.md
- [[Face table of an imported solid STEP entity id, name, surface kind and geometric signature]] - concept - docs/ARCHITECTURE.md
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[Hook C4 a strategy is a function registered by name that returns a toolpath]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M4 motion is expressed as tool poses over time, independent of any machine]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M5 curves traced on fields are a reusable result type with identity]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M6 accessibility is a query with a bound, not a voxel map]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M7 feature history as a view, sketch profiles, blends, mass properties, meshing, names for split faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P1 the importer returns diagnostics, census, units, the assembly tree and the source entity of every face]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P5 B-spline faces become evaluated faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P6 the census of real files and the data to match faces between two exports]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - rationale - docs/PRODUCT_ROADMAP.md
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - rationale - docs/ARCHITECTURE.md
- [[Keeter 2018 Implicit kernels for solid modeling (libfive talk slides)]] - paper - docs/refs/READING_LIST.md
- [[M7 CAD modeling layer]] - concept - docs/PROJECT_BRIEF.md
- [[Mass properties as enclosures computed from ranges]] - concept - docs/ARCHITECTURE.md
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - concept - docs/ARCHITECTURE.md
- [[Not given yet a stable face name across re-imports, and names for the pieces of a split face]] - concept - docs/ARCHITECTURE.md
- [[Outline of the checks for P3 to P6 (not criteria yet)]] - concept - docs/specs/TEST_PLAN.md
- [[P2 criterion 12 face and instance identity equals the brute-force nearest face]] - concept - docs/specs/P2.md
- [[P6 hardening on real files]] - concept - docs/PROJECT_BRIEF.md
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - rationale - docs/PROJECT_BRIEF.md
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - concept - docs/ARCHITECTURE.md
- [[Q1.1 Feature tree]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q1.3 Features extrude, revolve, hole, pattern, shell, blends]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.1 Views and sections]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.2 Dimensions and annotations]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.3 Drawing output (DXF and PDF)]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4 drawings and 2D import]] - concept - docs/PROJECT_BRIEF.md
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - concept - docs/ARCHITECTURE.md
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - rationale - docs/PROJECT_BRIEF.md
- [[STEP, DWG, PDF and STL import were out of scope]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Source of truth analytic composite fields]] - rationale - docs/PROJECT_BRIEF.md
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - concept - docs/PROJECT_BRIEF.md
- [[U12 naming of faces that an edit splits or merges is done in M7]] - rationale - docs/DECISIONS.md
- [[docsOPEN_QUESTIONS]] - document - docs/OPEN_QUESTIONS.md
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - concept - docs/interactives/w01-stack.html
- [[libfive and nTop no certified distance bound and no persistent identity found (weak evidence)]] - concept - docs/refs/READING_LIST.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_47
SORT file.name ASC
```

## Connections to other communities
- 25 edges to [[_COMMUNITY_Community 2]]
- 21 edges to [[_COMMUNITY_Community 26]]
- 18 edges to [[_COMMUNITY_Community 24]]
- 17 edges to [[_COMMUNITY_Community 16]]
- 14 edges to [[_COMMUNITY_Community 3]]
- 9 edges to [[_COMMUNITY_Community 97]]
- 5 edges to [[_COMMUNITY_Community 5]]
- 4 edges to [[_COMMUNITY_Community 96]]
- 2 edges to [[_COMMUNITY_Community 36]]
- 2 edges to [[_COMMUNITY_Community 38]]
- 2 edges to [[_COMMUNITY_Community 43]]
- 1 edge to [[_COMMUNITY_Community 128]]
- 1 edge to [[_COMMUNITY_Community 133]]
- 1 edge to [[_COMMUNITY_Community 188]]

## Top bridge nodes
- [[docsOPEN_QUESTIONS]] - degree 19, connects to 8 communities
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - degree 19, connects to 7 communities
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - degree 16, connects to 6 communities
- [[P6 hardening on real files]] - degree 11, connects to 5 communities
- [[M7 CAD modeling layer]] - degree 19, connects to 4 communities
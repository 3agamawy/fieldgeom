---
type: community
members: 32
---

# Community 106

**Members:** 32 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[3D-native, no 2D slicing]] - rationale - docs/PROJECT_BRIEF.md
- [[A4 what the user's approved covers]] - concept - docs/OPEN_QUESTIONS.md
- [[ADF  brick cache (sparse adaptive structure, derived)]] - concept - docs/PROJECT_BRIEF.md
- [[CLAUDE]] - document - CLAUDE.md
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - rationale - docs/PROJECT_BRIEF.md
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - rationale - docs/ARCHITECTURE.md
- [[Decisions already made (brief section 2)]] - concept - docs/PROJECT_BRIEF.md
- [[Design principles]] - concept - README.md
- [[Deterministic, seeded, no hidden global state]] - rationale - docs/PROJECT_BRIEF.md
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - concept - docs/ARCHITECTURE.md
- [[Evaluation API value, gradient, error_bound, patch_id and status (certified, bound-only, unknown)]] - concept - docs/PROJECT_BRIEF.md
- [[Every answer names the STEP face that produced it]] - concept - docs/interactives/w03-face-set.html
- [[Every result carries an error bound]] - rationale - docs/PROJECT_BRIEF.md
- [[Face table of an imported solid STEP entity id, name, surface kind and geometric signature]] - concept - docs/ARCHITECTURE.md
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[GATE 0 stop after the section 9 documents; ARCHITECTURE is not approved until the user says so]] - concept - docs/PROJECT_BRIEF.md
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - concept - docs/PRODUCT_ROADMAP.md
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - rationale - docs/ARCHITECTURE.md
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - concept - docs/specs/P2.md
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - rationale - docs/PROJECT_BRIEF.md
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - rationale - docs/PROJECT_BRIEF.md
- [[STEP, DWG, PDF and STL import were out of scope]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Sign convention warning several papers use positive inside]] - concept - docs/refs/READING_LIST.md
- [[Sign convention negative inside (union = min)]] - rationale - docs/PROJECT_BRIEF.md
- [[Source of truth analytic composite fields]] - rationale - docs/PROJECT_BRIEF.md
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - concept - docs/PROJECT_BRIEF.md
- [[Technical requirements (brief section 3)]] - concept - docs/PROJECT_BRIEF.md
- [[U15 GATE 0 passed on 2026-12-03; approved covers ARCHITECTURE and the P1 and P2 pass criteria]] - rationale - docs/DECISIONS.md
- [[Units millimetres internally, STEP units converted on import]] - rationale - docs/PROJECT_BRIEF.md
- [[What each status promises certified, bound-only, unknown]] - concept - docs/ARCHITECTURE.md
- [[docsARCHITECTURE]] - document - docs/ARCHITECTURE.md
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - concept - docs/interactives/w01-stack.html

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_106
SORT file.name ASC
```

## Connections to other communities
- 27 edges to [[_COMMUNITY_Community 26]]
- 14 edges to [[_COMMUNITY_Community 3]]
- 14 edges to [[_COMMUNITY_Community 2]]
- 11 edges to [[_COMMUNITY_Community 28]]
- 9 edges to [[_COMMUNITY_Community 16]]
- 8 edges to [[_COMMUNITY_Community 24]]
- 8 edges to [[_COMMUNITY_Community 5]]
- 6 edges to [[_COMMUNITY_Community 47]]
- 6 edges to [[_COMMUNITY_Community 96]]
- 5 edges to [[_COMMUNITY_Community 38]]
- 2 edges to [[_COMMUNITY_Community 43]]
- 1 edge to [[_COMMUNITY_Community 11]]

## Top bridge nodes
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - degree 19, connects to 8 communities
- [[docsARCHITECTURE]] - degree 20, connects to 6 communities
- [[CLAUDE]] - degree 15, connects to 6 communities
- [[Technical requirements (brief section 3)]] - degree 8, connects to 5 communities
- [[Decisions already made (brief section 2)]] - degree 15, connects to 4 communities
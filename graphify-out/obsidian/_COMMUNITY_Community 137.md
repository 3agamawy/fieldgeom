---
type: community
members: 33
---

# Community 137

**Members:** 33 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[3D-native, no 2D slicing]] - rationale - docs/PROJECT_BRIEF.md
- [[ADF  brick cache (sparse adaptive structure, derived)]] - concept - docs/PROJECT_BRIEF.md
- [[Decisions already made (brief section 2)]] - concept - docs/PROJECT_BRIEF.md
- [[Design principles]] - concept - README.md
- [[Face table of an imported solid STEP entity id, name, surface kind and geometric signature]] - concept - docs/ARCHITECTURE.md
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[Hook M4 motion is expressed as tool poses over time, independent of any machine]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M5 curves traced on fields are a reusable result type with identity]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M6 accessibility is a query with a bound, not a voxel map]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook M7 feature history as a view, sketch profiles, blends, mass properties, meshing, names for split faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P1 the importer returns diagnostics, census, units, the assembly tree and the source entity of every face]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P2 selections are stored as lists of PatchId, not as screen state]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P5 B-spline faces become evaluated faces]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - rationale - docs/PRODUCT_ROADMAP.md
- [[P1.0 verify the public format sources and sample terms (entity table 135 entities, no mismatch)]] - concept - docs/TASKS.md
- [[P1.12 real files (37 public files and two of the user's)]] - concept - docs/TASKS.md
- [[P1.2 exchange-file parser, tests first]] - concept - docs/TASKS.md
- [[P1.3 damaged-input and random-corruption tests]] - concept - docs/TASKS.md
- [[P1.4 test-file generator and the 38 generated models]] - concept - docs/TASKS.md
- [[P1.7 validation and measured tolerance]] - concept - docs/TASKS.md
- [[P1.8 assemblies]] - concept - docs/TASKS.md
- [[P1 STEP reader (own, read-only)]] - concept - docs/PROJECT_BRIEF.md
- [[P2 criterion 12 face and instance identity equals the brute-force nearest face]] - concept - docs/specs/P2.md
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - rationale - docs/PROJECT_BRIEF.md
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - rationale - docs/PROJECT_BRIEF.md
- [[STEP, DWG, PDF and STL import were out of scope]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Sign convention warning several papers use positive inside]] - concept - docs/refs/READING_LIST.md
- [[Sign convention negative inside (union = min)]] - rationale - docs/PROJECT_BRIEF.md
- [[Source of truth analytic composite fields]] - rationale - docs/PROJECT_BRIEF.md
- [[Units millimetres internally, STEP units converted on import]] - rationale - docs/PROJECT_BRIEF.md
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - concept - docs/interactives/w01-stack.html

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_137
SORT file.name ASC
```

## Connections to other communities
- 14 edges to [[_COMMUNITY_Community 16]]
- 11 edges to [[_COMMUNITY_Community 47]]
- 10 edges to [[_COMMUNITY_Community 3]]
- 8 edges to [[_COMMUNITY_Community 2]]
- 6 edges to [[_COMMUNITY_Community 133]]
- 6 edges to [[_COMMUNITY_Community 5]]
- 5 edges to [[_COMMUNITY_Community 242]]
- 3 edges to [[_COMMUNITY_Community 97]]
- 2 edges to [[_COMMUNITY_Community 88]]
- 2 edges to [[_COMMUNITY_Community 87]]
- 2 edges to [[_COMMUNITY_Community 115]]
- 2 edges to [[_COMMUNITY_Community 144]]
- 1 edge to [[_COMMUNITY_Community 135]]
- 1 edge to [[_COMMUNITY_Community 150]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Community 117]]
- 1 edge to [[_COMMUNITY_Community 152]]
- 1 edge to [[_COMMUNITY_Community 173]]
- 1 edge to [[_COMMUNITY_Community 196]]
- 1 edge to [[_COMMUNITY_Diagnostics Test Helpers]]
- 1 edge to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Community 50]]
- 1 edge to [[_COMMUNITY_Community 168]]
- 1 edge to [[_COMMUNITY_Community 7]]
- 1 edge to [[_COMMUNITY_Community 62]]
- 1 edge to [[_COMMUNITY_Community 200]]

## Top bridge nodes
- [[P1 STEP reader (own, read-only)]] - degree 29, connects to 12 communities
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - degree 19, connects to 8 communities
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - degree 16, connects to 6 communities
- [[Decisions already made (brief section 2)]] - degree 15, connects to 5 communities
- [[Design principles]] - degree 8, connects to 4 communities
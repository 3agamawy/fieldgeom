---
type: community
members: 15
---

# Community 117

**Members:** 15 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Added to step 2 on 2026-12-05 part 2a (slimmed P2 with slices), 2b (fields without STEP), 2c (the feature layer)]] - concept - docs/specs/P2.md
- [[Declaring, not designing a feature is declared on nodes or faces that exist; building and recognising features are later steps]] - concept - docs/specs/P2.md
- [[Every feature has a status after every edit ok, changed, broken, not checked, waiting or missing]] - concept - docs/specs/P2.md
- [[Face names are stored as data; a name that cannot be found never falls back to the nearest face]] - concept - docs/specs/P2.md
- [[Features as built in step 2c Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fggraph, stored in the shape file; owner_of and resolve by name only; not built recognition, datu_b82a127e]] - concept - docs/ARCHITECTURE.md
- [[L1 features, face names and datums are records beside the graph and are stored in the shape file; the file version stays 1]] - rationale - docs/DECISIONS.md
- [[L2 the kinds of feature are a fixed catalogue of 27, each with a rule for how its named faces must show somewhere, all the way round, or nowhere]] - rationale - docs/DECISIONS.md
- [[L3 the state of a feature is never stored; it is worked out from the field after every edit, with what failed, where, and what to do]] - rationale - docs/DECISIONS.md
- [[L7 a face name is (feature, role, number) and holds where the face comes from now; a rebuild keeps the names and moves their origins]] - rationale - docs/DECISIONS.md
- [[Later, as their own steps commands that design features, recognising features on imported parts, fillets, shells, patterns, drafts and threads]] - concept - docs/COST_PLAN.md
- [[Part 2c is done a shape file says what its geometry is (features, named faces, datums), every feature has a state worked out from the field, edits are commands with undo; criteria 25 to 29 pass]] - concept - docs/TASKS.md
- [[Part 2c, the feature layer records over the graph that say what a piece of geometry is; field-native, no B-rep]] - concept - docs/specs/P2.md
- [[The feature catalogue holes, pockets, slots, steps, bosses, ribs, chamfers, fillets, patterns, shells, drafts, threads and more]] - concept - docs/specs/P2.md
- [[U19 step 2 also gets fields without STEP and a feature layer]] - rationale - docs/DECISIONS.md
- [[feature.cpp]] - code - src/graph/feature.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_117
SORT file.name ASC
```

## Connections to other communities
- 9 edges to [[_COMMUNITY_Community 54]]
- 5 edges to [[_COMMUNITY_Community 30]]
- 3 edges to [[_COMMUNITY_Diagnostics Counts]]
- 3 edges to [[_COMMUNITY_Community 16]]
- 2 edges to [[_COMMUNITY_Community 103]]
- 2 edges to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Community 41]]
- 1 edge to [[_COMMUNITY_Community 93]]
- 1 edge to [[_COMMUNITY_Community 126]]
- 1 edge to [[_COMMUNITY_Community 27]]
- 1 edge to [[_COMMUNITY_Community 58]]
- 1 edge to [[_COMMUNITY_Diagnostic Record]]
- 1 edge to [[_COMMUNITY_Community 34]]
- 1 edge to [[_COMMUNITY_Community 148]]

## Top bridge nodes
- [[feature.cpp]] - degree 24, connects to 11 communities
- [[Added to step 2 on 2026-12-05 part 2a (slimmed P2 with slices), 2b (fields without STEP), 2c (the feature layer)]] - degree 4, connects to 2 communities
- [[L1 features, face names and datums are records beside the graph and are stored in the shape file; the file version stays 1]] - degree 4, connects to 2 communities
- [[Part 2c, the feature layer records over the graph that say what a piece of geometry is; field-native, no B-rep]] - degree 7, connects to 1 community
- [[Features as built in step 2c Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fggraph, stored in the shape file; owner_of and resolve by name only; not built recognition, datu_b82a127e]] - degree 2, connects to 1 community
---
type: community
members: 15
---

# Community 178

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
- [[L2 the kinds of feature are a fixed catalogue of 27, each with a rule for how its named faces must show somewhere, all the way round, or nowhere]] - rationale - docs/DECISIONS.md
- [[L3 the state of a feature is never stored; it is worked out from the field after every edit, with what failed, where, and what to do]] - rationale - docs/DECISIONS.md
- [[L7 a face name is (feature, role, number) and holds where the face comes from now; a rebuild keeps the names and moves their origins]] - rationale - docs/DECISIONS.md
- [[Later, as their own steps commands that design features, recognising features on imported parts, fillets, shells, patterns, drafts and threads]] - concept - docs/COST_PLAN.md
- [[Part 2b is done a shape can be written as a file without STEP; fg probe and fg view take a shape file]] - concept - docs/TASKS.md
- [[Part 2b, fields without STEP a shape file that fg probe and fg view accept; it is the graph's own canonical JSON]] - concept - docs/specs/P2.md
- [[Part 2b fields without STEP, the shape file; 321 of 321 tests pass on both compilers]] - concept - docs/reports/P2.md
- [[Part 2c is done a shape file says what its geometry is (features, named faces, datums), every feature has a state worked out from the field, edits are commands with undo; criteria 25 to 29 pass]] - concept - docs/TASKS.md
- [[Part 2c, the feature layer records over the graph that say what a piece of geometry is; field-native, no B-rep]] - concept - docs/specs/P2.md
- [[The feature catalogue holes, pockets, slots, steps, bosses, ribs, chamfers, fillets, patterns, shells, drafts, threads and more]] - concept - docs/specs/P2.md
- [[U19 step 2 also gets fields without STEP and a feature layer]] - rationale - docs/DECISIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_178
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Community 186]]
- 2 edges to [[_COMMUNITY_Community 31]]
- 1 edge to [[_COMMUNITY_Community 35]]
- 1 edge to [[_COMMUNITY_Fixture Part Writers]]
- 1 edge to [[_COMMUNITY_Community 133]]
- 1 edge to [[_COMMUNITY_Community 293]]

## Top bridge nodes
- [[Part 2b, fields without STEP a shape file that fg probe and fg view accept; it is the graph's own canonical JSON]] - degree 4, connects to 2 communities
- [[Part 2c, the feature layer records over the graph that say what a piece of geometry is; field-native, no B-rep]] - degree 7, connects to 1 community
- [[Added to step 2 on 2026-12-05 part 2a (slimmed P2 with slices), 2b (fields without STEP), 2c (the feature layer)]] - degree 4, connects to 1 community
- [[Part 2c is done a shape file says what its geometry is (features, named faces, datums), every feature has a state worked out from the field, edits are commands with undo; criteria 25 to 29 pass]] - degree 2, connects to 1 community
- [[L2 the kinds of feature are a fixed catalogue of 27, each with a rule for how its named faces must show somewhere, all the way round, or nowhere]] - degree 2, connects to 1 community
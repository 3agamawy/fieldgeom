---
type: community
members: 55
---

# Community 31

**Members:** 55 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A narrow break-out can be missed holes of 30.01 and 30.05 mm in the 30 mm block are called ok, 30.2 mm is reported as changed]] - concept - docs/reports/P2.md
- [[Added to step 2 on 2026-12-05 part 2a (slimmed P2 with slices), 2b (fields without STEP), 2c (the feature layer)]] - concept - docs/specs/P2.md
- [[Commands as built in step 2c eleven typed commands applied all or none, History holds whole shapes, no branches yet; the JSON command record comes with the service (P4)]] - concept - docs/ARCHITECTURE.md
- [[Criterion 23 passes the same bytes after save, load, save; 20,000 points per shape with 0 samples differing in any bit; 29 kinds of bad input refused]] - concept - docs/reports/P2.md
- [[Criterion 25 passes on the wall at most 2.6e-15 mm before and 5.3e-15 mm after the edit, 17,300 far points with 0 differing in any bit, undo gives the first file back byte for byte]] - concept - docs/reports/P2.md
- [[Criterion 26 passes the 35 mm hole reports changed (open on 24 of 72 sides) with where and remedy; 60 mm reports broken]] - concept - docs/reports/P2.md
- [[Criterion 27 passes waiting, missing and not found as stated; wall still resolves after the rebuild as a counterbored hole; 16 references, 0 by a guess]] - concept - docs/reports/P2.md
- [[Criterion 28 passes on eight models every face is in a feature or unrecognised, none in both and none in neither]] - concept - docs/reports/P2.md
- [[Declaring, not designing a feature is declared on nodes or faces that exist; building and recognising features are later steps]] - concept - docs/specs/P2.md
- [[Every feature has a status after every edit ok, changed, broken, not checked, waiting or missing]] - concept - docs/specs/P2.md
- [[Face names are stored as data; a name that cannot be found never falls back to the nearest face]] - concept - docs/specs/P2.md
- [[Features as built in step 2c Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fggraph, stored in the shape file; owner_of and resolve by name only; not built recognition, datu_b82a127e]] - concept - docs/ARCHITECTURE.md
- [[H2 a number is written in the shortest form that reads back to the same float64, and minus zero as -0]] - rationale - docs/DECISIONS.md
- [[H8 the shape file has no checksum; a changed digit gives another valid shape]] - rationale - docs/DECISIONS.md
- [[L11 every face of the shape is in a feature or listed as unrecognised; an import starts with every face unrecognised; recognition is not built]] - rationale - docs/DECISIONS.md
- [[L12 a datum holds fixed numbers or parameters point, axis, plane or frame]] - rationale - docs/DECISIONS.md
- [[L1 features, face names and datums are records beside the graph and are stored in the shape file; the file version stays 1]] - rationale - docs/DECISIONS.md
- [[L2 the kinds of feature are a fixed catalogue of 27, each with a rule for how its named faces must show somewhere, all the way round, or nowhere]] - rationale - docs/DECISIONS.md
- [[L3 the state of a feature is never stored; it is worked out from the field after every edit, with what failed, where, and what to do]] - rationale - docs/DECISIONS.md
- [[L4 a face is looked at by sampling the field (20,000 seeded points per primitive, 72 sectors of 5 degrees); an opening narrower than 10 degrees can be missed]] - rationale - docs/DECISIONS.md
- [[L6 a reference is resolved by its name only (by name, waiting, missing, not found); no code picks the nearest face]] - rationale - docs/DECISIONS.md
- [[L7 a face name is (feature, role, number) and holds where the face comes from now; a rebuild keeps the names and moves their origins]] - rationale - docs/DECISIONS.md
- [[L8 edits are eleven typed commands, applied all or none; their JSON form comes with the service (P4)]] - rationale - docs/DECISIONS.md
- [[Later, as their own steps commands that design features, recognising features on imported parts, fillets, shells, patterns, drafts and threads]] - concept - docs/COST_PLAN.md
- [[Of 20,000 damaged copies of a shape file 19,645 were refused and none crashed; 355 read as a whole shape, 211 of them a different one]] - concept - docs/reports/P2.md
- [[P2 criterion 23 a saved shape reads back as the same shape]] - concept - docs/specs/P2.md
- [[P2 criterion 25, the hole test a 40 x 30 x 12 block minus a 10 mm through hole; the feature layer survives an edit]] - concept - docs/specs/P2.md
- [[P2 criterion 26 a hole that is too wide is noticed]] - concept - docs/specs/P2.md
- [[P2 criterion 27 names and status; a reference is never silently moved to something else]] - concept - docs/specs/P2.md
- [[P2 criterion 28 coverage, every surface leads somewhere]] - concept - docs/specs/P2.md
- [[Part 2c is done a shape file says what its geometry is (features, named faces, datums), every feature has a state worked out from the field, edits are commands with undo; criteria 25 to 29 pass]] - concept - docs/TASKS.md
- [[Part 2c, the feature layer records over the graph that say what a piece of geometry is; field-native, no B-rep]] - concept - docs/specs/P2.md
- [[Part 2c, weaker than asked and not built no recognition in imports, no JSON commands, no branches, datums are fixed numbers, the view page shows no features, the true box was not measured]] - concept - docs/reports/P2.md
- [[Part 2c the feature layer; 335 of 335 tests pass on both compilers at the quick tier]] - concept - docs/reports/P2.md
- [[Sha256Sha256()]] - code - src/core/sha256.cpp
- [[Sign on two public cone-band STEP files (local) 102.881 mm3 against the known 102.625, 1.14 standard errors off, every answer certified]] - concept - docs/reports/P2.md
- [[The feature catalogue holes, pockets, slots, steps, bosses, ribs, chamfers, fillets, patterns, shells, drafts, threads and more]] - concept - docs/specs/P2.md
- [[The outside check is coarse a defect that moves a volume by less than 0.1 to 0.5 % could pass]] - concept - docs/reports/P2.md
- [[U19 step 2 also gets fields without STEP and a feature layer]] - rationale - docs/DECISIONS.md
- [[What exists after part 2c features and datums in the shape file, eleven commands with undo, a state for every feature, coverage, fg features and --set]] - concept - docs/reports/P2.md
- [[bit]] - concept
- [[compare]] - concept
- [[cstdlib]] - concept
- [[feature.cpp]] - code - src/graph/feature.cpp
- [[feature.h]] - code - include/fieldgeom/graph/feature.h
- [[featurecheck.h]] - code - include/fieldgeom/feature/check.h
- [[feature_test.cpp]] - code - tests/feature_test.cpp
- [[filesystem]] - concept
- [[graph.h]] - code - include/fieldgeom/graph/graph.h
- [[history.h]] - code - include/fieldgeom/graph/history.h
- [[set_5]] - concept
- [[sha256.cpp]] - code - src/core/sha256.cpp
- [[shape.h]] - code - include/fieldgeom/graph/shape.h
- [[shape_test.cpp]] - code - tests/shape_test.cpp
- [[variant]] - concept

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_31
SORT file.name ASC
```

## Connections to other communities
- 24 edges to [[_COMMUNITY_Community 86]]
- 23 edges to [[_COMMUNITY_Community 87]]
- 20 edges to [[_COMMUNITY_Community 40]]
- 12 edges to [[_COMMUNITY_Fixture Part Writers]]
- 12 edges to [[_COMMUNITY_Community 48]]
- 11 edges to [[_COMMUNITY_Community 57]]
- 10 edges to [[_COMMUNITY_Community 13]]
- 10 edges to [[_COMMUNITY_Community 137]]
- 9 edges to [[_COMMUNITY_Community 58]]
- 8 edges to [[_COMMUNITY_Community 45]]
- 6 edges to [[_COMMUNITY_Community 80]]
- 6 edges to [[_COMMUNITY_Community 14]]
- 5 edges to [[_COMMUNITY_Fixture Solid Builders]]
- 5 edges to [[_COMMUNITY_Community 122]]
- 4 edges to [[_COMMUNITY_Community 104]]
- 4 edges to [[_COMMUNITY_Community 53]]
- 3 edges to [[_COMMUNITY_Community 124]]
- 3 edges to [[_COMMUNITY_Community 60]]
- 3 edges to [[_COMMUNITY_Community 131]]
- 3 edges to [[_COMMUNITY_Community 90]]
- 3 edges to [[_COMMUNITY_Community 3]]
- 2 edges to [[_COMMUNITY_Community 153]]
- 1 edge to [[_COMMUNITY_Community 100]]
- 1 edge to [[_COMMUNITY_Community 194]]
- 1 edge to [[_COMMUNITY_Community 197]]
- 1 edge to [[_COMMUNITY_Community 18]]
- 1 edge to [[_COMMUNITY_Community 101]]
- 1 edge to [[_COMMUNITY_Community 88]]
- 1 edge to [[_COMMUNITY_Community 10]]
- 1 edge to [[_COMMUNITY_Community 91]]
- 1 edge to [[_COMMUNITY_Community 180]]
- 1 edge to [[_COMMUNITY_Community 33]]
- 1 edge to [[_COMMUNITY_Community 59]]
- 1 edge to [[_COMMUNITY_Community 22]]
- 1 edge to [[_COMMUNITY_Community 79]]
- 1 edge to [[_COMMUNITY_Community 36]]

## Top bridge nodes
- [[graph.h]] - degree 27, connects to 11 communities
- [[feature.h]] - degree 38, connects to 9 communities
- [[feature.cpp]] - degree 24, connects to 8 communities
- [[featurecheck.h]] - degree 18, connects to 8 communities
- [[shape.h]] - degree 17, connects to 7 communities
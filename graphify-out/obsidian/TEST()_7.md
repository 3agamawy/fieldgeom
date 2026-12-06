---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 16"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_16
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:103](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:103)

graphify keeps one node for all the test cases of a file. They are:

- [`FaceSet.EveryTestModelIsPreparedInFull`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:103): ------------------------------------------------------------------------- preparation
- [`FaceSet.DistanceSignAndFaceAgreeWithTheReferences`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:128): ---------------------------------------------------- criteria 7, 8, 9, 10 and 12, in one sweep
- [`FaceSet.InTrimAgreesWithTheSlowTest`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:237): ----------------------------------------------------------------------------- criterion 11
- [`FaceSet.SpecialPositionsKeepEveryPromise`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:320): ----------------------------------------------------------------------------- criterion 13 Points where a formula could divide by zero or a rule could fail to choose: every vertex, the middle of every edge, points of every face, and the centres, axes and apexes of the surfaces and curves.
- [`FaceSet.RaysAgreeWithTheNearestFeatureAndWithTheTwin`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:417): ----------------------------------------------------------------------------- criterion 14
- [`FaceSet.TheFoldOfTheWedgeFallsBackToRays`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:458): Where two faces fold onto each other the nearest edge has no side of its own. The wedge has such an edge along the y axis, and the points here are the ones nearest to it.
- [`FaceSet.AFileWithGapsGetsAWiderBoundThatHolds`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:514): Every edge curve is moved 3 microns off its place. The surfaces and the vertices stay. The solid the file then states is each surface trimmed by its own, displaced, curves.
- [`FaceSet.AFaceThatIsNotEvaluatedNeverGivesAConfidentWrongAnswer`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:588): ----------------------------------------------------------------------------- criterion 16 The bracket with one straight edge given a curve the kernel does not evaluate. The two faces that use the edge are then known only as boxes.
- [`FaceSet.AFaceWithoutABoxMakesTheWholeSolidUnknown`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:711): A face whose surface is of a kind that gives no box leaves nothing to say about the solid.
- [`FaceSet.AnOpenShellIsNeverCertified`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:732): An open shell has no inside: distances are given without a promise.
- [`FaceSet.TheHierarchyChangesNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:750): ----------------------------------------------------------------------------- criterion 17
<!-- context:end -->

## Connections
- [[dot-fail()]] - `calls` [INFERRED]
- [[AFaceThatIsNotEvaluatedNeverGivesAConfidentWrongAnswer]] - `references` [EXTRACTED]
- [[AFaceWithoutABoxMakesTheWholeSolidUnknown]] - `references` [EXTRACTED]
- [[AFileWithGapsGetsAWiderBoundThatHolds]] - `references` [EXTRACTED]
- [[AnOpenShellIsNeverCertified]] - `references` [EXTRACTED]
- [[DistanceSignAndFaceAgreeWithTheReferences]] - `references` [EXTRACTED]
- [[EveryTestModelIsPreparedInFull]] - `references` [EXTRACTED]
- [[FaceSet_5]] - `references` [EXTRACTED]
- [[InTrimAgreesWithTheSlowTest]] - `references` [EXTRACTED]
- [[RaysAgreeWithTheNearestFeatureAndWithTheTwin]] - `references` [EXTRACTED]
- [[SpecialPositionsKeepEveryPromise]] - `references` [EXTRACTED]
- [[TheFoldOfTheWedgeFallsBackToRays]] - `references` [EXTRACTED]
- [[TheHierarchyChangesNothing]] - `references` [EXTRACTED]
- [[at()_2]] - `calls` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[face_cloud()]] - `calls` [INFERRED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]
- [[full_tier()]] - `calls` [INFERRED]
- [[half_width()]] - `calls` [EXTRACTED]
- [[hull()]] - `calls` [INFERRED]
- [[import_step()]] - `calls` [INFERRED]
- [[loaded()]] - `calls` [EXTRACTED]
- [[loop_points()]] - `calls` [INFERRED]
- [[magnitude()]] - `calls` [EXTRACTED]
- [[nearest_face()]] - `calls` [INFERRED]
- [[norm()]] - `calls` [INFERRED]
- [[on_twin_surface()]] - `calls` [INFERRED]
- [[plain_field()]] - `calls` [INFERRED]
- [[random_point()]] - `calls` [INFERRED]
- [[refit_edges()]] - `calls` [EXTRACTED]
- [[solid_points()]] - `calls` [INFERRED]
- [[surface_point()]] - `calls` [INFERRED]
- [[to_boundary()]] - `calls` [INFERRED]
- [[twin_of()]] - `calls` [INFERRED]
- [[winding()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_16
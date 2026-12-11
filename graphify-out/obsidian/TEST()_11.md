---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 175"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_175
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:99](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:99)

graphify keeps one node for all the test cases of a file. They are:

- [`FaceSet.EveryTestModelIsPreparedInFull`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:99): ------------------------------------------------------------------------- preparation
- [`FaceSet.DistanceSignAndFaceAgreeWithTheReferences`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:124): ---------------------------------------------------- criteria 7, 8, 9, 10 and 12, in one sweep
- [`FaceSet.InTrimAgreesWithTheSlowTest`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:233): ----------------------------------------------------------------------------- criterion 11
- [`FaceSet.SpecialPositionsKeepEveryPromise`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:316): ----------------------------------------------------------------------------- criterion 13 Points where a formula could divide by zero or a rule could fail to choose: every vertex, the middle of every edge, points of every face, and the centres, axes and apexes of the surfaces and curves.
- [`FaceSet.RaysAgreeWithTheNearestFeatureAndWithTheTwin`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:413): ----------------------------------------------------------------------------- criterion 14
- [`FaceSet.TheFoldOfTheWedgeFallsBackToRays`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:454): Where two faces fold onto each other the nearest edge has no side of its own. The wedge has such an edge along the y axis, and the points here are the ones nearest to it.
- [`FaceSet.AFileWithGapsGetsAWiderBoundThatHolds`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:510): Every edge curve is moved 3 microns off its place. The surfaces and the vertices stay. The solid the file then states is each surface trimmed by its own, displaced, curves.
- [`FaceSet.ALooseSeamWidensTheBoundOnlyNearIt`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:584): plans/VIEWER_FIXES.md, item 5 (E1 to E3): the curve of one edge of the box is moved 3 microns off its place. That seam is loose and every other one is tight. A bound adds the gap only where the faces at that seam could be the nearest (docs/specs/P2.md, section 14).
- [`FaceSet.ARayNeverSlipsThroughTheStepBetweenTwoFaces`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:738): Every plane of the box is moved 0.3 mm along its own normal. The edges and the vertices stay, so each face now ends in a step of that height. A ray can pass through such a step and meet neither of the two faces, or both: it must be given up, never counted.
- [`FaceSet.AFaceThatIsNotEvaluatedNeverGivesAConfidentWrongAnswer`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:864): The bracket with one straight edge given a curve the kernel does not evaluate: the same straight stretch as a B-spline curve of degree 17, one above the highest that is. The two faces that use the edge are then known only as boxes.
- [`FaceSet.ABSplineFaceOfTooHighADegreeIsKeptAsTheBoxOfItsControlPoints`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:938): The same from a file: the bracket with the end face of one leg on a B-spline surface, whose degree is raised here above the highest that is evaluated. What is left is the box of the surface's control points, which the test knows from the fixture (tools/gen_step_fixtures.py).
- [`FaceSet.BSplineEdgesAndSurfacesAllGetBoxes`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:962): The P1 fixture with a B-spline surface and two B-spline edge curves, one of them rational. The rational curve is a quarter circle that leaves the box sideways, off both of its faces: that is measured as a gap of several millimetres, and the solid is known no better than that.
- [`FaceSet.AFaceWithoutABoxMakesTheWholeSolidUnknown`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:993): A face whose surface is of a kind that gives no box leaves nothing to say about the solid.
- [`FaceSet.AnOpenShellIsNeverCertified`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1022): An open shell has no inside: distances are given without a promise.
- [`FaceSet.TheHierarchyChangesNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1040): ----------------------------------------------------------------------------- criterion 17
- [`FaceSet.AFaceWithManyEdgesGivesTheSameAnswers`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1222)
- [`FaceSet.TheContentIdNamesTheSolidAndNothingElse`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1270): ------------------------------------------------------------------------- the content id The id names what the answers depend on: the solid's geometry, its face numbers and the tolerance. Where the file kept its entities does not matter.
- [`FaceSet.TheBoxOfASolidReachesNoFartherThanTheSolid`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1546)
<!-- context:end -->

## Connections
- [[dot-id_of()]] - `calls` [INFERRED]
- [[dot-items()]] - `calls` [INFERRED]
- [[ABSplineFaceOfTooHighADegreeIsKeptAsTheBoxOfItsControlPoints]] - `references` [EXTRACTED]
- [[AFaceThatIsNotEvaluatedNeverGivesAConfidentWrongAnswer]] - `references` [EXTRACTED]
- [[AFaceWithManyEdgesGivesTheSameAnswers]] - `references` [EXTRACTED]
- [[AFaceWithoutABoxMakesTheWholeSolidUnknown]] - `references` [EXTRACTED]
- [[AFileWithGapsGetsAWiderBoundThatHolds]] - `references` [EXTRACTED]
- [[ALooseSeamWidensTheBoundOnlyNearIt]] - `references` [EXTRACTED]
- [[ARayNeverSlipsThroughTheStepBetweenTwoFaces]] - `references` [EXTRACTED]
- [[AnOpenShellIsNeverCertified]] - `references` [EXTRACTED]
- [[BSplineEdgesAndSurfacesAllGetBoxes]] - `references` [EXTRACTED]
- [[DistanceSignAndFaceAgreeWithTheReferences]] - `references` [EXTRACTED]
- [[EveryTestModelIsPreparedInFull]] - `references` [EXTRACTED]
- [[FaceSet_8]] - `references` [EXTRACTED]
- [[InTrimAgreesWithTheSlowTest]] - `references` [EXTRACTED]
- [[RaysAgreeWithTheNearestFeatureAndWithTheTwin]] - `references` [EXTRACTED]
- [[SpecialPositionsKeepEveryPromise]] - `references` [EXTRACTED]
- [[TheBoxOfASolidReachesNoFartherThanTheSolid]] - `references` [EXTRACTED]
- [[TheContentIdNamesTheSolidAndNothingElse]] - `references` [EXTRACTED]
- [[TheFoldOfTheWedgeFallsBackToRays]] - `references` [EXTRACTED]
- [[TheHierarchyChangesNothing]] - `references` [EXTRACTED]
- [[at()_1]] - `calls` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[changed()]] - `calls` [INFERRED]
- [[expect_honest()]] - `calls` [EXTRACTED]
- [[face_cloud()]] - `calls` [INFERRED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]
- [[full_tier()]] - `calls` [INFERRED]
- [[half_width()]] - `calls` [EXTRACTED]
- [[import_step()]] - `calls` [INFERRED]
- [[loaded()_4]] - `calls` [EXTRACTED]
- [[loop_points()]] - `calls` [INFERRED]
- [[magnitude()]] - `calls` [EXTRACTED]
- [[nearest_face()]] - `calls` [INFERRED]
- [[on_twin_surface()]] - `calls` [INFERRED]
- [[plain_field()]] - `calls` [INFERRED]
- [[random_point()]] - `calls` [INFERRED]
- [[refit_edges()]] - `calls` [EXTRACTED]
- [[solid_points()]] - `calls` [INFERRED]
- [[surface_point()]] - `calls` [INFERRED]
- [[to_boundary()]] - `calls` [INFERRED]
- [[twin_of()]] - `calls` [INFERRED]
- [[winding()]] - `calls` [INFERRED]
- [[with_unevaluated_splines()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_175
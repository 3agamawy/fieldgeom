---
source_file: "tests/curve_edges_test.cpp"
type: "code"
community: "Community 169"
location: "L180"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curve_edges_test.cpp]] · [tests/curve_edges_test.cpp:180](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:180)

graphify keeps one node for all the test cases of a file. They are:

- [`CurveEdges.EveryFaceWithSuchEdgesIsEvaluated`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:180): ------------------------------------------------------------------------- preparation
- [`CurveEdges.InTrimAgreesWithTheSlowTestOrCannotTell`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:204): ----------------------------------------------------------------------------- criterion 31
- [`CurveEdges.SideAndDistanceAgreeWithTheTwin`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:305): ----------------------------------------------------------------------------- criterion 32
- [`CurveEdges.AJointOnAPathsPlaneIsCountedOnce`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:466): The planes through the middle of a model, along its axes, pass through the joints between the pieces of its curves: the cross hole's fitted curves have joints at y = 3 and y = -3 on the plane z = 0, and an arc written as a B-spline curve has one every quarter turn. A path in such a plane meets a curve exactly at a joint, and both pieces that meet there report it. Found after part 2d (A9): the answer was then certain but up to 2.5 mm wide.
- [`CurveEdges.ACurveThatIsRefusedLeavesItsFacesAsBoundsAndSaysWhy`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:507)
- [`CurveEdges.QueryTimeWithSuchEdgesIsReported`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:625): --------------------------------------------------------------- reported, without a gate What a query costs on a model whose edges are B-spline curves, against the same model with its lines and circles.
<!-- context:end -->

## Connections
- [[ACurveThatIsRefusedLeavesItsFacesAsBoundsAndSaysWhy]] - `references` [EXTRACTED]
- [[AJointOnAPathsPlaneIsCountedOnce]] - `references` [EXTRACTED]
- [[CurveEdges]] - `references` [EXTRACTED]
- [[EveryFaceWithSuchEdgesIsEvaluated]] - `references` [EXTRACTED]
- [[InTrimAgreesWithTheSlowTestOrCannotTell]] - `references` [EXTRACTED]
- [[QueryTimeWithSuchEdgesIsReported]] - `references` [EXTRACTED]
- [[SideAndDistanceAgreeWithTheTwin]] - `references` [EXTRACTED]
- [[as_splines()]] - `calls` [EXTRACTED]
- [[ask_refused()]] - `calls` [EXTRACTED]
- [[at()_3]] - `calls` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[cases()_1]] - `calls` [EXTRACTED]
- [[curve_edges_test.cpp]] - `contains` [EXTRACTED]
- [[face_loops()]] - `calls` [INFERRED]
- [[faces_of()]] - `calls` [EXTRACTED]
- [[full_tier()]] - `calls` [INFERRED]
- [[half_width()]] - `calls` [EXTRACTED]
- [[has()_2]] - `calls` [EXTRACTED]
- [[import_step()]] - `calls` [INFERRED]
- [[nearest_face()]] - `calls` [INFERRED]
- [[on_twin_surface()]] - `calls` [INFERRED]
- [[plain_field()]] - `calls` [INFERRED]
- [[solid_points()]] - `calls` [INFERRED]
- [[surface_point()]] - `calls` [INFERRED]
- [[to_boundary()]] - `calls` [INFERRED]
- [[twin_of()]] - `calls` [INFERRED]
- [[winding()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_169
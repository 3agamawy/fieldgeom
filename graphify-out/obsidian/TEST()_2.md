---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 141"
location: "L326"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:326](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:326)

graphify keeps one node for all the test cases of a file. They are:

- [`Bezier.ThePiecesAreTheCurve`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:326): --------------------------------------------------------------------------------- the pieces
- [`Bezier.TheDistanceIntervalContainsTheSlowSearch`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:384): --------------------------------------------------------------- criterion 30, nearest point
- [`Bezier.CrossingsOfAPlaneAreTheSignChanges`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:443): ------------------------------------------------------------ criterion 30, crossing a plane
- [`Bezier.PointsWhereEveryPlaceIsAsNear`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:586)
- [`Bezier.PointsOnTheCurveAtItsEndsAndAtACorner`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:620)
- [`Bezier.CurvesThatCannotBeReadAreRefusedWithAReason`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:681): --------------------------------------------------------------------------- what is refused
- [`Bezier.AnEllipseInPiecesIsTheEllipse`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:790)
- [`Bezier.AShortArcStaysWithinItsBound`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:871): Every point of a part of a curve is within the stated distance of the segment or arc that stands in for it, and every point of that is as near to the part.
<!-- context:end -->

## Connections
- [[AShortArcStaysWithinItsBound]] - `references` [EXTRACTED]
- [[AnEllipseInPiecesIsTheEllipse]] - `references` [EXTRACTED]
- [[Bezier]] - `references` [EXTRACTED]
- [[CrossingsOfAPlaneAreTheSignChanges]] - `references` [EXTRACTED]
- [[CurvesThatCannotBeReadAreRefusedWithAReason]] - `references` [EXTRACTED]
- [[PointsOnTheCurveAtItsEndsAndAtACorner]] - `references` [EXTRACTED]
- [[PointsWhereEveryPlaceIsAsNear]] - `references` [EXTRACTED]
- [[TheDistanceIntervalContainsTheSlowSearch]] - `references` [EXTRACTED]
- [[ThePiecesAreTheCurve]] - `references` [EXTRACTED]
- [[at_16]] - `calls` [EXTRACTED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[brute_nearest()]] - `calls` [EXTRACTED]
- [[circle_spline()]] - `calls` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[crossings()_1]] - `calls` [INFERRED]
- [[curve()_1]] - `calls` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[end_of()_1]] - `calls` [INFERRED]
- [[full_tier()]] - `calls` [INFERRED]
- [[inflate()]] - `calls` [INFERRED]
- [[norm()_4]] - `calls` [INFERRED]
- [[on_stand_in()]] - `calls` [EXTRACTED]
- [[point_at()_3]] - `calls` [INFERRED]
- [[query_point()]] - `calls` [EXTRACTED]
- [[random_direction()]] - `calls` [EXTRACTED]
- [[random_frame()_1]] - `calls` [EXTRACTED]
- [[random_point()]] - `calls` [INFERRED]
- [[random_spline()]] - `calls` [EXTRACTED]
- [[random_turn()]] - `calls` [EXTRACTED]
- [[short_arc()]] - `calls` [INFERRED]
- [[size_5]] - `calls` [EXTRACTED]
- [[start_of()_1]] - `calls` [INFERRED]
- [[to_segment()]] - `calls` [EXTRACTED]
- [[to_stand_in()]] - `calls` [EXTRACTED]
- [[travel_at()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_141
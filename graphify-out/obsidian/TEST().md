---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 108"
location: "L326"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_108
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
<!-- context:end -->

## Connections
- [[Bezier]] - `references` [EXTRACTED]
- [[CrossingsOfAPlaneAreTheSignChanges]] - `references` [EXTRACTED]
- [[CurvesThatCannotBeReadAreRefusedWithAReason]] - `references` [EXTRACTED]
- [[PointsOnTheCurveAtItsEndsAndAtACorner]] - `references` [EXTRACTED]
- [[PointsWhereEveryPlaceIsAsNear]] - `references` [EXTRACTED]
- [[TheDistanceIntervalContainsTheSlowSearch]] - `references` [EXTRACTED]
- [[ThePiecesAreTheCurve]] - `references` [EXTRACTED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[brute_nearest()]] - `calls` [EXTRACTED]
- [[circle_spline()]] - `calls` [EXTRACTED]
- [[crossings()]] - `calls` [INFERRED]
- [[curve()]] - `calls` [EXTRACTED]
- [[end_of()_1]] - `calls` [INFERRED]
- [[full_tier()]] - `calls` [INFERRED]
- [[g_1]] - `calls` [INFERRED]
- [[inflate()]] - `calls` [INFERRED]
- [[query_point()]] - `calls` [EXTRACTED]
- [[random_direction()]] - `calls` [EXTRACTED]
- [[random_frame()_1]] - `calls` [EXTRACTED]
- [[random_point()]] - `calls` [INFERRED]
- [[random_spline()]] - `calls` [EXTRACTED]
- [[size_1]] - `calls` [EXTRACTED]
- [[start_of()_1]] - `calls` [INFERRED]
- [[travel_at()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_108
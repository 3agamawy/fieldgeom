---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Community 30"
location: "L179"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_30
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:179](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:179)

graphify keeps one node for all the test cases of a file. They are:

- [`Kernel.NearestPointOfASegmentAnArcAndAnEllipticalArc`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:179)
- [`Kernel.NearestPointAtSpecialPositions`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:195)
- [`Kernel.TheBoxOfAStretchHoldsItAndIsNoBoxOfTheWholeCurve`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:225)
- [`Kernel.ADirectionIsOnAStretchOrNot`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:245)
- [`Kernel.RootsOfAPolynomialAreAllEnclosed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:281)
- [`Kernel.FootPointsOfTheFiveSurfaces`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:443)
- [`Kernel.FootPointsAtSpecialPositions`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:461)
- [`Kernel.NormalsAtSurfacePoints`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:495)
- [`Kernel.RaysCrossSurfacesWhereTheImplicitFunctionChangesSign`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:525)
- [`Kernel.ARayMayStartOnASurfaceWhenTheCallerAsks`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:589): A ray that starts on a surface is refused, unless the caller asks to be told: then the crossing at the start is reported and left out of the list, and what it means is the caller's to decide (the face set looks at the face there).
<!-- context:end -->

## Connections
- [[ADirectionIsOnAStretchOrNot]] - `references` [EXTRACTED]
- [[ARayMayStartOnASurfaceWhenTheCallerAsks]] - `references` [EXTRACTED]
- [[FootPointsAtSpecialPositions]] - `references` [EXTRACTED]
- [[FootPointsOfTheFiveSurfaces]] - `references` [EXTRACTED]
- [[Kernel_1]] - `references` [EXTRACTED]
- [[NearestPointAtSpecialPositions]] - `references` [EXTRACTED]
- [[NearestPointOfASegmentAnArcAndAnEllipticalArc]] - `references` [EXTRACTED]
- [[NormalsAtSurfacePoints]] - `references` [EXTRACTED]
- [[RaysCrossSurfacesWhereTheImplicitFunctionChangesSign]] - `references` [EXTRACTED]
- [[RootsOfAPolynomialAreAllEnclosed]] - `references` [EXTRACTED]
- [[TheBoxOfAStretchHoldsItAndIsNoBoxOfTheWholeCurve]] - `references` [EXTRACTED]
- [[at()_2]] - `calls` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[expect_foot()]] - `calls` [EXTRACTED]
- [[expect_nearest()]] - `calls` [EXTRACTED]
- [[implicit()]] - `calls` [EXTRACTED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[make_stretch()_1]] - `calls` [EXTRACTED]
- [[normal_at()]] - `calls` [INFERRED]
- [[on_stretch()]] - `calls` [INFERRED]
- [[poly()]] - `calls` [EXTRACTED]
- [[prepare()]] - `calls` [INFERRED]
- [[random_case()]] - `calls` [EXTRACTED]
- [[random_direction()_1]] - `calls` [EXTRACTED]
- [[random_point()]] - `calls` [INFERRED]
- [[random_surface()]] - `calls` [EXTRACTED]
- [[ray_hits()]] - `calls` [INFERRED]
- [[roots()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_30
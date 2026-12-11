---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L282"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:282](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:282)

graphify keeps one node for all the test cases of a file. They are:

- [`FarFromOrigin.ASolidWrittenThereAnswersAsAtTheOrigin`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:282)
- [`FarFromOrigin.ASolidOrAnAssemblyPlacedThereAnswersAsAtTheOrigin`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:304)
- [`FarFromOrigin.ADesignPlacedThereAnswersAsAtTheOrigin`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:322)
- [`FarFromOrigin.TwoPointsThatFloat32CannotTellApartGetTwoAnswers`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:344): Mark 69. Two points 0.0001 mm apart, on the two sides of one float32 number near 2,000 mm: as float32 they are one point. The answers differ by what the reference of the unmoved part says.
- [`FarFromOrigin.PointsRoundedToFloat32OnTheWayInAreSeen`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:413): The check has to be able to fail. Here the far points are rounded to float32 before the GPU sees them, which is the fault the step guards against: they move by up to 0.00006 mm along each axis, and many answers leave their bound.
<!-- context:end -->

## Connections
- [[ADesignPlacedThereAnswersAsAtTheOrigin]] - `references` [EXTRACTED]
- [[ASolidOrAnAssemblyPlacedThereAnswersAsAtTheOrigin]] - `references` [EXTRACTED]
- [[ASolidWrittenThereAnswersAsAtTheOrigin]] - `references` [EXTRACTED]
- [[FarFromOrigin]] - `references` [EXTRACTED]
- [[PointsRoundedToFloat32OnTheWayInAreSeen]] - `references` [EXTRACTED]
- [[TwoPointsThatFloat32CannotTellApartGetTwoAnswers]] - `references` [EXTRACTED]
- [[compare()_3]] - `calls` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `contains` [EXTRACTED]
- [[gpu_2]] - `calls` [EXTRACTED]
- [[loaded()_3]] - `calls` [EXTRACTED]
- [[placed()_4]] - `calls` [EXTRACTED]
- [[placed_shape()]] - `calls` [EXTRACTED]
- [[read()_5]] - `calls` [EXTRACTED]
- [[written_there()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67
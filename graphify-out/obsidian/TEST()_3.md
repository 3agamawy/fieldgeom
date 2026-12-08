---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 136"
location: "L191"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_136
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:191](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:191)

graphify keeps one node for all the test cases of a file. They are:

- [`ShapeFingerprint.AMovedOrTurnedPartKeepsIt`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:191)
- [`ShapeFingerprint.TheWayOfWritingDoesNotMatter`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:215)
- [`ShapeFingerprint.EveryNumberCounts`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:233): Every number of every piece, 0.001 mm larger and smaller.
- [`ShapeFingerprint.AMirroredPartHasAnotherOneUnlessItIsTheSamePart`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:258)
- [`ShapeFingerprint.TheFormulaHasTheSurfaceOfTheEngine`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:273): The text alone against the engine: which side a point is on, also 0.001 mm from the surface, and never a longer distance than the true one.
- [`ShapeFingerprint.WhatHasNoFormulaSaysSo`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:308)
<!-- context:end -->

## Connections
- [[AMirroredPartHasAnotherOneUnlessItIsTheSamePart]] - `references` [EXTRACTED]
- [[AMovedOrTurnedPartKeepsIt]] - `references` [EXTRACTED]
- [[EveryNumberCounts]] - `references` [EXTRACTED]
- [[Scalar]] - `calls` [INFERRED]
- [[ShapeFingerprint]] - `references` [EXTRACTED]
- [[TheFormulaHasTheSurfaceOfTheEngine]] - `references` [EXTRACTED]
- [[TheWayOfWritingDoesNotMatter]] - `references` [EXTRACTED]
- [[WhatHasNoFormulaSaysSo]] - `references` [EXTRACTED]
- [[any_place()_2]] - `calls` [EXTRACTED]
- [[code_3]] - `calls` [INFERRED]
- [[everything()]] - `calls` [EXTRACTED]
- [[part_of()]] - `calls` [EXTRACTED]
- [[parts()]] - `calls` [EXTRACTED]
- [[placed()]] - `calls` [EXTRACTED]
- [[shape_fingerprint_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_136
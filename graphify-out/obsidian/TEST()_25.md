---
source_file: "tests/frames_test.cpp"
type: "code"
community: "Community 276"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_276
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[frames_test.cpp]] · [tests/frames_test.cpp:67](vscode://file/C:/Users/3agamawy/fieldgeom/tests/frames_test.cpp:67)

graphify keeps one node for all the test cases of a file. They are:

- [`Frames.FarAndTiltedSetupsGiveTheSameAnswers`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/frames_test.cpp:67): Marks 159 and 160: the same stock, tool and moves away from machine zero and in a turned and tilted setup give the answers of the setup at machine zero, within the bounds they state, and the bound grows with the distance by no more than 64 steps of a float64 at that distance.
- [`Frames.RoundedToFloat32TheCheckFails`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/frames_test.cpp:107): Mark 162: with the away points rounded to float32 first, the check fails. So it can fail.
- [`Frames.MixedFramesAreRefusedByName`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/frames_test.cpp:143): Mark 161: a point of one frame asked of a field of another is refused, and both are named.
- [`Frames.SeveralPlacementsOfOneStockAgree`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/frames_test.cpp:171): Mark 163: several placements of one stock give the same answers, each in its own frame.
- [`Frames.ThereAndBackIsThePoint`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/frames_test.cpp:192): A transform there and back lands on the point, within the box it states.
<!-- context:end -->

## Connections
- [[dot-contains()_1]] - `calls` [INFERRED]
- [[FarAndTiltedSetupsGiveTheSameAnswers]] - `references` [EXTRACTED]
- [[Frames]] - `references` [EXTRACTED]
- [[MixedFramesAreRefusedByName]] - `references` [EXTRACTED]
- [[RoundedToFloat32TheCheckFails]] - `references` [EXTRACTED]
- [[SeveralPlacementsOfOneStockAgree]] - `references` [EXTRACTED]
- [[ThereAndBackIsThePoint]] - `references` [EXTRACTED]
- [[about_x()]] - `calls` [EXTRACTED]
- [[about_z()]] - `calls` [EXTRACTED]
- [[frames_test.cpp]] - `contains` [EXTRACTED]
- [[points_in()]] - `calls` [EXTRACTED]
- [[rig()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_276
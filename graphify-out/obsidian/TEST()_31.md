---
source_file: "tests/sweep_test.cpp"
type: "code"
community: "Community 335"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_335
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep_test.cpp]] · [tests/sweep_test.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/tests/sweep_test.cpp:32)

graphify keeps one node for all the test cases of a file. They are:

- [`Cusp.TheHeightIsTheClosedFormWithinANanometre`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/sweep_test.cpp:32): Mark 146: the closed form lies in the enclosure, and the enclosure is no wider than 2 nm.
- [`Cusp.TheHighestPointsAreMidwayBetweenTheMoves`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/sweep_test.cpp:61): Mark 147: the highest points are midway between two moves, in every gap of the window.
- [`Cusp.TheRecordNamesTheNearestMove`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/sweep_test.cpp:88): Mark 148: the record of a cut face names the nearest move, and the cutting stage of the tool.
- [`Sweep.ABallSweepsACapsule`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/sweep_test.cpp:115): Mark 149: what a ball sweeps along a straight move is a capsule. Below the centres of the ball the tool is its ball, so there the swept field is the distance to the capsule about the path of the centre.
- [`Sweep.TheLeastOverAMoveMatchesManyPlacesAlongIt`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/sweep_test.cpp:162): Mark 150: the swept field against the least of the tool's distance over many places along the move, for a ball end, a flat end and a bull nose, on level, upright and slanted moves.
- [`Sweep.AStageIsItsOutline`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/sweep_test.cpp:201): The distance to one stage against the outline taken piece by piece.
- [`Sweep.RangesContainTheFieldOverABox`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/sweep_test.cpp:223): The range over a box contains the field at every point of the box.
- [`Sweep.AToolThatCannotBeUsedIsRefused`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/sweep_test.cpp:254): A tool that cannot be used is refused in words.
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[ABallSweepsACapsule]] - `references` [EXTRACTED]
- [[AStageIsItsOutline]] - `references` [EXTRACTED]
- [[AToolThatCannotBeUsedIsRefused]] - `references` [EXTRACTED]
- [[Cusp]] - `references` [EXTRACTED]
- [[RangesContainTheFieldOverABox]] - `references` [EXTRACTED]
- [[Sweep_5]] - `references` [EXTRACTED]
- [[TheHeightIsTheClosedFormWithinANanometre]] - `references` [EXTRACTED]
- [[TheHighestPointsAreMidwayBetweenTheMoves]] - `references` [EXTRACTED]
- [[TheLeastOverAMoveMatchesManyPlacesAlongIt]] - `references` [EXTRACTED]
- [[TheRecordNamesTheNearestMove]] - `references` [EXTRACTED]
- [[bits()]] - `calls` [EXTRACTED]
- [[sweep_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_335
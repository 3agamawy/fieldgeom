---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 177"
location: "L303"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_177
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:303](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:303)

graphify keeps one node for all the test cases of a file. They are:

- [`Shell.ASolidThatTouchesItselfAlongAnEdgeIsRead`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:303)
- [`Shell.ASlitInsideAFaceBoundsNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:335): The line where the two touch may end inside a face. That face then has it as a loop of its own, there and back, which bounds nothing.
- [`Shell.ACornerWrittenTwiceIsOneCorner`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:371): Where a solid touches itself a file may write one corner twice, as two vertices at one place. The loops then go from the one to the other. It is the same solid.
- [`Shell.AnEdgeWhoseUsesDoNotPairUpIsStillRefused`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:422): Four uses that do not pair up, or three, are no touching surface: something is wrong there.
- [`Shell.ALoopThatRunsAgainstAllItsNeighboursIsTurned`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:467): A loop on a ring or a ball bounds two pieces of it, and only its direction says which of them is the face. When every face around it says the other direction, they are believed.
- [`Shell.ALoopOnAPlaneOrACylinderIsNeverTurned`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:506): On a plane, a cylinder or a cone only one side of a loop is a face. A loop there that disagrees with its neighbours says that something else is wrong, and nothing is changed.
- [`Shell.ALoopBetweenLoopsThatCouldAllTurnIsLeftAlone`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:530): Where the faces on both sides of the disagreement could be the wrong one, nobody can tell.
<!-- context:end -->

## Connections
- [[ACornerWrittenTwiceIsOneCorner]] - `references` [EXTRACTED]
- [[ALoopBetweenLoopsThatCouldAllTurnIsLeftAlone]] - `references` [EXTRACTED]
- [[ALoopOnAPlaneOrACylinderIsNeverTurned]] - `references` [EXTRACTED]
- [[ALoopThatRunsAgainstAllItsNeighboursIsTurned]] - `references` [EXTRACTED]
- [[ASlitInsideAFaceBoundsNothing]] - `references` [EXTRACTED]
- [[ASolidThatTouchesItselfAlongAnEdgeIsRead]] - `references` [EXTRACTED]
- [[AnEdgeWhoseUsesDoNotPairUpIsStillRefused]] - `references` [EXTRACTED]
- [[Shell]] - `references` [EXTRACTED]
- [[draw_out()]] - `calls` [EXTRACTED]
- [[drawn_out()]] - `calls` [EXTRACTED]
- [[expect_distance()]] - `calls` [EXTRACTED]
- [[import_step()]] - `calls` [INFERRED]
- [[in_box()]] - `calls` [EXTRACTED]
- [[in_disc()]] - `calls` [EXTRACTED]
- [[same()_1]] - `calls` [EXTRACTED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]
- [[touching()]] - `calls` [EXTRACTED]
- [[turn()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_177
---
source_file: "tests/stock_test.cpp"
type: "code"
community: "Community 170"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_170
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stock_test.cpp]] · [tests/stock_test.cpp:66](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stock_test.cpp:66)

graphify keeps one node for all the test cases of a file. They are:

- [`Stock.InTheMaterialTheAnswerIsTheDistance`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stock_test.cpp:66): Mark 153: in the stock, the answer is the true distance: how much material is left.
- [`Stock.InTheAirABoundHoldsAndExactHasAWitness`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stock_test.cpp:98): Marks 154 and 157: in the air an answer is a lower bound, and no point of the stock is found nearer than it says. Where it is called exact, a point of the surface that near was found.
- [`Stock.ACuspIsNotCalledExact`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stock_test.cpp:152): Mark 155: above a cusp the nearest material is the ridge between two passes. The answer is a lower bound there and is not called exact. Above the middle of a groove it is exact.
- [`Stock.LeavingMovesOutChangesNoBit`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stock_test.cpp:193): Mark 156: leaving out the moves whose boxes are certainly farther changes no bit of an answer.
- [`Stock.EveryMoveIsAState`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stock_test.cpp:239): Mark 158: the stock after move i is a state of its own, the one a stock of the first i moves has, and an answer names its state.
- [`Stock.TheZoneOfTheToolIsInTheRecord`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stock_test.cpp:287): A shank that reaches the material leaves a surface whose record says so.
<!-- context:end -->

## Connections
- [[ACuspIsNotCalledExact]] - `references` [EXTRACTED]
- [[EveryMoveIsAState]] - `references` [EXTRACTED]
- [[InTheAirABoundHoldsAndExactHasAWitness]] - `references` [EXTRACTED]
- [[InTheMaterialTheAnswerIsTheDistance]] - `references` [EXTRACTED]
- [[LeavingMovesOutChangesNoBit]] - `references` [EXTRACTED]
- [[Stock]] - `references` [EXTRACTED]
- [[TheZoneOfTheToolIsInTheRecord]] - `references` [EXTRACTED]
- [[crossing_cuts()]] - `calls` [EXTRACTED]
- [[in_cube()]] - `calls` [EXTRACTED]
- [[plain_swept()]] - `calls` [EXTRACTED]
- [[same_bits()_2]] - `calls` [EXTRACTED]
- [[stock_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_170
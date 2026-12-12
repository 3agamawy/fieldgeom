---
source_file: "tests/budget_test.cpp"
type: "code"
community: "Community 271"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_271
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget_test.cpp]] · [tests/budget_test.cpp:93](vscode://file/C:/Users/3agamawy/fieldgeom/tests/budget_test.cpp:93)

graphify keeps one node for all the test cases of a file. They are:

- [`Budget.TilesGiveTheBitsOfTheWholeRun`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/budget_test.cpp:93): Mark 164: under a small limit of memory the batch is answered in tiles, and the tiles give the bits of the run that was not tiled.
- [`Budget.OutOfTimeEveryPointHasAnAnswerOrAReason`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/budget_test.cpp:132): Mark 165: a batch that runs out of time, or is cancelled, stops with what it has. Every point has its answer or the reason it has none, and a point without an answer is unknown.
- [`Budget.APlantedFaultIsReportedAndNoWrongAnswerLeaves`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/budget_test.cpp:173): Mark 166: a fault that is planted is reported, and no wrong answer leaves.
<!-- context:end -->

## Connections
- [[APlantedFaultIsReportedAndNoWrongAnswerLeaves]] - `references` [EXTRACTED]
- [[Budget]] - `references` [EXTRACTED]
- [[OutOfTimeEveryPointHasAnAnswerOrAReason]] - `references` [EXTRACTED]
- [[TilesGiveTheBitsOfTheWholeRun]] - `references` [EXTRACTED]
- [[budget_test.cpp]] - `contains` [EXTRACTED]
- [[differing()]] - `calls` [EXTRACTED]
- [[heavy()]] - `calls` [EXTRACTED]
- [[same_bits()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_271
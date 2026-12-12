---
source_file: "tests/recognise_test.cpp"
type: "code"
community: "Community 353"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_353
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise_test.cpp]] · [tests/recognise_test.cpp:99](vscode://file/C:/Users/3agamawy/fieldgeom/tests/recognise_test.cpp:99)

graphify keeps one node for all the test cases of a file. They are:

- [`Recognise.FindsEveryCleanFeatureOfTheGeneratedPlateAndNothingElse`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/recognise_test.cpp:99): Marks 122 and 123 on the generated part: every clean feature is found, nothing is found that is not there, and no boss or half of a wall is a hole.
- [`Recognise.ARecognizedHoleIsEmptyInsideByRaysAndABossIsFull`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/recognise_test.cpp:164): Mark 123, the second check: a recognized hole is empty along its axis and has material round it, by counting crossings along rays, which uses neither the recogniser nor a face's normal.
- [`Recognise.WallsThatAreCrossedOrPartOfTheWayRoundAreNotRecognized`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/recognise_test.cpp:183): Mark 124: what is not a clean feature is never `recognized`, and says why.
- [`Recognise.TheListIsTheSameEveryTimeAndAsJson`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/recognise_test.cpp:238): The list is written the same way for every client, and reading it twice gives the same list.
<!-- context:end -->

## Connections
- [[ARecognizedHoleIsEmptyInsideByRaysAndABossIsFull]] - `references` [EXTRACTED]
- [[FindsEveryCleanFeatureOfTheGeneratedPlateAndNothingElse]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Recognise]] - `references` [EXTRACTED]
- [[TheListIsTheSameEveryTimeAndAsJson]] - `references` [EXTRACTED]
- [[WallsThatAreCrossedOrPartOfTheWayRoundAreNotRecognized]] - `references` [EXTRACTED]
- [[is()_1]] - `calls` [EXTRACTED]
- [[read()_4]] - `calls` [EXTRACTED]
- [[recognise_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_353
---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 184"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:166](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:166)

graphify keeps one node for all the test cases of a file. They are:

- [`Bricks.EveryAnswerIsWithinItsBoundOfTheReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:166)
- [`Bricks.TheGraphicsCardGivesTheSameBits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:180): The graphics card runs the same kernel and gives the same bits, answer for answer. Skipped on a computer without one, and in a build without the CUDA toolkit.
- [`Bricks.TheGraphicsCardBuildsTheSameBricks`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:209): The card also builds the bricks, with the same steps and the same bits.
- [`Bricks.ScoresAreThoseOfTheReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:284): The scores against the reference asked about every ball of every pose.
- [`Bricks.OneCardOrTwoGiveTheSameScores`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:365): The card gives the scores of the processor, bit for bit, also when two engines share the work.
- [`Bricks.OpenPosesAreSettledByTheReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:405): Every third pose is left out and put on the open list instead. The reference then has to bring the same scores.
- [`Bricks.PosesThatMeanNothingAreRefused`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:442)
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[EveryAnswerIsWithinItsBoundOfTheReference]] - `references` [EXTRACTED]
- [[OneCardOrTwoGiveTheSameScores]] - `references` [EXTRACTED]
- [[OpenPosesAreSettledByTheReference]] - `references` [EXTRACTED]
- [[PosesThatMeanNothingAreRefused]] - `references` [EXTRACTED]
- [[ScoresAreThoseOfTheReference]] - `references` [EXTRACTED]
- [[TheGraphicsCardBuildsTheSameBricks]] - `references` [EXTRACTED]
- [[TheGraphicsCardGivesTheSameBits]] - `references` [EXTRACTED]
- [[add_pose()]] - `calls` [INFERRED]
- [[brick_tables()]] - `calls` [INFERRED]
- [[bricks_of()]] - `calls` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[compare()]] - `calls` [EXTRACTED]
- [[full_tier()]] - `calls` [INFERRED]
- [[merge()]] - `calls` [INFERRED]
- [[motion_of()]] - `calls` [EXTRACTED]
- [[points_of()]] - `calls` [EXTRACTED]
- [[report()]] - `calls` [EXTRACTED]
- [[score_pose()]] - `calls` [INFERRED]
- [[settle()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_184
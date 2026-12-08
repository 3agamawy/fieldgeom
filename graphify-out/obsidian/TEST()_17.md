---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:166](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:166)

graphify keeps one node for all the test cases of a file. They are:

- [`Bricks.EveryAnswerIsWithinItsBoundOfTheReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:166)
- [`Bricks.TheSecondLookIsRight`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:180): Where float32 cannot tell whether a foot is inside its face, float64 is asked (brick_fine.h). Only those points, held against the reference.
- [`Bricks.TheGraphicsCardGivesTheSameBits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:211): The graphics card runs the same kernel and gives the same bits, answer for answer. Skipped on a computer without one, and in a build without the CUDA toolkit.
- [`Bricks.TheGraphicsCardBuildsTheSameBricks`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:240): The card also builds the bricks, with the same steps and the same bits.
- [`Bricks.SeveralSolidsAreAnsweredAsOne`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:398): Several solids are answered as one, with the same bits on the card and on the processor, and a certified answer is true of them all: it has their side and no surface of the whole is nearer.
- [`Bricks.SeveralSolidsAreScoredAsOne`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:461): A tool against several solids, a part and its fixture: the least clearance to any of them.
- [`Bricks.ScoresAreThoseOfTheReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:523): The scores against the reference asked about every ball of every pose.
- [`Bricks.OneCardOrTwoGiveTheSameScores`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:604): The card gives the scores of the processor, bit for bit, also when two engines share the work.
- [`Bricks.OpenPosesAreSettledByTheReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:645): Every third pose is left out and put on the open list instead. The reference then has to bring the same scores.
- [`Bricks.PosesThatMeanNothingAreRefused`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:682)
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[EveryAnswerIsWithinItsBoundOfTheReference]] - `references` [EXTRACTED]
- [[OneCardOrTwoGiveTheSameScores]] - `references` [EXTRACTED]
- [[OpenPosesAreSettledByTheReference]] - `references` [EXTRACTED]
- [[PosesThatMeanNothingAreRefused]] - `references` [EXTRACTED]
- [[ScoresAreThoseOfTheReference]] - `references` [EXTRACTED]
- [[SeveralSolidsAreAnsweredAsOne]] - `references` [EXTRACTED]
- [[SeveralSolidsAreScoredAsOne]] - `references` [EXTRACTED]
- [[TheGraphicsCardBuildsTheSameBricks]] - `references` [EXTRACTED]
- [[TheGraphicsCardGivesTheSameBits]] - `references` [EXTRACTED]
- [[TheSecondLookIsRight]] - `references` [EXTRACTED]
- [[add_pose()]] - `calls` [INFERRED]
- [[brick_tables()]] - `calls` [INFERRED]
- [[bricks_of()]] - `calls` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[compare()]] - `calls` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[dot()_4]] - `calls` [INFERRED]
- [[full_score()]] - `calls` [INFERRED]
- [[full_tier()]] - `calls` [INFERRED]
- [[groups()]] - `calls` [EXTRACTED]
- [[may_look_again()]] - `calls` [INFERRED]
- [[merge()]] - `calls` [INFERRED]
- [[motion_of()]] - `calls` [EXTRACTED]
- [[placed_9]] - `calls` [EXTRACTED]
- [[points_of()_1]] - `calls` [EXTRACTED]
- [[report()]] - `calls` [EXTRACTED]
- [[settle()_1]] - `calls` [INFERRED]
- [[stand()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48
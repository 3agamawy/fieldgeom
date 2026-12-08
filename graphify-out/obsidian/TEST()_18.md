---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L163"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:163](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:163)

graphify keeps one node for all the test cases of a file. They are:

- [`Bricks.EveryAnswerIsWithinItsBoundOfTheReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:163)
- [`Bricks.TheSecondLookIsRight`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:178): Where float32 cannot tell whether a foot is inside its face, float64 is asked (brick_fine.h). Only those points, held against the reference.
- [`Bricks.TheGraphicsCardGivesTheSameBits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:209): The graphics card runs the same kernel and gives the same bits, answer for answer. Skipped on a computer without one, and in a build without the CUDA toolkit.
- [`Bricks.TheGraphicsCardBuildsTheSameBricks`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:238): The card also builds the bricks, with the same steps and the same bits.
- [`Bricks.SeveralSolidsAreAnsweredAsOne`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:402): Several solids are answered as one, with the same bits on the card and on the processor, and a certified answer is true of them all: it has their side and no surface of the whole is nearer.
- [`Bricks.SeveralSolidsAreScoredAsOne`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:467): A tool against several solids, a part and its fixture: the least clearance to any of them.
- [`Bricks.ScoresAreThoseOfTheReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:529): The scores against the reference asked about every ball of every pose.
- [`Bricks.OneCardOrTwoGiveTheSameScores`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:610): The card gives the scores of the processor, bit for bit, also when two engines share the work.
- [`Bricks.OpenPosesAreSettledByTheReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:651): Every third pose is left out and put on the open list instead. The reference then has to bring the same scores.
- [`Bricks.PosesThatMeanNothingAreRefused`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:688)
<!-- context:end -->

## Connections
- [[dot-merge()]] - `calls` [INFERRED]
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
- [[compare()_1]] - `calls` [EXTRACTED]
- [[full_score()]] - `calls` [INFERRED]
- [[full_tier()]] - `calls` [INFERRED]
- [[groups()]] - `calls` [EXTRACTED]
- [[may_look_again()]] - `calls` [INFERRED]
- [[motion_of()]] - `calls` [EXTRACTED]
- [[placed_8]] - `calls` [EXTRACTED]
- [[points_of()_1]] - `calls` [EXTRACTED]
- [[report()]] - `calls` [EXTRACTED]
- [[settle()_2]] - `calls` [INFERRED]
- [[stand()]] - `calls` [EXTRACTED]
- [[to_local_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_48
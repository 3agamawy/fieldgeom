---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L169"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:169](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:169)

graphify keeps one node for all the test cases of a file. They are:

- [`Bricks.EveryAnswerIsWithinItsBoundOfTheReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:169)
- [`Bricks.TheSecondLookIsRight`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:184): Where float32 cannot tell whether a foot is inside its face, float64 is asked (brick_fine.h). Only those points, held against the reference.
- [`Bricks.TheGraphicsCardGivesTheSameBits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:215): The graphics card runs the same kernel and gives the same bits, answer for answer. Skipped on a computer without one, and in a build without the CUDA toolkit.
- [`Bricks.APartOfTheCubeAnswersWithTheBitsOfTheWhole`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:246): A card that cannot hold all the bricks takes them a part of the cube at a time (plans/VIEWER_FIXES.md, item 4). A part answers its points with the bits of the whole. A point whose walk to a known side leaves the part is left to the whole: never answered otherwise.
- [`Bricks.TheGraphicsCardBuildsTheSameBricks`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:299): The card also builds the bricks, with the same steps and the same bits.
- [`Bricks.BuildingOnTheGpuTakesLittleMoreThanTheBricks`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:328): Building takes little more of the GPU's memory than the bricks do in the end: they grow where they are, never the old beside the new (plans/P6.md, item 3).
- [`Bricks.TheBricksOfTheTestPartsAreTheBitsKept`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:361): The bricks of the test parts stay the same bits when the way they are built changes (plans/P6.md, item 3): their digests are kept in tests/data/bricks/digests.txt. FG_UPDATE_BRICKS=1 writes them anew; the diff must then be read and explained.
- [`Bricks.SeveralSolidsAreAnsweredAsOne`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:532): Several solids are answered as one, with the same bits on the card and on the processor, and a certified answer is true of them all: it has their side and no surface of the whole is nearer.
- [`Bricks.APointTheSolidsDoNotSettleTogetherIsNotCalledOutside`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:598): A point that several solids do not settle together is left with that reason. It is called outside the cube only when it lies outside the cube of every solid.
- [`Bricks.SeveralSolidsAreScoredAsOne`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:631): A tool against several solids, a part and its fixture: the least clearance to any of them.
- [`Bricks.ScoresAreThoseOfTheReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:693): The scores against the reference asked about every ball of every pose.
- [`Bricks.OneCardOrTwoGiveTheSameScores`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:774): The card gives the scores of the processor, bit for bit, also when two engines share the work.
- [`Bricks.OpenPosesAreSettledByTheReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:815): Every third pose is left out and put on the open list instead. The reference then has to bring the same scores.
- [`Bricks.PosesThatMeanNothingAreRefused`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:852)
<!-- context:end -->

## Connections
- [[dot-score()_1]] - `calls` [INFERRED]
- [[APartOfTheCubeAnswersWithTheBitsOfTheWhole]] - `references` [EXTRACTED]
- [[APointTheSolidsDoNotSettleTogetherIsNotCalledOutside]] - `references` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[BuildingOnTheGpuTakesLittleMoreThanTheBricks]] - `references` [EXTRACTED]
- [[EveryAnswerIsWithinItsBoundOfTheReference]] - `references` [EXTRACTED]
- [[OneCardOrTwoGiveTheSameScores]] - `references` [EXTRACTED]
- [[OpenPosesAreSettledByTheReference]] - `references` [EXTRACTED]
- [[PosesThatMeanNothingAreRefused]] - `references` [EXTRACTED]
- [[ScoresAreThoseOfTheReference]] - `references` [EXTRACTED]
- [[SeveralSolidsAreAnsweredAsOne]] - `references` [EXTRACTED]
- [[SeveralSolidsAreScoredAsOne]] - `references` [EXTRACTED]
- [[TheBricksOfTheTestPartsAreTheBitsKept]] - `references` [EXTRACTED]
- [[TheGraphicsCardBuildsTheSameBricks]] - `references` [EXTRACTED]
- [[TheGraphicsCardGivesTheSameBits]] - `references` [EXTRACTED]
- [[TheSecondLookIsRight]] - `references` [EXTRACTED]
- [[add_pose()]] - `calls` [INFERRED]
- [[brick_tables()]] - `calls` [INFERRED]
- [[bricks_of()_1]] - `calls` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[compare()_2]] - `calls` [EXTRACTED]
- [[full_score()]] - `calls` [INFERRED]
- [[full_tier()]] - `calls` [INFERRED]
- [[groups()]] - `calls` [EXTRACTED]
- [[may_look_again()]] - `calls` [INFERRED]
- [[merge()]] - `calls` [INFERRED]
- [[motion_of()]] - `calls` [EXTRACTED]
- [[placed_11]] - `calls` [EXTRACTED]
- [[points_of()_2]] - `calls` [EXTRACTED]
- [[report()_2]] - `calls` [EXTRACTED]
- [[stand()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48
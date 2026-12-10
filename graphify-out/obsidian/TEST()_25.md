---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 354"
location: "L136"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:136](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:136)

graphify keeps one node for all the test cases of a file. They are:

- [`Patch.ASurfaceInPatchesIsTheSurfaceOfTheDefinition`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:136)
- [`Patch.TheNearestPointOfASheetAgreesWithBruteForce`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:208)
- [`Patch.ASmallFaceGetsFewPiecesHoweverItsParameterRuns`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:269): A face whose parameter crawls at one end and races at the other, as on a blend, wants many pieces before their second derivatives change little. When it is small against its solid it gets about as many as its share, and those still make up all of it.
- [`Patch.ASolidWithAWavyTopAgreesWithBruteForce`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:433)
- [`Patch.TheCrossingsOfARayAreCountedAndCertain`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:507): The crossings of a ray with a wavy surface, against the places where the ray passes through its height, looked for in many small steps.
- [`Patch.TheTopOfADomeDoesNotGuessASide`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:589): A dome turned from an arc that meets the axis at a slant: its top has a small dimple, or a small tip. The surface shrinks to a point there and has no normal of its own. From inside, the bottom of the dimple is the nearest place for everything near the axis.
- [`Patch.ATopThatDipsThroughTheBottomLeavesAPocketWithoutASide`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:763): The block's wavy top dips through its bottom. Below the bottom the surface is inside out.
- [`Patch.ExactSolidsThatOverlapOrTouchThemselvesAreFoundWhenEverySolidIsChecked`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:865): The overlap check on every solid (plans/P6.md, item 4): solids with exact faces alone that overlap or touch themselves are found when every solid is checked, as the default does, and not when only solids with freeform faces are, the way before.
- [`Patch.PiecesThatOverlapAreOneBody`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:899): Two pieces in one shell that overlap, as the turns of a tight coil do. They are one body.
- [`FreeformTwin.GivesTheDistancesOfTheExactSolid`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:1188): A solid is written again with freeform surfaces, all of them or half of them, and must give the same distances as with its exact ones.
<!-- context:end -->

## Connections
- [[dot-total()]] - `calls` [INFERRED]
- [[ASmallFaceGetsFewPiecesHoweverItsParameterRuns]] - `references` [EXTRACTED]
- [[ASolidWithAWavyTopAgreesWithBruteForce]] - `references` [EXTRACTED]
- [[ASurfaceInPatchesIsTheSurfaceOfTheDefinition]] - `references` [EXTRACTED]
- [[ATopThatDipsThroughTheBottomLeavesAPocketWithoutASide]] - `references` [EXTRACTED]
- [[ExactSolidsThatOverlapOrTouchThemselvesAreFoundWhenEverySolidIsChecked]] - `references` [EXTRACTED]
- [[Patch_8]] - `references` [EXTRACTED]
- [[PiecesThatOverlapAreOneBody]] - `references` [EXTRACTED]
- [[TheCrossingsOfARayAreCountedAndCertain]] - `references` [EXTRACTED]
- [[TheNearestPointOfASheetAgreesWithBruteForce]] - `references` [EXTRACTED]
- [[TheTopOfADomeDoesNotGuessASide]] - `references` [EXTRACTED]
- [[above()]] - `calls` [INFERRED]
- [[alone()]] - `calls` [EXTRACTED]
- [[area()]] - `calls` [INFERRED]
- [[brute()]] - `calls` [EXTRACTED]
- [[by_definition()_1]] - `calls` [EXTRACTED]
- [[draw()_1]] - `calls` [EXTRACTED]
- [[expect_body()]] - `calls` [EXTRACTED]
- [[full_tier()]] - `calls` [INFERRED]
- [[height_1]] - `calls` [INFERRED]
- [[import_step()]] - `calls` [INFERRED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[sheet()]] - `calls` [EXTRACTED]
- [[two_boxes()]] - `calls` [EXTRACTED]
- [[wavy_block()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_354
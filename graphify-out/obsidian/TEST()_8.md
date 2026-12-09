---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 175"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_175
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:127](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:127)

graphify keeps one node for all the test cases of a file. They are:

- [`Patch.ASurfaceInPatchesIsTheSurfaceOfTheDefinition`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:127)
- [`Patch.TheNearestPointOfASheetAgreesWithBruteForce`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:199)
- [`Patch.ASolidWithAWavyTopAgreesWithBruteForce`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:381)
- [`Patch.TheCrossingsOfARayAreCountedAndCertain`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:455): The crossings of a ray with a wavy surface, against the places where the ray passes through its height, looked for in many small steps.
- [`Patch.TheTopOfADomeDoesNotGuessASide`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:537): A dome turned from an arc that meets the axis at a slant: its top has a small dimple, or a small tip. The surface shrinks to a point there and has no normal of its own. From inside, the bottom of the dimple is the nearest place for everything near the axis.
- [`Patch.ATopThatDipsThroughTheBottomLeavesAPocketWithoutASide`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:711): The block's wavy top dips through its bottom. Below the bottom the surface is inside out.
- [`Patch.PiecesThatOverlapAreOneBody`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:772): Two pieces in one shell that overlap, as the turns of a tight coil do. They are one body.
- [`FreeformTwin.GivesTheDistancesOfTheExactSolid`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:1007): A solid is written again with freeform surfaces, all of them or half of them, and must give the same distances as with its exact ones.
<!-- context:end -->

## Connections
- [[dot-total()]] - `calls` [INFERRED]
- [[ASolidWithAWavyTopAgreesWithBruteForce]] - `references` [EXTRACTED]
- [[ASurfaceInPatchesIsTheSurfaceOfTheDefinition]] - `references` [EXTRACTED]
- [[ATopThatDipsThroughTheBottomLeavesAPocketWithoutASide]] - `references` [EXTRACTED]
- [[Patch_4]] - `references` [EXTRACTED]
- [[PiecesThatOverlapAreOneBody]] - `references` [EXTRACTED]
- [[TheCrossingsOfARayAreCountedAndCertain]] - `references` [EXTRACTED]
- [[TheNearestPointOfASheetAgreesWithBruteForce]] - `references` [EXTRACTED]
- [[TheTopOfADomeDoesNotGuessASide]] - `references` [EXTRACTED]
- [[above()]] - `calls` [INFERRED]
- [[alone()]] - `calls` [EXTRACTED]
- [[brute()]] - `calls` [EXTRACTED]
- [[by_definition()]] - `calls` [EXTRACTED]
- [[draw()]] - `calls` [EXTRACTED]
- [[expect_body()]] - `calls` [EXTRACTED]
- [[full_tier()]] - `calls` [INFERRED]
- [[height]] - `calls` [INFERRED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[sheet()]] - `calls` [EXTRACTED]
- [[wavy_block()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_175
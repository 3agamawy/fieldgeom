---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 175"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_175
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:126](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:126)

graphify keeps one node for all the test cases of a file. They are:

- [`Patch.ASurfaceInPatchesIsTheSurfaceOfTheDefinition`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:126)
- [`Patch.TheNearestPointOfASheetAgreesWithBruteForce`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:198)
- [`Patch.ASolidWithAWavyTopAgreesWithBruteForce`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:380)
- [`Patch.ASurfaceThatPassesThroughItselfHasNoInside`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:454): A closed shell that is not the boundary of a solid (OPEN_QUESTIONS.md, A7): the wavy top dips through the bottom. No side of such a solid may be called certain.
- [`FreeformTwin.GivesTheDistancesOfTheExactSolid`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:606): A solid is written again with freeform surfaces, all of them or half of them, and must give the same distances as with its exact ones.
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[ASolidWithAWavyTopAgreesWithBruteForce]] - `references` [EXTRACTED]
- [[ASurfaceInPatchesIsTheSurfaceOfTheDefinition]] - `references` [EXTRACTED]
- [[ASurfaceThatPassesThroughItselfHasNoInside]] - `references` [EXTRACTED]
- [[Patch]] - `references` [EXTRACTED]
- [[TheNearestPointOfASheetAgreesWithBruteForce]] - `references` [EXTRACTED]
- [[alone()]] - `calls` [EXTRACTED]
- [[brute()]] - `calls` [EXTRACTED]
- [[by_definition()]] - `calls` [EXTRACTED]
- [[draw()]] - `calls` [EXTRACTED]
- [[full_tier()]] - `calls` [INFERRED]
- [[height]] - `calls` [INFERRED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[sheet()]] - `calls` [EXTRACTED]
- [[wavy_block()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_175
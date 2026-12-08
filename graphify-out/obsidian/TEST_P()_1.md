---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 75"
location: "L606"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_75
---

# TEST_P()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:606](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:606)

graphify keeps one node for all the test cases of a file. They are:

- [`Patch.ASurfaceInPatchesIsTheSurfaceOfTheDefinition`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:126)
- [`Patch.TheNearestPointOfASheetAgreesWithBruteForce`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:198)
- [`Patch.ASolidWithAWavyTopAgreesWithBruteForce`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:380)
- [`Patch.ASurfaceThatPassesThroughItselfHasNoInside`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:454): A closed shell that is not the boundary of a solid (OPEN_QUESTIONS.md, A7): the wavy top dips through the bottom. No side of such a solid may be called certain.
- [`FreeformTwin.GivesTheDistancesOfTheExactSolid`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:606): A solid is written again with freeform surfaces, all of them or half of them, and must give the same distances as with its exact ones.
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[FreeformTwin]] - `references` [EXTRACTED]
- [[GivesTheDistancesOfTheExactSolid]] - `references` [EXTRACTED]
- [[draw()]] - `calls` [EXTRACTED]
- [[full_tier()]] - `calls` [INFERRED]
- [[import_step()]] - `calls` [INFERRED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[rewrite()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_75
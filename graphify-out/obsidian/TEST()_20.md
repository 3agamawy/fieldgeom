---
source_file: "tests/solid_leaf_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L160"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[solid_leaf_test.cpp]] · [tests/solid_leaf_test.cpp:160](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:160)

graphify keeps one node for all the test cases of a file. They are:

- [`SolidLeaf.AloneItAnswersAsItsFaceSet`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:160): ------------------------------------------------------------------------------- alone A graph that is one imported solid gives the face set's own answer, with its status.
- [`SolidLeaf.PlacedAndScaledItAnswersLikeItsTwin`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:204): ------------------------------------------------------------------------------ placed Turned, moved and scaled, the solid answers in world coordinates like its twin.
- [`SolidLeaf.AShearedPlacementIsRefused`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:268): A placement that is not a rotation with a uniform scale is refused, as for a primitive.
- [`SolidLeaf.InsideBooleansItBehavesLikeItsTwin`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:283): ------------------------------------------------------------------------- in Booleans The imported box with a hole drilled by a primitive cylinder and a primitive ball added at a corner: the solid takes part in min, max and the witness check like any other leaf.
- [`SolidLeaf.ASolidUsedTwiceIsSharedAndKeepsItsPlacements`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:330): One solid used twice is one resource, two leaves and two placements.
- [`SolidLeaf.CompileSaysWhatIsWrongWithAResource`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:357): ------------------------------------------------------------------- what is refused
- [`SolidLeaf.ASolidThatIsNotExactMustSaySo`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:383): A node may not claim more than its solid can give: "exact" needs every face evaluated and a closed shell. Stated as not exact, the same solid compiles and never certifies a wrong answer.
- [`SolidLeaf.AWitnessDoesNotCertifyAPointWhoseSideIsNotKnown`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:440): The witness check completes a result only on the side the point is known to be on (ARCHITECTURE 6.2). Next to a face that is not evaluated the side is not known, and a surface point found elsewhere then says only how far the surface is at most. Calling that certified gave answers like "0, give or take 39.5 mm, certified" on a public propeller file (found after part 2d).
- [`SolidLeaf.AnOpenOrUnboundedSolidPromisesNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/solid_leaf_test.cpp:488): An open shell and a solid with a face that has no box compile when they say what they are, and then promise nothing anywhere.
<!-- context:end -->

## Connections
- [[AShearedPlacementIsRefused]] - `references` [EXTRACTED]
- [[ASolidThatIsNotExactMustSaySo]] - `references` [EXTRACTED]
- [[ASolidUsedTwiceIsSharedAndKeepsItsPlacements]] - `references` [EXTRACTED]
- [[AWitnessDoesNotCertifyAPointWhoseSideIsNotKnown]] - `references` [EXTRACTED]
- [[AloneItAnswersAsItsFaceSet]] - `references` [EXTRACTED]
- [[AnOpenOrUnboundedSolidPromisesNothing]] - `references` [EXTRACTED]
- [[CompileSaysWhatIsWrongWithAResource]] - `references` [EXTRACTED]
- [[InsideBooleansItBehavesLikeItsTwin]] - `references` [EXTRACTED]
- [[PlacedAndScaledItAnswersLikeItsTwin]] - `references` [EXTRACTED]
- [[SolidLeaf]] - `references` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[both()_1]] - `calls` [EXTRACTED]
- [[code_of()]] - `calls` [INFERRED]
- [[compare()_1]] - `calls` [EXTRACTED]
- [[cylinder_at()]] - `calls` [INFERRED]
- [[dot()_2]] - `calls` [INFERRED]
- [[full_tier()]] - `calls` [INFERRED]
- [[import_step()]] - `calls` [INFERRED]
- [[load()_1]] - `calls` [EXTRACTED]
- [[moved()_2]] - `calls` [INFERRED]
- [[only()]] - `calls` [EXTRACTED]
- [[place()_2]] - `calls` [EXTRACTED]
- [[placed()_1]] - `calls` [EXTRACTED]
- [[random_point()]] - `calls` [INFERRED]
- [[solid_leaf_test.cpp]] - `contains` [EXTRACTED]
- [[solid_points()]] - `calls` [INFERRED]
- [[with_unevaluated_splines()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts
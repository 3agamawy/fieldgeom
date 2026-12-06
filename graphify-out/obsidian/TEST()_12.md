---
source_file: "tests/eval_test.cpp"
type: "code"
community: "View Page Builder"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[eval_test.cpp]] · [tests/eval_test.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:65)

graphify keeps one node for all the test cases of a file. They are:

- [`Eval.TheTapeAgreesWithAPlainEvaluationOfTheGraph`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:65)
- [`Eval.WhatAResultPromisesHoldsOnRandomBooleanScenes`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:85): P2 criterion 3. A result may be vague, but it may not be wrong: the surface is never nearer than a result says, a certified distance is the distance, and the sign is the sign.
- [`Eval.DeclaredClassesAreTrue`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:155): P2 criterion 4. A side that the graph declares exact is exact with no help from the witness check, and a side declared a lower bound is at least that.
- [`Eval.ACreaseIsNotClaimedExact`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:195): The known case where min/max is not the distance: outside the corner of an intersection.
- [`Eval.TheBlockWithAHole`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:224): P2 criterion 5, by hand.
- [`Eval.UnionOfTwoSpheres`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:273)
- [`Eval.OffsetsScaleAndComplement`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:309)
- [`Eval.TouchingPartsReportABoundOnly`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:355): P2 criterion 6: parts that touch tie, and a tie is never certified.
- [`Eval.ABatchEqualsOnePointAtATimeForAnyNumberOfThreads`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:382)
- [`Eval.RangesContainTheFieldOverABox`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/eval_test.cpp:410)
<!-- context:end -->

## Connections
- [[ABatchEqualsOnePointAtATimeForAnyNumberOfThreads]] - `references` [EXTRACTED]
- [[ACreaseIsNotClaimedExact]] - `references` [EXTRACTED]
- [[DeclaredClassesAreTrue]] - `references` [EXTRACTED]
- [[Eval]] - `references` [EXTRACTED]
- [[OffsetsScaleAndComplement]] - `references` [EXTRACTED]
- [[RangesContainTheFieldOverABox]] - `references` [EXTRACTED]
- [[TheBlockWithAHole]] - `references` [EXTRACTED]
- [[TheTapeAgreesWithAPlainEvaluationOfTheGraph]] - `references` [EXTRACTED]
- [[TouchingPartsReportABoundOnly]] - `references` [EXTRACTED]
- [[UnionOfTwoSpheres]] - `references` [EXTRACTED]
- [[WhatAResultPromisesHoldsOnRandomBooleanScenes]] - `references` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[block_with_hole()]] - `calls` [EXTRACTED]
- [[build()]] - `calls` [EXTRACTED]
- [[changes_sign_near()]] - `calls` [INFERRED]
- [[eval_test.cpp]] - `contains` [EXTRACTED]
- [[evaluate()]] - `calls` [INFERRED]
- [[plain_field()]] - `calls` [INFERRED]
- [[random_point()]] - `calls` [INFERRED]
- [[random_scene()]] - `calls` [INFERRED]
- [[surface_cloud()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder
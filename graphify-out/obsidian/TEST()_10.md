---
source_file: "tests/fingerprint_test.cpp"
type: "code"
community: "Community 178"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_178
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_test.cpp]] · [tests/fingerprint_test.cpp:75](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:75)

graphify keeps one node for all the test cases of a file. They are:

- [`Fingerprint.AMovedOrTurnedPartKeepsIt`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:75): Mark 1. The code never changes. The text has six digits after the point, and the last of them may change when a number lies right between two.
- [`Fingerprint.ItHoldsForMostPartsWhoseNumbersWereRounded`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:98): A part that another program moved and saved again: its numbers are rounded. The code holds only while no number lies that close to the middle between two steps, so it is a share and no promise.
- [`Fingerprint.TheWayOfWritingDoesNotMatter`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:128): The same part in another unit, in another order or with its seam elsewhere.
- [`Fingerprint.DifferentPartsHaveDifferentOnes`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:145)
- [`Fingerprint.APartThatIsAThousandthLongerHasAnotherOne`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:165): Mark 2, as a whole: a dimension of the part is 0.001 mm larger or smaller.
- [`Fingerprint.EveryNumberOfThePartCounts`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:199): Mark 2, number by number: every radius, every distance, every direction, every corner.
- [`Fingerprint.AMirroredPartHasAnotherOneUnlessItIsTheSamePart`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:302)
- [`Fingerprint.TheEquationGivesTheDistancesOfTheEngine`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:333): Mark 3. Nothing but the text goes into the second solid.
- [`Fingerprint.APartThatIsNotAllThereSaysSo`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:373): Mark 4. A B-spline curve without its points, one with a negative weight, a face that is not there.
- [`Fingerprint.APartWithFreeformFacesHasAFullOneThatMovesWithIt`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:394)
- [`Fingerprint.EveryControlPointOfAFreeformFaceCounts`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:410): One control point of a freeform surface or of the curve it sweeps, 0.001 mm away.
- [`Fingerprint.WhereASweptCurveIsWrittenDoesNotMatter`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:471): Where round its axis the curve of a revolution lies, and where along its way the curve of an extrusion lies, says nothing about the shape.
- [`Fingerprint.TheEquationOfAFreeformPartGivesTheDistancesOfTheEngine`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:506): Mark 3 for freeform faces. The text gives every place to 0.000001 mm, so the solid it describes lies that close to the engine's: the two answers, each with its stated bound and that much more, must overlap.
- [`Fingerprint.ADamagedTextDoesNoHarm`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:551): A damaged text is refused or gives some other solid. It never does anything worse.
<!-- context:end -->

## Connections
- [[ADamagedTextDoesNoHarm]] - `references` [EXTRACTED]
- [[AMirroredPartHasAnotherOneUnlessItIsTheSamePart]] - `references` [EXTRACTED]
- [[AMovedOrTurnedPartKeepsIt]] - `references` [EXTRACTED]
- [[APartThatIsAThousandthLongerHasAnotherOne]] - `references` [EXTRACTED]
- [[APartThatIsNotAllThereSaysSo]] - `references` [EXTRACTED]
- [[APartWithFreeformFacesHasAFullOneThatMovesWithIt]] - `references` [EXTRACTED]
- [[DifferentPartsHaveDifferentOnes]] - `references` [EXTRACTED]
- [[EveryControlPointOfAFreeformFaceCounts]] - `references` [EXTRACTED]
- [[EveryNumberOfThePartCounts]] - `references` [EXTRACTED]
- [[Fingerprint_4]] - `references` [EXTRACTED]
- [[ItHoldsForMostPartsWhoseNumbersWereRounded]] - `references` [EXTRACTED]
- [[TheEquationGivesTheDistancesOfTheEngine]] - `references` [EXTRACTED]
- [[TheEquationOfAFreeformPartGivesTheDistancesOfTheEngine]] - `references` [EXTRACTED]
- [[TheWayOfWritingDoesNotMatter]] - `references` [EXTRACTED]
- [[WhereASweptCurveIsWrittenDoesNotMatter]] - `references` [EXTRACTED]
- [[any_place()_2]] - `calls` [EXTRACTED]
- [[code_of()_1]] - `calls` [EXTRACTED]
- [[fingerprint()_1]] - `calls` [INFERRED]
- [[fingerprint_test.cpp]] - `contains` [EXTRACTED]
- [[full_tier()]] - `calls` [INFERRED]
- [[import_step()]] - `calls` [INFERRED]
- [[in_frame()]] - `calls` [INFERRED]
- [[mirrored()]] - `calls` [EXTRACTED]
- [[model_of()]] - `calls` [EXTRACTED]
- [[moved()_2]] - `calls` [INFERRED]
- [[read_equation()]] - `calls` [INFERRED]
- [[stretched()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_178
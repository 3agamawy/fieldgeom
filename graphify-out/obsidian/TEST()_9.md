---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 173"
location: "L180"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:180](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:180)

graphify keeps one node for all the test cases of a file. They are:

- [`RoundEdits.DistancesNearAnEditHoldTheTruthAndCertifiedMeansCertified`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:180): Marks 126 and 127: after a new size, a new place and a removal, every answer near the feature holds the true distance within its stated bound, and no answer is called certified that is not.
- [`RoundEdits.NewFacesNameTheirEditAndUntouchedFacesKeepTheirRecord`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:235): Mark 128: a face the edit made names the edit, and every other face has the record it had.
- [`RoundEdits.EveryEditSaysWhatTheFeatureIsNow`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:290): Mark 129: the state of the feature after each edit, the cases that reach a neighbour or the outside of the part included, and the refusals.
- [`RoundEdits.UndoGivesThePartBackAndTheStateNumberNeverGoesBack`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:440): Mark 130, and the number behind marks 138 to 141: undo gives the part back bit for bit, redo gives the edit back, and the state number goes up every time and never comes back.
- [`RoundEdits.ADesignChangedInPlaceAnswersAsTheFileReadColdWithThatValue`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:525): Mark 135 on the processor: a design changed in place answers bit for bit as the same file read cold with that value. And the state number counts it.
- [`RoundEdits.AfterAChangeInPlaceTheGpuAnswersWithinItsBound`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:578): Mark 135 on the GPU: after a change in place the GPU's answers lie within their stated bound of what the reference gives for the same file read cold with that value.
- [`RoundEdits.TheListWithStatesIsOneJsonForEveryClient`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:651): The list every client gets.
- [`RoundEdits.ThePlacementsOfAnAssemblyKeepTheirNumbersThroughAnEdit`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:667): Mark 128 for a part that stands in an assembly twice. An edit adds placements of its own (its plug and its cutter, under each placement of the part). The placements that were there keep their numbers, so every face the edit did not touch keeps its record in both.
- [`RoundEdits.TheKeptPointsAreFilledAgainOnlyNearTheEdit`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:748): Mark 100 for an edit of an imported part: the kept points are made again in the boxes of the edit's own pieces only. What comes out has the cells of a new cache, and every point of it holds against the edited field.
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-now()]] - `calls` [INFERRED]
- [[dot-stepped()]] - `calls` [INFERRED]
- [[ADesignChangedInPlaceAnswersAsTheFileReadColdWithThatValue]] - `references` [EXTRACTED]
- [[AfterAChangeInPlaceTheGpuAnswersWithinItsBound]] - `references` [EXTRACTED]
- [[DistancesNearAnEditHoldTheTruthAndCertifiedMeansCertified]] - `references` [EXTRACTED]
- [[EveryEditSaysWhatTheFeatureIsNow]] - `references` [EXTRACTED]
- [[NewFacesNameTheirEditAndUntouchedFacesKeepTheirRecord]] - `references` [EXTRACTED]
- [[RoundEdits]] - `references` [EXTRACTED]
- [[SurfaceCells]] - `references` [INFERRED]
- [[TheKeptPointsAreFilledAgainOnlyNearTheEdit]] - `references` [EXTRACTED]
- [[TheListWithStatesIsOneJsonForEveryClient]] - `references` [EXTRACTED]
- [[ThePlacementsOfAnAssemblyKeepTheirNumbersThroughAnEdit]] - `references` [EXTRACTED]
- [[UndoGivesThePartBackAndTheStateNumberNeverGoesBack]] - `references` [EXTRACTED]
- [[answers()]] - `calls` [EXTRACTED]
- [[bits_at()]] - `calls` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]
- [[entry()_1]] - `calls` [EXTRACTED]
- [[hold()]] - `calls` [EXTRACTED]
- [[move()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[read_file()_3]] - `calls` [EXTRACTED]
- [[removal()]] - `calls` [EXTRACTED]
- [[report()_2]] - `calls` [EXTRACTED]
- [[resize()]] - `calls` [EXTRACTED]
- [[shape_text()]] - `calls` [EXTRACTED]
- [[u_4]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_173
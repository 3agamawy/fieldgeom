---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L162"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# TEST_F()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:162](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:162)

graphify keeps one node for all the test cases of a file. They are:

- [`ServiceTest.AProbeGivesTheEnginesOwnNumbersBitForBit`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:162): Mark 43.
- [`ServiceTest.AClickFindsTheFaceAndRespectsTheCut`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:200)
- [`ServiceTest.ACutAndTheSolidComeAsPacks`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:239)
- [`ServiceTest.TheMapFindsAStepOfATenthOfAMillimetre`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:301): Mark 47.
- [`ServiceTest.WhatWasNotReadIsSaid`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:325): Mark 48: what the reader did not convert is in what the page is given, with the reason.
- [`ServiceTest.EverySolidIsSearchedForASurfaceThroughItself`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:366)
- [`ServiceFreeformCheckTest.OnlyFreeformSolidsAreSearchedWhenSoConfigured`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:371)
- [`ServiceTest.APickedFaceGivesTheNumbersOfTheFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:380): plans/VIEWER_FIXES.md, item 5, E4: the page is given the loosest seams of the file, each with its edge, its faces and its gap, loosest first. The numbers of a picked face are the generator's (tools/gen_step_fixtures.py), at full precision (plans/VIEWER_FIXES.md, item 10).
- [`ServiceTest.APickedFaceOfADesignGivesItsSizes`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:475): A picked face of a design gives the sizes of the shape behind it as the design states them, each with its parameter, the feature that names the face, and the face as it is on the part.
- [`ServiceTest.TheLoosestSeamsAreListed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:548)
- [`ServiceTest.AClosedModelLeavesNothingBehind`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:578): Mark 45.
- [`ServiceCardTest.OpenFilesShareTheMemoryAndTheStateSaysHowMuch`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:624): The open files share the memory for bricks, the state says how much, and closing a file gives its memory back (plans/P6.md, item 1).
- [`ServiceTest.OnlyItsOwnPageMayAsk`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:660): Mark 46.
- [`ServiceTest.WithoutAnAddressOnlyThisComputerIsServed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:701): Item 11 of docs/plans/VIEWER_FIXES.md. Without --listen: this computer only, as before (mark 46). 127.0.0.2 stands for an address on the network: Windows answers on all of 127.x.x.x.
- [`ServiceListen.AnAddressToListenOnIsServedWithTheKeyOnly`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:718): With --listen: that address, with the key, from a page of that address; nothing else.
- [`ServiceListen.EveryAddressAtOnceIsNotTaken`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:764): Every address at once would answer on every network, and no Host could be checked.
- [`ServiceDocumentTest.TheDocumentIsWhatTheEngineAndTheCommandLineGive`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:854): Marks 125 and 131: the page's numbers are the engine's and the command line's.
- [`ServiceDocumentTest.AChangeInPlaceAnswersAsAColdReloadAndKeepsTheModel`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:959): Marks 135 to 137: a change in place answers as the same file read cold with that value, the model keeps its number, and the time of both is measured.
- [`ServiceDocumentTest.UndoThroughTheServiceGivesThePartBack`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:1026): Mark 132: after a row of edits, undoing all of them gives the part back. And redo the edits.
- [`ServiceDocumentTest.ResultsMadeBeforeAnEditAreMarkedUntilTheyAreRunAgain`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:1110): Marks 138 to 141: after an edit every earlier result is marked, none is hidden, none is run again by itself, a new run is current, and an undo clears no mark.
- [`ServiceDocumentTest.TheScanReadOutIsTheEnginesOwn`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:1174): Mark 106: the read-out of a scan is the engine's, with certified apart from bound-only, and the coverage of every face.
- [`ServiceDocumentTest.CurvatureAndTheChecksAreTheEnginesOwnAnswers`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:1244): Marks 111 and 117: curvature and the checks are the engine's own answers, and every number of a check has its status.
- [`ServiceDocumentTest.TheThreeWaysToAPictureComeFromOneService`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:1345): Step #8 through the service: the three ways to a picture of the same part, each asked for by its own request, each with its labels.
- [`ServiceDocumentTest.TheRequestsAreListedAndNoneIsASweepOrABatch`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:1520): Mark 133: what the service can be asked. Sweeps over many versions, tool sweeps of a fixture and bulk batches of points stay with the command line, Python and background jobs.
<!-- context:end -->

## Connections
- [[dot-change()]] - `calls` [EXTRACTED]
- [[dot-drop()]] - `calls` [EXTRACTED]
- [[dot-edit()_1]] - `calls` [EXTRACTED]
- [[dot-ended()]] - `calls` [EXTRACTED]
- [[dot-get()_6]] - `calls` [EXTRACTED]
- [[dot-id_of()]] - `calls` [EXTRACTED]
- [[dot-listed()]] - `calls` [EXTRACTED]
- [[dot-load()_2]] - `calls` [EXTRACTED]
- [[dot-load_shape()]] - `calls` [EXTRACTED]
- [[dot-load_text()]] - `calls` [EXTRACTED]
- [[dot-meta()]] - `calls` [EXTRACTED]
- [[dot-post()]] - `calls` [EXTRACTED]
- [[dot-probe()_3]] - `calls` [EXTRACTED]
- [[dot-result()_2]] - `calls` [EXTRACTED]
- [[dot-round_at()]] - `calls` [EXTRACTED]
- [[dot-same()_1]] - `calls` [EXTRACTED]
- [[dot-scattered()]] - `calls` [EXTRACTED]
- [[dot-shape_path()]] - `calls` [EXTRACTED]
- [[dot-step_path()]] - `calls` [EXTRACTED]
- [[AChangeInPlaceAnswersAsAColdReloadAndKeepsTheModel]] - `references` [EXTRACTED]
- [[AClickFindsTheFaceAndRespectsTheCut]] - `references` [EXTRACTED]
- [[AClosedModelLeavesNothingBehind]] - `references` [EXTRACTED]
- [[ACutAndTheSolidComeAsPacks]] - `references` [EXTRACTED]
- [[APickedFaceGivesTheNumbersOfTheFile]] - `references` [EXTRACTED]
- [[APickedFaceOfADesignGivesItsSizes]] - `references` [EXTRACTED]
- [[AProbeGivesTheEnginesOwnNumbersBitForBit]] - `references` [EXTRACTED]
- [[CurvatureAndTheChecksAreTheEnginesOwnAnswers]] - `references` [EXTRACTED]
- [[EverySolidIsSearchedForASurfaceThroughItself]] - `references` [EXTRACTED]
- [[OnlyFreeformSolidsAreSearchedWhenSoConfigured]] - `references` [EXTRACTED]
- [[OnlyItsOwnPageMayAsk]] - `references` [EXTRACTED]
- [[OpenFilesShareTheMemoryAndTheStateSaysHowMuch]] - `references` [EXTRACTED]
- [[ResultsMadeBeforeAnEditAreMarkedUntilTheyAreRunAgain]] - `references` [EXTRACTED]
- [[ServiceCardTest]] - `references` [EXTRACTED]
- [[ServiceDocumentTest]] - `references` [EXTRACTED]
- [[ServiceFreeformCheckTest]] - `references` [EXTRACTED]
- [[ServiceTest]] - `references` [EXTRACTED]
- [[TheDocumentIsWhatTheEngineAndTheCommandLineGive]] - `references` [EXTRACTED]
- [[TheLoosestSeamsAreListed]] - `references` [EXTRACTED]
- [[TheMapFindsAStepOfATenthOfAMillimetre]] - `references` [EXTRACTED]
- [[TheRequestsAreListedAndNoneIsASweepOrABatch]] - `references` [EXTRACTED]
- [[TheScanReadOutIsTheEnginesOwn]] - `references` [EXTRACTED]
- [[TheThreeWaysToAPictureComeFromOneService]] - `references` [EXTRACTED]
- [[UndoThroughTheServiceGivesThePartBack]] - `references` [EXTRACTED]
- [[WhatWasNotReadIsSaid]] - `references` [EXTRACTED]
- [[WithoutAnAddressOnlyThisComputerIsServed]] - `references` [EXTRACTED]
- [[bits()]] - `calls` [EXTRACTED]
- [[crossings()_1]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[number()_9]] - `calls` [EXTRACTED]
- [[parse()]] - `calls` [EXTRACTED]
- [[run()_5]] - `calls` [INFERRED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[slurp()]] - `calls` [EXTRACTED]
- [[step()_1]] - `calls` [EXTRACTED]
- [[stl()]] - `calls` [EXTRACTED]
- [[u_4]] - `calls` [INFERRED]
- [[unpack()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43
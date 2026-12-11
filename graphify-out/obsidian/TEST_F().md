---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L153"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# TEST_F()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:153](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:153)

graphify keeps one node for all the test cases of a file. They are:

- [`ServiceTest.AProbeGivesTheEnginesOwnNumbersBitForBit`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:153): Mark 43.
- [`ServiceTest.AClickFindsTheFaceAndRespectsTheCut`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:191)
- [`ServiceTest.ACutAndTheSolidComeAsPacks`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:230)
- [`ServiceTest.TheMapFindsAStepOfATenthOfAMillimetre`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:292): Mark 47.
- [`ServiceTest.WhatWasNotReadIsSaid`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:316): Mark 48: what the reader did not convert is in what the page is given, with the reason.
- [`ServiceTest.EverySolidIsSearchedForASurfaceThroughItself`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:357)
- [`ServiceFreeformCheckTest.OnlyFreeformSolidsAreSearchedWhenSoConfigured`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:362)
- [`ServiceTest.APickedFaceGivesTheNumbersOfTheFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:371): plans/VIEWER_FIXES.md, item 5, E4: the page is given the loosest seams of the file, each with its edge, its faces and its gap, loosest first. The numbers of a picked face are the generator's (tools/gen_step_fixtures.py), at full precision (plans/VIEWER_FIXES.md, item 10).
- [`ServiceTest.APickedFaceOfADesignGivesItsSizes`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:466): A picked face of a design gives the sizes of the shape behind it as the design states them, each with its parameter, the feature that names the face, and the face as it is on the part.
- [`ServiceTest.TheLoosestSeamsAreListed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:539)
- [`ServiceTest.AClosedModelLeavesNothingBehind`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:569): Mark 45.
- [`ServiceCardTest.OpenFilesShareTheMemoryAndTheStateSaysHowMuch`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:615): The open files share the memory for bricks, the state says how much, and closing a file gives its memory back (plans/P6.md, item 1).
- [`ServiceTest.OnlyItsOwnPageMayAsk`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:651): Mark 46.
- [`ServiceTest.WithoutAnAddressOnlyThisComputerIsServed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:692): Item 11 of docs/plans/VIEWER_FIXES.md. Without --listen: this computer only, as before (mark 46). 127.0.0.2 stands for an address on the network: Windows answers on all of 127.x.x.x.
- [`ServiceListen.AnAddressToListenOnIsServedWithTheKeyOnly`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:709): With --listen: that address, with the key, from a page of that address; nothing else.
- [`ServiceListen.EveryAddressAtOnceIsNotTaken`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:755): Every address at once would answer on every network, and no Host could be checked.
<!-- context:end -->

## Connections
- [[dot-drop()]] - `calls` [EXTRACTED]
- [[dot-ended()]] - `calls` [EXTRACTED]
- [[dot-get()_6]] - `calls` [EXTRACTED]
- [[dot-id_of()]] - `calls` [EXTRACTED]
- [[dot-load()_2]] - `calls` [EXTRACTED]
- [[dot-meta()]] - `calls` [EXTRACTED]
- [[dot-post()]] - `calls` [EXTRACTED]
- [[dot-result()_2]] - `calls` [EXTRACTED]
- [[AClickFindsTheFaceAndRespectsTheCut]] - `references` [EXTRACTED]
- [[AClosedModelLeavesNothingBehind]] - `references` [EXTRACTED]
- [[ACutAndTheSolidComeAsPacks]] - `references` [EXTRACTED]
- [[APickedFaceGivesTheNumbersOfTheFile]] - `references` [EXTRACTED]
- [[APickedFaceOfADesignGivesItsSizes]] - `references` [EXTRACTED]
- [[AProbeGivesTheEnginesOwnNumbersBitForBit]] - `references` [EXTRACTED]
- [[EverySolidIsSearchedForASurfaceThroughItself]] - `references` [EXTRACTED]
- [[OnlyFreeformSolidsAreSearchedWhenSoConfigured]] - `references` [EXTRACTED]
- [[OnlyItsOwnPageMayAsk]] - `references` [EXTRACTED]
- [[OpenFilesShareTheMemoryAndTheStateSaysHowMuch]] - `references` [EXTRACTED]
- [[ServiceCardTest]] - `references` [EXTRACTED]
- [[ServiceFreeformCheckTest]] - `references` [EXTRACTED]
- [[ServiceTest]] - `references` [EXTRACTED]
- [[TheLoosestSeamsAreListed]] - `references` [EXTRACTED]
- [[TheMapFindsAStepOfATenthOfAMillimetre]] - `references` [EXTRACTED]
- [[WhatWasNotReadIsSaid]] - `references` [EXTRACTED]
- [[WithoutAnAddressOnlyThisComputerIsServed]] - `references` [EXTRACTED]
- [[bits()]] - `calls` [EXTRACTED]
- [[crossings()]] - `calls` [EXTRACTED]
- [[number()_8]] - `calls` [EXTRACTED]
- [[parse()]] - `calls` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[slurp()]] - `calls` [EXTRACTED]
- [[step()]] - `calls` [EXTRACTED]
- [[stl()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43
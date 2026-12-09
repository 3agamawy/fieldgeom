---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 304"
location: "L598"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_304
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:598](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:598)

graphify keeps one node for all the test cases of a file. They are:

- [`ServiceTest.AProbeGivesTheEnginesOwnNumbersBitForBit`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:152): Mark 43.
- [`ServiceTest.AClickFindsTheFaceAndRespectsTheCut`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:190)
- [`ServiceTest.ACutAndTheSolidComeAsPacks`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:229)
- [`ServiceTest.TheMapFindsAStepOfATenthOfAMillimetre`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:291): Mark 47.
- [`ServiceTest.WhatWasNotReadIsSaid`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:315): Mark 48: what the reader did not convert is in what the page is given, with the reason.
- [`ServiceTest.APickedFaceGivesTheNumbersOfTheFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:343): plans/VIEWER_FIXES.md, item 5, E4: the page is given the loosest seams of the file, each with its edge, its faces and its gap, loosest first. The numbers of a picked face are the generator's (tools/gen_step_fixtures.py), at full precision (plans/VIEWER_FIXES.md, item 10).
- [`ServiceTest.TheLoosestSeamsAreListed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:430)
- [`ServiceTest.AClosedModelLeavesNothingBehind`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:458): Mark 45.
- [`ServiceCardTest.OpenFilesShareTheMemoryAndTheStateSaysHowMuch`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:504): The open files share the memory for bricks, the state says how much, and closing a file gives its memory back (plans/P6.md, item 1).
- [`ServiceTest.OnlyItsOwnPageMayAsk`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:540): Mark 46.
- [`ServiceTest.WithoutAnAddressOnlyThisComputerIsServed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:581): Item 11 of docs/plans/VIEWER_FIXES.md. Without --listen: this computer only, as before (mark 46). 127.0.0.2 stands for an address on the network: Windows answers on all of 127.x.x.x.
- [`ServiceListen.AnAddressToListenOnIsServedWithTheKeyOnly`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:598): With --listen: that address, with the key, from a page of that address; nothing else.
- [`ServiceListen.EveryAddressAtOnceIsNotTaken`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:644): Every address at once would answer on every network, and no Host could be checked.
<!-- context:end -->

## Connections
- [[AnAddressToListenOnIsServedWithTheKeyOnly]] - `references` [EXTRACTED]
- [[EveryAddressAtOnceIsNotTaken]] - `references` [EXTRACTED]
- [[ServiceListen]] - `references` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[status_7]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_304
---
source_file: "tests/shape_test.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_test.cpp]] · [tests/shape_test.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:35)

graphify keeps one node for all the test cases of a file. They are:

- [`JsonReader.ReadsEveryKindOfValue`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:35): ------------------------------------------------------------------------------ the JSON reader
- [`JsonReader.TextReadsBackAsItWasWritten`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:62)
- [`JsonReader.ANumberReadsBackToTheSameBits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:80)
- [`JsonReader.WhatIsNotJsonIsRefusedWithThePlace`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:108)
- [`Shape.SavedLoadedAndSavedAgainIsTheSameBytes`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:232)
- [`Shape.TheStoredFilesAreTheShapesBuiltInCode`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:253): The two shapes are also files under tests/data/shape, for the tool's tests and for people to read. To store them again after a deliberate change, run the tests once with FG_UPDATE_SHAPES=1 and read the difference before committing it.
- [`Shape.TheLoadedGraphProbesBitForBitLikeTheOneBuiltInCode`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:276)
- [`Shape.ANumberKeepsEveryBitAndMinusZeroItsSign`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:301)
- [`Shape.EveryDamagedOrUnknownInputIsRefusedWithItsReason`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:326)
- [`Shape.WhatIsLeftOutOrOutOfOrderIsStillRead`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:400)
- [`Shape.CorruptedCopiesNeverCrashAndAreNeverHalfRead`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:420)
<!-- context:end -->

## Connections
- [[dot-has_errors()]] - `calls` [INFERRED]
- [[ANumberKeepsEveryBitAndMinusZeroItsSign]] - `references` [EXTRACTED]
- [[ANumberReadsBackToTheSameBits]] - `references` [EXTRACTED]
- [[CorruptedCopiesNeverCrashAndAreNeverHalfRead]] - `references` [EXTRACTED]
- [[EveryDamagedOrUnknownInputIsRefusedWithItsReason]] - `references` [EXTRACTED]
- [[JsonReader]] - `references` [EXTRACTED]
- [[ReadsEveryKindOfValue]] - `references` [EXTRACTED]
- [[SavedLoadedAndSavedAgainIsTheSameBytes]] - `references` [EXTRACTED]
- [[Shape_11]] - `references` [EXTRACTED]
- [[TextReadsBackAsItWasWritten]] - `references` [EXTRACTED]
- [[TheLoadedGraphProbesBitForBitLikeTheOneBuiltInCode]] - `references` [EXTRACTED]
- [[TheStoredFilesAreTheShapesBuiltInCode]] - `references` [EXTRACTED]
- [[WhatIsLeftOutOrOutOfOrderIsStillRead]] - `references` [EXTRACTED]
- [[WhatIsNotJsonIsRefusedWithThePlace]] - `references` [EXTRACTED]
- [[bits()]] - `calls` [EXTRACTED]
- [[block_with_hole()_1]] - `calls` [EXTRACTED]
- [[edited()_1]] - `calls` [EXTRACTED]
- [[one_of_everything()]] - `calls` [EXTRACTED]
- [[points()]] - `calls` [EXTRACTED]
- [[same_bits()]] - `calls` [EXTRACTED]
- [[shape_test.cpp]] - `contains` [EXTRACTED]
- [[stored()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission
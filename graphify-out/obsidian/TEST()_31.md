---
source_file: "tests/api_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:83](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:83)

graphify keeps one node for all the test cases of a file. They are:

- [`Engine.HasAVersionAndReadsStep`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:83)
- [`Engine.AnImportGivesWhatTheReaderGives`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:92)
- [`Engine.ReadsFromMemoryAsFromAFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:112)
- [`Engine.AFileThatIsNotThereFailsWithAMessage`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:124)
- [`Engine.ContentThatNoImporterKnowsFails`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:133)
- [`Engine.ADamagedFileIsReadAndSaysSo`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:145)
- [`Engine.AJobReportsProgressAndCanBeCancelled`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:156)
- [`Engine.DestroyingAJobCancelsItAndWaits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:177)
- [`Engine.AnImporterThatThrowsFailsItsJobOnly`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:188)
- [`Engine.JobsRunSideBySide`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:201)
- [`Engine.LoadingGivesTheFieldOfTheFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:225)
- [`Engine.ALoadThatFailsOrIsCancelledPublishesNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:245)
- [`Engine.ADamagedFileLoadsAsASceneWithoutAField`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:267)
- [`Engine.TheOverlapCheckLooksAtEverySolidUnlessToldOtherwise`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:289): EngineConfig::overlap_check (plans/P6.md, item 4): box_overlapping.stp holds two boxes in one shell, with exact faces only. Every solid is searched by default; with the way before, only solids with freeform faces are, and this one is not.
- [`Engine.AShapeFileLoadsAsTheFieldOfItsGraph`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:307): A shape file is the engine's own format: it loads through the same call as a STEP file, with no importer, and its field is the field of the graph it holds.
- [`Engine.ADamagedShapeFileLoadsWithoutAFieldAndSaysWhy`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:363): A shape file that cannot be read is a scene without a field whose diagnostics say why, as for a damaged STEP file. No part of it is used.
- [`Engine.ABatchIsEvaluatedAsAJobAndThreadsChangeNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:379)
- [`Engine.AJobWithoutTheGraphicsCardSaysWhy`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:415): A job that the graphics card did not answer says why, so that the page can say it (plans/VIEWER_FIXES.md, item 3).
- [`Engine.ACardWithLittleMemoryAnswersInGroupsWithTheSameBits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:445): A card with too little memory for the bricks of a part takes them a part of the space at a time. The answers stay the same, bit for bit, and the card still gives most of them (plans/VIEWER_FIXES.md, item 4).
- [`Engine.OpenFilesShareTheMemoryForBricksAndGiveItBack`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:500): The open files share the memory the engine may give to bricks (plans/P6.md, item 1). A large file takes no more than leaves room for a small one, files keep their bricks while others are asked about, and forgetting a file gives its memory back.
- [`Engine.AFileThatDoesNotFitSaysWhatItWouldNeed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:566): A file whose bricks do not fit in what is left goes to the processor, and says how much it would need (plans/P6.md, item 1).
- [`Engine.LearnsHowMuchMemoryItMayGiveToBricks`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:588): Without a limit given, the engine learns one: from the job object it runs in, or else from the memory that is free (plans/P6.md, item 1).
- [`Engine.ThePointsLeftToTheProcessorAreCountedByReason`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:600): Every point the card leaves to the processor is counted under one reason (plans/VIEWER_FIXES.md, item 9). A bound tighter than float32 can give leaves the answers it had as "wider than allowed".
- [`Engine.TheGraphicsCardAnswersWithinTheBoundThatWasAllowed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:646): With a graphics card the answers are the reference's within the bound that was allowed, and name the same faces. Without `within_mm` they are the reference's, bit for bit.
- [`Engine.ABoundHoldsTheGapsOfThePlaceAndNoOthers`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:737): plans/VIEWER_FIXES.md, item 5 (E1, E2): one corner of the box is 0.01 mm off its edges. Near the opposite corner a bound holds no gap at all, on the processor and on the card; near the loose corner it holds twice the gap. The file is read as a client reads it.
- [`Engine.ADesignedPartRunsOnTheGraphicsCard`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:811): A part that was designed here runs on the GPU as a solid from a file does, and gives the distances of the STEP version of the same part. A pocket with a rounded floor has no such version: there the processor is asked.
- [`Engine.TwoDesignsAtOnceKeepTheirOwnFormulas`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:868): The card holds the formula of one design at a time. Jobs on two designs that run at once must not get each other's.
- [`Engine.AToolIsCoveredByItsBalls`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:905): The balls of a tool cover it as well as they say, and stick out of it no more than they say.
- [`Engine.SimulationsKeepTheFixtureAndTryManyVersions`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:952): A fixture beside a part with many versions, on the GPU and on the processor. The versions in one call score as each of them does alone, from a fresh start. The fixture is prepared once.
- [`Engine.AnEvaluationCanBeCancelledAndThenPublishesNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:1090)
- [`Query.TheClosestPointIsOnTheSurfaceAtTheDistanceTheProbeGives`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:1110): ----------------------------------------------------------------------------- queries
- [`Engine.StatesHaveNames`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:1141)
<!-- context:end -->

## Connections
- [[dot-import()_2]] - `calls` [EXTRACTED]
- [[dot-info()_2]] - `calls` [EXTRACTED]
- [[dot-share()]] - `calls` [INFERRED]
- [[ABatchIsEvaluatedAsAJobAndThreadsChangeNothing]] - `references` [EXTRACTED]
- [[ABoundHoldsTheGapsOfThePlaceAndNoOthers]] - `references` [EXTRACTED]
- [[ACardWithLittleMemoryAnswersInGroupsWithTheSameBits]] - `references` [EXTRACTED]
- [[ADamagedFileIsReadAndSaysSo]] - `references` [EXTRACTED]
- [[ADamagedFileLoadsAsASceneWithoutAField]] - `references` [EXTRACTED]
- [[ADamagedShapeFileLoadsWithoutAFieldAndSaysWhy]] - `references` [EXTRACTED]
- [[ADesignedPartRunsOnTheGraphicsCard]] - `references` [EXTRACTED]
- [[AFileThatDoesNotFitSaysWhatItWouldNeed]] - `references` [EXTRACTED]
- [[AFileThatIsNotThereFailsWithAMessage]] - `references` [EXTRACTED]
- [[AJobReportsProgressAndCanBeCancelled]] - `references` [EXTRACTED]
- [[AJobWithoutTheGraphicsCardSaysWhy]] - `references` [EXTRACTED]
- [[ALoadThatFailsOrIsCancelledPublishesNothing]] - `references` [EXTRACTED]
- [[AShapeFileLoadsAsTheFieldOfItsGraph]] - `references` [EXTRACTED]
- [[AToolIsCoveredByItsBalls]] - `references` [EXTRACTED]
- [[AnEvaluationCanBeCancelledAndThenPublishesNothing]] - `references` [EXTRACTED]
- [[AnImportGivesWhatTheReaderGives]] - `references` [EXTRACTED]
- [[AnImporterThatThrowsFailsItsJobOnly]] - `references` [EXTRACTED]
- [[ContentThatNoImporterKnowsFails]] - `references` [EXTRACTED]
- [[DestroyingAJobCancelsItAndWaits]] - `references` [EXTRACTED]
- [[Engine_13]] - `references` [EXTRACTED]
- [[HasAVersionAndReadsStep]] - `references` [EXTRACTED]
- [[JobsRunSideBySide]] - `references` [EXTRACTED]
- [[LearnsHowMuchMemoryItMayGiveToBricks]] - `references` [EXTRACTED]
- [[LoadingGivesTheFieldOfTheFile]] - `references` [EXTRACTED]
- [[OpenFilesShareTheMemoryForBricksAndGiveItBack]] - `references` [EXTRACTED]
- [[Query]] - `references` [EXTRACTED]
- [[ReadsFromMemoryAsFromAFile]] - `references` [EXTRACTED]
- [[SimulationsKeepTheFixtureAndTryManyVersions]] - `references` [EXTRACTED]
- [[StatesHaveNames]] - `references` [EXTRACTED]
- [[TheClosestPointIsOnTheSurfaceAtTheDistanceTheProbeGives]] - `references` [EXTRACTED]
- [[TheGraphicsCardAnswersWithinTheBoundThatWasAllowed]] - `references` [EXTRACTED]
- [[TheOverlapCheckLooksAtEverySolidUnlessToldOtherwise]] - `references` [EXTRACTED]
- [[ThePointsLeftToTheProcessorAreCountedByReason]] - `references` [EXTRACTED]
- [[TwoDesignsAtOnceKeepTheirOwnFormulas]] - `references` [EXTRACTED]
- [[api_test.cpp]] - `contains` [EXTRACTED]
- [[data()_2]] - `calls` [EXTRACTED]
- [[report_of()]] - `calls` [EXTRACTED]
- [[some_points()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity
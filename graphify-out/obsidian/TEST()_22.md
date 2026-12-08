---
source_file: "tests/api_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:80](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:80)

graphify keeps one node for all the test cases of a file. They are:

- [`Engine.HasAVersionAndReadsStep`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:80)
- [`Engine.AnImportGivesWhatTheReaderGives`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:89)
- [`Engine.ReadsFromMemoryAsFromAFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:109)
- [`Engine.AFileThatIsNotThereFailsWithAMessage`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:121)
- [`Engine.ContentThatNoImporterKnowsFails`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:130)
- [`Engine.ADamagedFileIsReadAndSaysSo`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:142)
- [`Engine.AJobReportsProgressAndCanBeCancelled`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:153)
- [`Engine.DestroyingAJobCancelsItAndWaits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:174)
- [`Engine.AnImporterThatThrowsFailsItsJobOnly`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:185)
- [`Engine.JobsRunSideBySide`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:198)
- [`Engine.LoadingGivesTheFieldOfTheFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:222)
- [`Engine.ALoadThatFailsOrIsCancelledPublishesNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:242)
- [`Engine.ADamagedFileLoadsAsASceneWithoutAField`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:264)
- [`Engine.AShapeFileLoadsAsTheFieldOfItsGraph`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:285): A shape file is the engine's own format: it loads through the same call as a STEP file, with no importer, and its field is the field of the graph it holds.
- [`Engine.ADamagedShapeFileLoadsWithoutAFieldAndSaysWhy`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:341): A shape file that cannot be read is a scene without a field whose diagnostics say why, as for a damaged STEP file. No part of it is used.
- [`Engine.ABatchIsEvaluatedAsAJobAndThreadsChangeNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:357)
- [`Engine.TheGraphicsCardAnswersWithinTheBoundThatWasAllowed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:393): With a graphics card the answers are the reference's within the bound that was allowed, and name the same faces. Without `within_mm` they are the reference's, bit for bit.
- [`Engine.ADesignedPartRunsOnTheGraphicsCard`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:484): A part that was designed here runs on the GPU as a solid from a file does, and gives the distances of the STEP version of the same part. A pocket with a rounded floor has no such version: there the processor is asked.
- [`Engine.TwoDesignsAtOnceKeepTheirOwnFormulas`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:541): The card holds the formula of one design at a time. Jobs on two designs that run at once must not get each other's.
- [`Engine.AnEvaluationCanBeCancelledAndThenPublishesNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:577)
- [`Query.TheClosestPointIsOnTheSurfaceAtTheDistanceTheProbeGives`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:597): ----------------------------------------------------------------------------- queries
- [`Engine.StatesHaveNames`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:628)
<!-- context:end -->

## Connections
- [[dot-import()_2]] - `calls` [EXTRACTED]
- [[dot-info()_2]] - `calls` [EXTRACTED]
- [[ABatchIsEvaluatedAsAJobAndThreadsChangeNothing]] - `references` [EXTRACTED]
- [[ADamagedFileIsReadAndSaysSo]] - `references` [EXTRACTED]
- [[ADamagedFileLoadsAsASceneWithoutAField]] - `references` [EXTRACTED]
- [[ADamagedShapeFileLoadsWithoutAFieldAndSaysWhy]] - `references` [EXTRACTED]
- [[ADesignedPartRunsOnTheGraphicsCard]] - `references` [EXTRACTED]
- [[AFileThatIsNotThereFailsWithAMessage]] - `references` [EXTRACTED]
- [[AJobReportsProgressAndCanBeCancelled]] - `references` [EXTRACTED]
- [[ALoadThatFailsOrIsCancelledPublishesNothing]] - `references` [EXTRACTED]
- [[AShapeFileLoadsAsTheFieldOfItsGraph]] - `references` [EXTRACTED]
- [[AnEvaluationCanBeCancelledAndThenPublishesNothing]] - `references` [EXTRACTED]
- [[AnImportGivesWhatTheReaderGives]] - `references` [EXTRACTED]
- [[AnImporterThatThrowsFailsItsJobOnly]] - `references` [EXTRACTED]
- [[ContentThatNoImporterKnowsFails]] - `references` [EXTRACTED]
- [[DestroyingAJobCancelsItAndWaits]] - `references` [EXTRACTED]
- [[Engine_7]] - `references` [EXTRACTED]
- [[HasAVersionAndReadsStep]] - `references` [EXTRACTED]
- [[JobsRunSideBySide]] - `references` [EXTRACTED]
- [[LoadingGivesTheFieldOfTheFile]] - `references` [EXTRACTED]
- [[Query]] - `references` [EXTRACTED]
- [[ReadsFromMemoryAsFromAFile]] - `references` [EXTRACTED]
- [[StatesHaveNames]] - `references` [EXTRACTED]
- [[TheClosestPointIsOnTheSurfaceAtTheDistanceTheProbeGives]] - `references` [EXTRACTED]
- [[TheGraphicsCardAnswersWithinTheBoundThatWasAllowed]] - `references` [EXTRACTED]
- [[TwoDesignsAtOnceKeepTheirOwnFormulas]] - `references` [EXTRACTED]
- [[api_test.cpp]] - `contains` [EXTRACTED]
- [[data()_2]] - `calls` [EXTRACTED]
- [[report_of()]] - `calls` [EXTRACTED]
- [[some_points()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity
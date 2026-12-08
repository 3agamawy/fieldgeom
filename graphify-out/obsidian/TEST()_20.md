---
source_file: "tests/api_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:79](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:79)

graphify keeps one node for all the test cases of a file. They are:

- [`Engine.HasAVersionAndReadsStep`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:79)
- [`Engine.AnImportGivesWhatTheReaderGives`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:88)
- [`Engine.ReadsFromMemoryAsFromAFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:108)
- [`Engine.AFileThatIsNotThereFailsWithAMessage`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:120)
- [`Engine.ContentThatNoImporterKnowsFails`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:129)
- [`Engine.ADamagedFileIsReadAndSaysSo`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:141)
- [`Engine.AJobReportsProgressAndCanBeCancelled`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:152)
- [`Engine.DestroyingAJobCancelsItAndWaits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:173)
- [`Engine.AnImporterThatThrowsFailsItsJobOnly`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:184)
- [`Engine.JobsRunSideBySide`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:197)
- [`Engine.LoadingGivesTheFieldOfTheFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:221)
- [`Engine.ALoadThatFailsOrIsCancelledPublishesNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:241)
- [`Engine.ADamagedFileLoadsAsASceneWithoutAField`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:263)
- [`Engine.AShapeFileLoadsAsTheFieldOfItsGraph`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:284): A shape file is the engine's own format: it loads through the same call as a STEP file, with no importer, and its field is the field of the graph it holds.
- [`Engine.ADamagedShapeFileLoadsWithoutAFieldAndSaysWhy`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:334): A shape file that cannot be read is a scene without a field whose diagnostics say why, as for a damaged STEP file. No part of it is used.
- [`Engine.ABatchIsEvaluatedAsAJobAndThreadsChangeNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:350)
- [`Engine.TheGraphicsCardAnswersWithinTheBoundThatWasAllowed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:386): With a graphics card the answers are the reference's within the bound that was allowed, and name the same faces. Without `within_mm` they are the reference's, bit for bit.
- [`Engine.AnEvaluationCanBeCancelledAndThenPublishesNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:456)
- [`Query.TheClosestPointIsOnTheSurfaceAtTheDistanceTheProbeGives`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:476): ----------------------------------------------------------------------------- queries
- [`Engine.StatesHaveNames`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:507)
<!-- context:end -->

## Connections
- [[dot-import()_2]] - `calls` [EXTRACTED]
- [[ABatchIsEvaluatedAsAJobAndThreadsChangeNothing]] - `references` [EXTRACTED]
- [[ADamagedFileIsReadAndSaysSo]] - `references` [EXTRACTED]
- [[ADamagedFileLoadsAsASceneWithoutAField]] - `references` [EXTRACTED]
- [[ADamagedShapeFileLoadsWithoutAFieldAndSaysWhy]] - `references` [EXTRACTED]
- [[AFileThatIsNotThereFailsWithAMessage]] - `references` [EXTRACTED]
- [[AJobReportsProgressAndCanBeCancelled]] - `references` [EXTRACTED]
- [[ALoadThatFailsOrIsCancelledPublishesNothing]] - `references` [EXTRACTED]
- [[AShapeFileLoadsAsTheFieldOfItsGraph]] - `references` [EXTRACTED]
- [[AnEvaluationCanBeCancelledAndThenPublishesNothing]] - `references` [EXTRACTED]
- [[AnImportGivesWhatTheReaderGives]] - `references` [EXTRACTED]
- [[AnImporterThatThrowsFailsItsJobOnly]] - `references` [EXTRACTED]
- [[ContentThatNoImporterKnowsFails]] - `references` [EXTRACTED]
- [[DestroyingAJobCancelsItAndWaits]] - `references` [EXTRACTED]
- [[Engine_6]] - `references` [EXTRACTED]
- [[HasAVersionAndReadsStep]] - `references` [EXTRACTED]
- [[JobsRunSideBySide]] - `references` [EXTRACTED]
- [[LoadingGivesTheFieldOfTheFile]] - `references` [EXTRACTED]
- [[Query]] - `references` [EXTRACTED]
- [[ReadsFromMemoryAsFromAFile]] - `references` [EXTRACTED]
- [[StatesHaveNames]] - `references` [EXTRACTED]
- [[TheClosestPointIsOnTheSurfaceAtTheDistanceTheProbeGives]] - `references` [EXTRACTED]
- [[TheGraphicsCardAnswersWithinTheBoundThatWasAllowed]] - `references` [EXTRACTED]
- [[api_test.cpp]] - `contains` [EXTRACTED]
- [[data()_2]] - `calls` [EXTRACTED]
- [[norm()_4]] - `calls` [INFERRED]
- [[report_of()]] - `calls` [EXTRACTED]
- [[some_points()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity
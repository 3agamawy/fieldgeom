---
source_file: "tests/api_test.cpp"
type: "code"
community: "API Tests"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/API_Tests
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:70](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:70)

graphify keeps one node for all the test cases of a file. They are:

- [`Engine.HasAVersionAndReadsStep`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:70)
- [`Engine.AnImportGivesWhatTheReaderGives`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:79)
- [`Engine.ReadsFromMemoryAsFromAFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:99)
- [`Engine.AFileThatIsNotThereFailsWithAMessage`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:111)
- [`Engine.ContentThatNoImporterKnowsFails`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:120)
- [`Engine.ADamagedFileIsReadAndSaysSo`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:132)
- [`Engine.AJobReportsProgressAndCanBeCancelled`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:143)
- [`Engine.DestroyingAJobCancelsItAndWaits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:164)
- [`Engine.AnImporterThatThrowsFailsItsJobOnly`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:175)
- [`Engine.JobsRunSideBySide`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:188)
- [`Engine.StatesHaveNames`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:201)
<!-- context:end -->

## Connections
- [[dot-import()_2]] - `calls` [EXTRACTED]
- [[ADamagedFileIsReadAndSaysSo]] - `references` [EXTRACTED]
- [[AFileThatIsNotThereFailsWithAMessage]] - `references` [EXTRACTED]
- [[AJobReportsProgressAndCanBeCancelled]] - `references` [EXTRACTED]
- [[AnImportGivesWhatTheReaderGives]] - `references` [EXTRACTED]
- [[AnImporterThatThrowsFailsItsJobOnly]] - `references` [EXTRACTED]
- [[ContentThatNoImporterKnowsFails]] - `references` [EXTRACTED]
- [[DestroyingAJobCancelsItAndWaits]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[HasAVersionAndReadsStep]] - `references` [EXTRACTED]
- [[JobsRunSideBySide]] - `references` [EXTRACTED]
- [[ReadsFromMemoryAsFromAFile]] - `references` [EXTRACTED]
- [[StatesHaveNames]] - `references` [EXTRACTED]
- [[api_test.cpp]] - `contains` [EXTRACTED]
- [[data()_1]] - `calls` [EXTRACTED]
- [[report_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/API_Tests
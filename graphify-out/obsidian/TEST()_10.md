---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Importer Tests"
location: "L454"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Importer_Tests
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:454](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:454)

graphify keeps one node for all the test cases of a file. They are:

- [`GeneratedFile.ReadsAsWritten`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:419)
- [`Reader.UnitVariantsAreTheSamePart`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:454): Criterion 4: the same part written in other units is the same part, within the rounding of the conversion.
- [`Reader.AFileThatRepeatsOneFaceHitsTheWorkLimit`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:505): A file may refer to the same face a hundred thousand times. The reader stops at a budget that an honest file of the same size cannot reach, and says so once.
- [`Reader.TheImporterRecognizesStepAndRefusesWhatIsTooLarge`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:528)
<!-- context:end -->

## Connections
- [[AFileThatRepeatsOneFaceHitsTheWorkLimit]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [INFERRED]
- [[Reader]] - `references` [EXTRACTED]
- [[TheImporterRecognizesStepAndRefusesWhatIsTooLarge]] - `references` [EXTRACTED]
- [[UnitVariantsAreTheSamePart]] - `references` [EXTRACTED]
- [[expect_accounting()]] - `calls` [EXTRACTED]
- [[import()]] - `calls` [EXTRACTED]
- [[read_file()_4]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Importer_Tests
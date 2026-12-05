---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Generated-File Test Cases"
location: "L419"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Generated-File_Test_Cases
---

# TEST_P()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:419](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:419)

graphify keeps one node for all the test cases of a file. They are:

- [`GeneratedFile.ReadsAsWritten`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:419)
- [`Reader.UnitVariantsAreTheSamePart`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:454): Criterion 4: the same part written in other units is the same part, within the rounding of the conversion.
- [`Reader.AFileThatRepeatsOneFaceHitsTheWorkLimit`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:505): A file may refer to the same face a hundred thousand times. The reader stops at a budget that an honest file of the same size cannot reach, and says so once.
- [`Reader.TheImporterRecognizesStepAndRefusesWhatIsTooLarge`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:528)
<!-- context:end -->

## Connections
- [[GeneratedFile]] - `references` [EXTRACTED]
- [[ReadsAsWritten]] - `references` [EXTRACTED]
- [[expect_accounting()]] - `calls` [EXTRACTED]
- [[expect_assembly()]] - `calls` [EXTRACTED]
- [[expect_diagnostics()]] - `calls` [EXTRACTED]
- [[expect_part()]] - `calls` [EXTRACTED]
- [[expected_files()]] - `calls` [EXTRACTED]
- [[import()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Generated-File_Test_Cases
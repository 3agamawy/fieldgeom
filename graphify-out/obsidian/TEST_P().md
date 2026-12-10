---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 102"
location: "L449"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_102
---

# TEST_P()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:449](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:449)

graphify keeps one node for all the test cases of a file. They are:

- [`GeneratedFile.ReadsAsWritten`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:449)
- [`Reader.UnitVariantsAreTheSamePart`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:484): Criterion 4: the same part written in other units is the same part, within the rounding of the conversion.
- [`Reader.ABSplineSurfaceIsReadWithTheBoxOfItsControlPoints`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:555)
- [`Reader.ARationalBSplineSurfaceIsReadWithItsWeights`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:622)
- [`Reader.ABSplineSurfaceOfTooHighADegreeKeepsOnlyItsBox`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:639)
- [`Reader.SweptSurfacesAreReadWithTheirCurveAndWay`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:661)
- [`Reader.ABSplineSurfaceWhoseDataCannotBeUsedHasNoBox`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:686): Whatever keeps the box from being known is said, and then there is no box: a face without one leaves nothing to say about its solid, which is better than a box that might not hold it.
- [`Reader.AFileThatRepeatsOneFaceHitsTheWorkLimit`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:722)
- [`Reader.TheImporterRecognizesStepAndRefusesWhatIsTooLarge`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:745)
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

#graphify/code #graphify/EXTRACTED #community/Community_102
---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 128"
location: "L484"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_128
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:484](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:484)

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
- [[ABSplineSurfaceIsReadWithTheBoxOfItsControlPoints]] - `references` [EXTRACTED]
- [[ABSplineSurfaceOfTooHighADegreeKeepsOnlyItsBox]] - `references` [EXTRACTED]
- [[ABSplineSurfaceWhoseDataCannotBeUsedHasNoBox]] - `references` [EXTRACTED]
- [[AFileThatRepeatsOneFaceHitsTheWorkLimit]] - `references` [EXTRACTED]
- [[ARationalBSplineSurfaceIsReadWithItsWeights]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [INFERRED]
- [[Reader_2]] - `references` [EXTRACTED]
- [[SweptSurfacesAreReadWithTheirCurveAndWay]] - `references` [EXTRACTED]
- [[TheImporterRecognizesStepAndRefusesWhatIsTooLarge]] - `references` [EXTRACTED]
- [[UnitVariantsAreTheSamePart]] - `references` [EXTRACTED]
- [[expect_accounting()]] - `calls` [EXTRACTED]
- [[import()]] - `calls` [EXTRACTED]
- [[read_file()_3]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[spline_surface()]] - `calls` [EXTRACTED]
- [[with_spline_surface()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_128
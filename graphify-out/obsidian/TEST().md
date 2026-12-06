---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Real Files Tests"
location: "L454"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:454](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:454)

graphify keeps one node for all the test cases of a file. They are:

- [`GeneratedFile.ReadsAsWritten`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:419)
- [`Reader.UnitVariantsAreTheSamePart`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:454): Criterion 4: the same part written in other units is the same part, within the rounding of the conversion.
- [`Reader.ABSplineSurfaceKeepsTheBoxOfItsControlPoints`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:525)
- [`Reader.ARationalBSplineSurfaceWithPositiveWeightsKeepsItsBox`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:580)
- [`Reader.ABSplineSurfaceWhoseDataCannotBeUsedHasNoBox`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:597): Whatever keeps the box from being known is said, and then there is no box: a face without one leaves nothing to say about its solid, which is better than a box that might not hold it.
- [`Reader.AFileThatRepeatsOneFaceHitsTheWorkLimit`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:632)
- [`Reader.TheImporterRecognizesStepAndRefusesWhatIsTooLarge`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:655)
<!-- context:end -->

## Connections
- [[ABSplineSurfaceKeepsTheBoxOfItsControlPoints]] - `references` [EXTRACTED]
- [[ABSplineSurfaceWhoseDataCannotBeUsedHasNoBox]] - `references` [EXTRACTED]
- [[AFileThatRepeatsOneFaceHitsTheWorkLimit]] - `references` [EXTRACTED]
- [[ARationalBSplineSurfaceWithPositiveWeightsKeepsItsBox]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [INFERRED]
- [[Reader]] - `references` [EXTRACTED]
- [[TheImporterRecognizesStepAndRefusesWhatIsTooLarge]] - `references` [EXTRACTED]
- [[UnitVariantsAreTheSamePart]] - `references` [EXTRACTED]
- [[expect_accounting()]] - `calls` [EXTRACTED]
- [[import()]] - `calls` [EXTRACTED]
- [[near]] - `calls` [INFERRED]
- [[read_file()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[spline_surface()]] - `calls` [EXTRACTED]
- [[with_spline_surface()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests
---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Community 128"
location: "L467"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_128
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:467](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:467)

graphify keeps one node for all the test cases of a file. They are:

- [`GeneratedFile.ReadsAsWritten`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:432)
- [`Reader.UnitVariantsAreTheSamePart`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:467): Criterion 4: the same part written in other units is the same part, within the rounding of the conversion.
- [`Reader.ABSplineSurfaceKeepsTheBoxOfItsControlPoints`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:538)
- [`Reader.ARationalBSplineSurfaceWithPositiveWeightsKeepsItsBox`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:593)
- [`Reader.ABSplineSurfaceWhoseDataCannotBeUsedHasNoBox`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:610): Whatever keeps the box from being known is said, and then there is no box: a face without one leaves nothing to say about its solid, which is better than a box that might not hold it.
- [`Reader.AFileThatRepeatsOneFaceHitsTheWorkLimit`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:645)
- [`Reader.TheImporterRecognizesStepAndRefusesWhatIsTooLarge`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:668)
<!-- context:end -->

## Connections
- [[ABSplineSurfaceKeepsTheBoxOfItsControlPoints]] - `references` [EXTRACTED]
- [[ABSplineSurfaceWhoseDataCannotBeUsedHasNoBox]] - `references` [EXTRACTED]
- [[AFileThatRepeatsOneFaceHitsTheWorkLimit]] - `references` [EXTRACTED]
- [[ARationalBSplineSurfaceWithPositiveWeightsKeepsItsBox]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [INFERRED]
- [[Reader_2]] - `references` [EXTRACTED]
- [[TheImporterRecognizesStepAndRefusesWhatIsTooLarge]] - `references` [EXTRACTED]
- [[UnitVariantsAreTheSamePart]] - `references` [EXTRACTED]
- [[expect_accounting()]] - `calls` [EXTRACTED]
- [[import()]] - `calls` [EXTRACTED]
- [[near_2]] - `calls` [INFERRED]
- [[read_file()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]
- [[spline_surface()]] - `calls` [EXTRACTED]
- [[with_spline_surface()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_128
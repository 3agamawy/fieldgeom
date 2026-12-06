---
source_file: "tests/feature_test.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L130"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature_test.cpp]] · [tests/feature_test.cpp:130](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:130)

graphify keeps one node for all the test cases of a file. They are:

- [`Features.TheCatalogueHasEveryStandardKindOnce`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:130): ------------------------------------------------------------------------------ the catalogue
- [`Features.SavedLoadedAndSavedAgainIsTheSameBytesAndTheStoredFileIsTheOneBuiltInCode`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:180): ---------------------------------------------------------------------------- the shape file
- [`Features.RecordsThatAreNotInOrderAreRefusedWithTheirReason`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:222)
- [`History.ARefusedCommandChangesNothingAndSaysWhy`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:260): ----------------------------------------------------------------------- commands and history
- [`History.UndoAndRedoGiveEveryRevisionBackByteForByte`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:303)
- [`FeatureLayer.TheHoleSurvivesAnEditAndUndoGivesTheFirstVersionBack`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:343): ------------------------------------------------------------------- criterion 25: the hole test
- [`FeatureLayer.AHoleThatBreaksOutOfTheBlockIsNeverCalledOk`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:468): --------------------------------------------------- criterion 26: the hole that is too wide
- [`FeatureLayer.AReferenceIsFoundByItsNameOrReportedNeverGuessed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:552)
- [`FeatureLayer.EverySurfaceIsInAFeatureOrListedAsUnrecognised`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:679)
- [`FeatureLayer.AFeatureOnAnImportedSolidIsCheckedAsFarAsTheFieldAllows`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/feature_test.cpp:762): A feature declared by hand on faces of an imported solid: the names resolve, a flat face is looked at with the field, and what cannot be looked at is said, not passed.
<!-- context:end -->

## Connections
- [[AFeatureOnAnImportedSolidIsCheckedAsFarAsTheFieldAllows]] - `references` [EXTRACTED]
- [[AHoleThatBreaksOutOfTheBlockIsNeverCalledOk]] - `references` [EXTRACTED]
- [[AReferenceIsFoundByItsNameOrReportedNeverGuessed]] - `references` [EXTRACTED]
- [[ARefusedCommandChangesNothingAndSaysWhy]] - `references` [EXTRACTED]
- [[EverySurfaceIsInAFeatureOrListedAsUnrecognised]] - `references` [EXTRACTED]
- [[FeatureLayer]] - `references` [EXTRACTED]
- [[Features_6]] - `references` [EXTRACTED]
- [[History]] - `references` [EXTRACTED]
- [[RecordsThatAreNotInOrderAreRefusedWithTheirReason]] - `references` [EXTRACTED]
- [[SavedLoadedAndSavedAgainIsTheSameBytesAndTheStoredFileIsTheOneBuiltInCode]] - `references` [EXTRACTED]
- [[Scalar]] - `calls` [INFERRED]
- [[TheCatalogueHasEveryStandardKindOnce]] - `references` [EXTRACTED]
- [[TheHoleSurvivesAnEditAndUndoGivesTheFirstVersionBack]] - `references` [EXTRACTED]
- [[UndoAndRedoGiveEveryRevisionBackByteForByte]] - `references` [EXTRACTED]
- [[block_with_hole()_1]] - `calls` [EXTRACTED]
- [[compiled()]] - `calls` [EXTRACTED]
- [[count()]] - `calls` [INFERRED]
- [[data()_1]] - `calls` [EXTRACTED]
- [[feature_test.cpp]] - `contains` [EXTRACTED]
- [[how]] - `calls` [INFERRED]
- [[must()]] - `calls` [EXTRACTED]
- [[plate_with_two_holes()]] - `calls` [EXTRACTED]
- [[same_bits()_1]] - `calls` [EXTRACTED]
- [[state_4]] - `calls` [INFERRED]
- [[status_of()]] - `calls` [EXTRACTED]
- [[stored()_1]] - `calls` [EXTRACTED]
- [[text_of()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds
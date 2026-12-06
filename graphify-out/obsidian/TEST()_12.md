---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:77](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:77)

graphify keeps one node for all the test cases of a file. They are:

- [`Part21.MinimalFileAndHeader`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:77)
- [`Part21.EveryParameterKind`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:117)
- [`Part21.Strings`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:162)
- [`Part21.ComplexInstances`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:210)
- [`Part21.ReferencesForwardBackwardAndUndefined`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:234)
- [`Part21.CommentsAnywhereBetweenTokens`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:252)
- [`Part21.LineBreaksAreNotSignificantEvenInsideTokens`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:265)
- [`Part21.LineNumbersWithEveryLineEnding`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:278)
- [`Part21.SeveralDataSectionsAndTheParameterForm`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:298)
- [`Part21.SectionsOfTheThirdEditionAreSkippedAndReported`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:307)
- [`Part21.SignatureSections`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:327)
- [`Part21.UserDefinedKeyword`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:358)
- [`Part21.NonStandardFormsAreAcceptedAndCounted`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:364)
- [`Part21.ByteOrderMark`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:378)
- [`Part21.Numbers`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:385)
- [`Part21.TextFormIsAFixedPoint`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:430)
- [`Part21.DamagedInstancesAreReportedAndTheRestIsRead`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:456)
- [`Part21.TheEffectNamesTheLinesThatWereSkipped`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:515)
- [`Part21.TruncatedFiles`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:522)
- [`Part21.NotAStepFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:554)
- [`Part21.DuplicateInstanceNames`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:566)
- [`Part21.NestingIsLimited`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:582)
- [`Part21.DamagedStructure`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:615)
- [`Part21.ManyErrorsAreCountedAndCapped`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:681)
- [`Part21.ProgressIsReportedAndCancellationStopsTheWork`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:720)
- [`Part21.LargeFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:747)
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[ByteOrderMark]] - `references` [EXTRACTED]
- [[CommentsAnywhereBetweenTokens]] - `references` [EXTRACTED]
- [[ComplexInstances]] - `references` [EXTRACTED]
- [[DamagedInstancesAreReportedAndTheRestIsRead]] - `references` [EXTRACTED]
- [[DamagedStructure]] - `references` [EXTRACTED]
- [[DuplicateInstanceNames]] - `references` [EXTRACTED]
- [[EveryParameterKind]] - `references` [EXTRACTED]
- [[LargeFile]] - `references` [EXTRACTED]
- [[LineBreaksAreNotSignificantEvenInsideTokens]] - `references` [EXTRACTED]
- [[LineNumbersWithEveryLineEnding]] - `references` [EXTRACTED]
- [[ManyErrorsAreCountedAndCapped]] - `references` [EXTRACTED]
- [[MinimalFileAndHeader]] - `references` [EXTRACTED]
- [[NestingIsLimited]] - `references` [EXTRACTED]
- [[NonStandardFormsAreAcceptedAndCounted]] - `references` [EXTRACTED]
- [[NotAStepFile]] - `references` [EXTRACTED]
- [[Numbers]] - `references` [EXTRACTED]
- [[Part21]] - `references` [EXTRACTED]
- [[ProgressIsReportedAndCancellationStopsTheWork]] - `references` [EXTRACTED]
- [[ReferencesForwardBackwardAndUndefined]] - `references` [EXTRACTED]
- [[SectionsOfTheThirdEditionAreSkippedAndReported]] - `references` [EXTRACTED]
- [[SeveralDataSectionsAndTheParameterForm]] - `references` [EXTRACTED]
- [[SignatureSections]] - `references` [EXTRACTED]
- [[Strings]] - `references` [EXTRACTED]
- [[TextFormIsAFixedPoint]] - `references` [EXTRACTED]
- [[TheEffectNamesTheLinesThatWereSkipped]] - `references` [EXTRACTED]
- [[TruncatedFiles]] - `references` [EXTRACTED]
- [[UserDefinedKeyword]] - `references` [EXTRACTED]
- [[all_messages()]] - `calls` [EXTRACTED]
- [[codes()]] - `calls` [EXTRACTED]
- [[dump()]] - `calls` [EXTRACTED]
- [[first()]] - `calls` [EXTRACTED]
- [[many_instances()]] - `calls` [EXTRACTED]
- [[parse()]] - `calls` [EXTRACTED]
- [[part21_test.cpp]] - `contains` [EXTRACTED]
- [[wrap()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts
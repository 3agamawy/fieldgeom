---
type: community
members: 28
---

# Diagnostics Counts

**Members:** 28 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[diagnostic.h|include/fieldgeom/core/diagnostic.h]]: 15
- names from outside the repository: 7
- [[diagnostic.cpp|src/core/diagnostic.cpp]]: 1
- [[reader_test.cpp|tests/reader_test.cpp]]: 1
<!-- context:end -->

## Members
- [[ByteOrderMark]] - code
- [[CommentsAnywhereBetweenTokens]] - code
- [[ComplexInstances]] - code
- [[DamagedInstancesAreReportedAndTheRestIsRead]] - code
- [[DamagedStructure]] - code
- [[DuplicateInstanceNames]] - code
- [[EveryParameterKind]] - code
- [[LargeFile]] - code
- [[LineBreaksAreNotSignificantEvenInsideTokens]] - code
- [[LineNumbersWithEveryLineEnding]] - code
- [[ManyErrorsAreCountedAndCapped]] - code
- [[MinimalFileAndHeader]] - code
- [[NestingIsLimited]] - code
- [[NonStandardFormsAreAcceptedAndCounted]] - code
- [[NotAStepFile]] - code
- [[Numbers]] - code
- [[Part21]] - code
- [[ProgressIsReportedAndCancellationStopsTheWork]] - code
- [[ReferencesForwardBackwardAndUndefined]] - code
- [[SectionsOfTheThirdEditionAreSkippedAndReported]] - code
- [[SeveralDataSectionsAndTheParameterForm]] - code
- [[SignatureSections]] - code
- [[Strings]] - code
- [[TEST()_12]] - code - tests/part21_test.cpp
- [[TextFormIsAFixedPoint]] - code
- [[TheEffectNamesTheLinesThatWereSkipped]] - code
- [[TruncatedFiles]] - code
- [[UserDefinedKeyword]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Diagnostics_Counts
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 118]]
- 3 edges to [[_COMMUNITY_Community 158]]
- 1 edge to [[_COMMUNITY_Community 58]]
- 1 edge to [[_COMMUNITY_Community 30]]

## Top bridge nodes
- [[TEST()_12]] - degree 36, connects to 4 communities
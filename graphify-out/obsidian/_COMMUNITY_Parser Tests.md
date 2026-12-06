---
type: community
members: 28
---

# Parser Tests

**Members:** 28 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 27
- [[part21_test.cpp|tests/part21_test.cpp]]: 1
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
- [[TEST()_7]] - code - tests/part21_test.cpp
- [[TextFormIsAFixedPoint]] - code
- [[TheEffectNamesTheLinesThatWereSkipped]] - code
- [[TruncatedFiles]] - code
- [[UserDefinedKeyword]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Parser_Tests
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Diagnostics Test Helpers]]
- 2 edges to [[_COMMUNITY_Diagnostics Counts]]
- 2 edges to [[_COMMUNITY_Community 165]]
- 1 edge to [[_COMMUNITY_Community 94]]

## Top bridge nodes
- [[TEST()_7]] - degree 36, connects to 4 communities
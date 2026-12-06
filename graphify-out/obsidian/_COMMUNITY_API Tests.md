---
type: community
members: 15
---

# API Tests

**Members:** 15 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 12
- [[api_test.cpp|tests/api_test.cpp]]: 3
<!-- context:end -->

## Members
- [[ADamagedFileIsReadAndSaysSo]] - code
- [[AFileThatIsNotThereFailsWithAMessage]] - code
- [[AJobReportsProgressAndCanBeCancelled]] - code
- [[AnImportGivesWhatTheReaderGives]] - code
- [[AnImporterThatThrowsFailsItsJobOnly]] - code
- [[ContentThatNoImporterKnowsFails]] - code
- [[DestroyingAJobCancelsItAndWaits]] - code
- [[HasAVersionAndReadsStep]] - code
- [[JobsRunSideBySide]] - code
- [[ReadsFromMemoryAsFromAFile]] - code
- [[StatesHaveNames]] - code
- [[TEST()_14]] - code - tests/api_test.cpp
- [[data()_1]] - code - tests/api_test.cpp
- [[report_of()]] - code - tests/api_test.cpp
- [[string_29]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/API_Tests
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_Engine Facade]]
- 1 edge to [[_COMMUNITY_Job Context]]

## Top bridge nodes
- [[TEST()_14]] - degree 16, connects to 3 communities
- [[report_of()]] - degree 4, connects to 2 communities
- [[data()_1]] - degree 3, connects to 1 community
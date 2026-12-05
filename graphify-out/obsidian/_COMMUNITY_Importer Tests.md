---
type: community
members: 8
---

# Importer Tests

**Members:** 8 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 4
- [[reader_test.cpp|tests/reader_test.cpp]]: 4
<!-- context:end -->

## Members
- [[AFileThatRepeatsOneFaceHitsTheWorkLimit]] - code
- [[TEST()_10]] - code - tests/reader_test.cpp
- [[TheImporterRecognizesStepAndRefusesWhatIsTooLarge]] - code
- [[UnitVariantsAreTheSamePart]] - code
- [[expect_accounting()]] - code - tests/reader_test.cpp
- [[import()]] - code - tests/reader_test.cpp
- [[read_file()_4]] - code - tests/reader_test.cpp
- [[string_27]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Importer_Tests
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 3 edges to [[_COMMUNITY_Generated-File Test Cases]]
- 2 edges to [[_COMMUNITY_View Page Builder]]
- 2 edges to [[_COMMUNITY_Expected Geometry Checks]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]

## Top bridge nodes
- [[TEST()_10]] - degree 9, connects to 3 communities
- [[import()]] - degree 6, connects to 3 communities
- [[expect_accounting()]] - degree 4, connects to 3 communities
- [[string_27]] - degree 5, connects to 2 communities
- [[read_file()_4]] - degree 4, connects to 1 community
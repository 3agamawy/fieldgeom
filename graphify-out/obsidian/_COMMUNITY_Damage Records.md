---
type: community
members: 9
---

# Damage Records

**Members:** 9 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[part21_test.cpp|tests/part21_test.cpp]]: 7
- names from outside the repository: 2
<!-- context:end -->

## Members
- [[Damage]] - code - tests/part21_test.cpp
- [[code_5]] - code - tests/part21_test.cpp
- [[data_1]] - code - tests/part21_test.cpp
- [[id_10]] - code - tests/part21_test.cpp
- [[line_4]] - code - tests/part21_test.cpp
- [[name_22]] - code - tests/part21_test.cpp
- [[remain]] - code - tests/part21_test.cpp
- [[uint32_t_27]] - code
- [[uint64_t_22]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Damage_Records
SORT file.name ASC
```

## Connections to other communities
- 1 edge to [[_COMMUNITY_Diagnostics Test Helpers]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]

## Top bridge nodes
- [[Damage]] - degree 10, connects to 2 communities
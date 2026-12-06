---
type: community
members: 21
---

# Expected Geometry Data

**Members:** 21 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[gen_step_fixtures.py|tools/gen_step_fixtures.py]]: 23
<!-- context:end -->

## Members
- [[ACancelledJobBuildsNothing]] - code
- [[APartAloneIsItsSolid]] - code
- [[AnAssemblyThatBreaksItsPromisesIsReported]] - code
- [[AnAssemblyThatExpandsBeyondTheLimitIsRefused]] - code
- [[AnImportWithoutASolidHasNoProgram]] - code
- [[BuildingTwiceGivesTheSameField]] - code
- [[ClearPointsAreCertifiedAndContactsAreBoundOnly]] - code
- [[EachSolidIsStoredOnceAndPlacedByItsOccurrences]] - code
- [[Scene_13]] - code
- [[ScenePtr]] - code - tests/assembly_test.cpp
- [[TEST()_20]] - code - tests/assembly_test.cpp
- [[TheCycleFileGivesTheAssemblyWithoutTheCycle]] - code
- [[WhatASolidCannotAnswerIsInTheDiagnostics]] - code
- [[import_step()]] - code - tests/brep_support.h
- [[loaded()]] - code - tests/face_set_test.cpp
- [[names()]] - code - tests/assembly_test.cpp
- [[scene_of()]] - code - tests/assembly_test.cpp
- [[string_53]] - code
- [[string_54]] - code
- [[tower()]] - code - tests/assembly_test.cpp
- [[uint32_t_36]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Geometry_Data
SORT file.name ASC
```

## Connections to other communities
- 7 edges to [[_COMMUNITY_Community 55]]
- 5 edges to [[_COMMUNITY_Community 102]]
- 4 edges to [[_COMMUNITY_Community 31]]
- 3 edges to [[_COMMUNITY_Community 36]]
- 3 edges to [[_COMMUNITY_Community 75]]
- 3 edges to [[_COMMUNITY_Community 79]]
- 2 edges to [[_COMMUNITY_Community 23]]
- 2 edges to [[_COMMUNITY_Community 25]]
- 1 edge to [[_COMMUNITY_Community 119]]
- 1 edge to [[_COMMUNITY_Community 44]]
- 1 edge to [[_COMMUNITY_Community 93]]

## Top bridge nodes
- [[TEST()_20]] - degree 27, connects to 9 communities
- [[loaded()]] - degree 6, connects to 5 communities
- [[import_step()]] - degree 10, connects to 4 communities
- [[names()]] - degree 5, connects to 3 communities
- [[tower()]] - degree 5, connects to 2 communities
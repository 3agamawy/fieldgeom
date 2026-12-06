---
type: community
members: 14
---

# Real Files Tests

**Members:** 14 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 6
- [[real_files_test.cpp|tests/real_files_test.cpp]]: 2
- [[interval.h|include/fieldgeom/core/interval.h]]: 1
- [[ivec.h|include/fieldgeom/core/ivec.h]]: 1
<!-- context:end -->

## Members
- [[ABSplineSurfaceKeepsTheBoxOfItsControlPoints]] - code
- [[ABSplineSurfaceWhoseDataCannotBeUsedHasNoBox]] - code
- [[AFileThatRepeatsOneFaceHitsTheWorkLimit]] - code
- [[ARationalBSplineSurfaceWithPositiveWeightsKeepsItsBox]] - code
- [[Surface_2]] - code
- [[TEST()]] - code - tests/reader_test.cpp
- [[TheImporterRecognizesStepAndRefusesWhatIsTooLarge]] - code
- [[UnitVariantsAreTheSamePart]] - code
- [[import()]] - code - tests/reader_test.cpp
- [[near]] - code - src/brep/face_set.cpp
- [[read_file()]] - code - tests/reader_test.cpp
- [[spline_surface()]] - code - tests/reader_test.cpp
- [[string_2]] - code
- [[with_spline_surface()]] - code - tests/reader_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Real_Files_Tests
SORT file.name ASC
```

## Connections to other communities
- 5 edges to [[_COMMUNITY_Community 30]]
- 3 edges to [[_COMMUNITY_Community 88]]
- 2 edges to [[_COMMUNITY_Community 75]]
- 2 edges to [[_COMMUNITY_Community 148]]
- 1 edge to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Community 58]]
- 1 edge to [[_COMMUNITY_Brief, Phases and Plan]]

## Top bridge nodes
- [[TEST()]] - degree 15, connects to 4 communities
- [[import()]] - degree 6, connects to 3 communities
- [[string_2]] - degree 6, connects to 2 communities
- [[spline_surface()]] - degree 4, connects to 2 communities
- [[read_file()]] - degree 5, connects to 1 community
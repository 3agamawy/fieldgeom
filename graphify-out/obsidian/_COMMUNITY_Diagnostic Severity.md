---
type: community
members: 27
---

# Diagnostic Severity

**Members:** 27 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[source.h|include/fieldgeom/io/source.h]]: 5
- [[job.h|include/fieldgeom/core/job.h]]: 4
- [[engine.cpp|src/api/engine.cpp]]: 4
- [[reader.cpp|src/step/reader.cpp]]: 3
- names from outside the repository: 2
- [[importer.h|include/fieldgeom/io/importer.h]]: 2
- [[scene.cpp|src/api/scene.cpp]]: 2
- [[api_test.cpp|tests/api_test.cpp]]: 2
- [[source.cpp|src/io/source.cpp]]: 1
<!-- context:end -->

## Members
- [[AWiderInputNeverGivesANarrowerResult]] - code
- [[ComparisonsAreThreeValued]] - code
- [[Exact]] - code - tests/interval_test.cpp
- [[FloatingPoint]] - code
- [[MinMaxAbsNegationAndHullAreExact]] - code
- [[OperationsOnIntervalsEncloseEveryPointResult]] - code
- [[OperationsThatAreExactByNatureAddNoWidth]] - code
- [[PointOperationsEncloseTheExactResultWithinOneStep]] - code
- [[RoundsToNearestWithoutContractionOrReassociation]] - code
- [[TEST()_18]] - code - tests/interval_test.cpp
- [[ZeroAndInfinity]] - code
- [[cfenv]] - concept
- [[encloses()]] - code - tests/interval_test.cpp
- [[err_sign]] - code - tests/interval_test.cpp
- [[exact_product()]] - code - tests/interval_test.cpp
- [[exact_quotient()]] - code - tests/interval_test.cpp
- [[exact_sqrt()]] - code - tests/interval_test.cpp
- [[exact_sum()]] - code - tests/interval_test.cpp
- [[interval_test.cpp]] - code - tests/interval_test.cpp
- [[mt19937_64_6]] - code
- [[one_step_wide()]] - code - tests/interval_test.cpp
- [[pick()]] - code - tests/interval_test.cpp
- [[random_interval()]] - code - tests/interval_test.cpp
- [[random_value()]] - code - tests/interval_test.cpp
- [[rounded]] - code - tests/interval_test.cpp
- [[sign()]] - code - tests/interval_test.cpp
- [[unit()_1]] - code - tests/interval_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Diagnostic_Severity
SORT file.name ASC
```

## Connections to other communities
- 8 edges to [[_COMMUNITY_Community 13]]
- 3 edges to [[_COMMUNITY_Expected Face Loops]]
- 2 edges to [[_COMMUNITY_Community 31]]
- 1 edge to [[_COMMUNITY_Community 41]]
- 1 edge to [[_COMMUNITY_Community 133]]

## Top bridge nodes
- [[interval_test.cpp]] - degree 20, connects to 4 communities
- [[TEST()_18]] - degree 24, connects to 2 communities
- [[pick()]] - degree 5, connects to 1 community
- [[random_interval()]] - degree 5, connects to 1 community
- [[encloses()]] - degree 4, connects to 1 community
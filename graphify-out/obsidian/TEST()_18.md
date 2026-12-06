---
source_file: "tests/interval_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_test.cpp]] · [tests/interval_test.cpp:99](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:99)

graphify keeps one node for all the test cases of a file. They are:

- [`FloatingPoint.RoundsToNearestWithoutContractionOrReassociation`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:99)
- [`Interval.PointOperationsEncloseTheExactResultWithinOneStep`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:116)
- [`Interval.OperationsOnIntervalsEncloseEveryPointResult`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:137)
- [`Interval.AWiderInputNeverGivesANarrowerResult`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:172)
- [`Interval.MinMaxAbsNegationAndHullAreExact`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:190)
- [`Interval.OperationsThatAreExactByNatureAddNoWidth`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:203)
- [`Interval.ZeroAndInfinity`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:222)
- [`Interval.ComparisonsAreThreeValued`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_test.cpp:246)
<!-- context:end -->

## Connections
- [[AWiderInputNeverGivesANarrowerResult]] - `references` [EXTRACTED]
- [[ComparisonsAreThreeValued]] - `references` [EXTRACTED]
- [[FloatingPoint]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[MinMaxAbsNegationAndHullAreExact]] - `references` [EXTRACTED]
- [[OperationsOnIntervalsEncloseEveryPointResult]] - `references` [EXTRACTED]
- [[OperationsThatAreExactByNatureAddNoWidth]] - `references` [EXTRACTED]
- [[PointOperationsEncloseTheExactResultWithinOneStep]] - `references` [EXTRACTED]
- [[RoundsToNearestWithoutContractionOrReassociation]] - `references` [EXTRACTED]
- [[ZeroAndInfinity]] - `references` [EXTRACTED]
- [[certainly_less()]] - `calls` [INFERRED]
- [[encloses()]] - `calls` [EXTRACTED]
- [[exact_product()]] - `calls` [EXTRACTED]
- [[exact_quotient()]] - `calls` [EXTRACTED]
- [[exact_sqrt()]] - `calls` [EXTRACTED]
- [[exact_sum()]] - `calls` [EXTRACTED]
- [[interval_test.cpp]] - `contains` [EXTRACTED]
- [[one_step_wide()]] - `calls` [EXTRACTED]
- [[pick()]] - `calls` [EXTRACTED]
- [[possibly_less()]] - `calls` [INFERRED]
- [[random_interval()]] - `calls` [EXTRACTED]
- [[random_value()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity
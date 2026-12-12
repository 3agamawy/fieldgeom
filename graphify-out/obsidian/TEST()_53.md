---
source_file: "tests/interval_math_test.cpp"
type: "code"
community: "Community 95"
location: "L316"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math_test.cpp]] · [tests/interval_math_test.cpp:316](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:316)

graphify keeps one node for all the test cases of a file. They are:

- [`IntervalMath.TheFallbackHoldsTheExactResultWithinOneFloatInFloat64`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:316)
- [`IntervalMath.TheFallbackHoldsTheExactResultWithinOneFloatInFloat32`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:319)
- [`IntervalMath.TheGpuRoundsEachEndCorrectlyInFloat64`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:322)
- [`IntervalMath.TheGpuRoundsEachEndCorrectlyInFloat32`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:323)
- [`IntervalMath.SpecialValues`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:374)
- [`IntervalMath.TheEnginesIntervalIsTheFallbackInFloat64`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/interval_math_test.cpp:380): The interval type of the engine goes through the same place and gives what it gave before.
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[IntervalMath]] - `references` [EXTRACTED]
- [[SpecialValues]] - `references` [EXTRACTED]
- [[TheEnginesIntervalIsTheFallbackInFloat64]] - `references` [EXTRACTED]
- [[TheFallbackHoldsTheExactResultWithinOneFloatInFloat32]] - `references` [EXTRACTED]
- [[TheFallbackHoldsTheExactResultWithinOneFloatInFloat64]] - `references` [EXTRACTED]
- [[TheGpuRoundsEachEndCorrectlyInFloat32]] - `references` [EXTRACTED]
- [[TheGpuRoundsEachEndCorrectlyInFloat64]] - `references` [EXTRACTED]
- [[fallback_is_right()]] - `calls` [EXTRACTED]
- [[gpu_is_right()]] - `calls` [EXTRACTED]
- [[interval_math_test.cpp]] - `contains` [EXTRACTED]
- [[operands()]] - `calls` [EXTRACTED]
- [[special_values()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95
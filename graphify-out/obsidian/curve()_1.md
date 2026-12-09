---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 207"
location: "L252"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_207
---

# curve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:252](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:252)

```cpp
// Curve number i of the test set: B-splines of every degree from 1 to 11, with weights and
// without, and one hyperbola and one parabola in every twelve.
Ref curve(std::mt19937_64& rng, int i) {
  switch (i % 12) {
    case 10:
      return hyperbola_ref(rng);
    case 11:
      return parabola_ref(rng);
    default:
      return spline_ref(rng, 1 + (i / 12 * 10 + i % 12) % kTopDegree, (i / 12 + i % 12) % 2 == 1);
  }
}
```
<!-- context:end -->

## Connections
- [[Ref]] - `references` [EXTRACTED]
- [[TEST()_11]] - `calls` [EXTRACTED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[hyperbola_ref()]] - `calls` [EXTRACTED]
- [[mt19937_64_4]] - `references` [EXTRACTED]
- [[parabola_ref()]] - `calls` [EXTRACTED]
- [[spline_ref()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_207
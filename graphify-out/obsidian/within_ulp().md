---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Expected Geometry Checks"
location: "L133"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Checks
---

# within_ulp()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:133](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:133)

```cpp
// Criterion 3: within one unit in the last place. `scale` is the size of the quantity the
// number belongs to (the largest component of its vector), so that a component that is zero in
// exact arithmetic may carry the rounding of the others.
bool within_ulp(double got, double want, double scale) {
  const double m = std::max({std::fabs(want), std::fabs(scale), 1e-300});
  return std::fabs(got - want) <= std::nextafter(m, INFINITY) - m;
}
```
<!-- context:end -->

## Connections
- [[expect_geometry()]] - `calls` [EXTRACTED]
- [[expect_part()]] - `calls` [EXTRACTED]
- [[expect_vec()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Checks
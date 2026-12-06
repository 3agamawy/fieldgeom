---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Importer Registry Tests"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Importer_Registry_Tests
---

# basis()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:83](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:83)

```cpp
// The basis function of control point i and degree p, by its recursive definition.
double basis(const std::vector<double>& u, std::size_t i, std::uint32_t p, double t) {
  if (p == 0) return u[i] <= t && t < u[i + 1] ? 1.0 : 0.0;
  double v = 0.0;
  if (u[i + p] > u[i]) v += (t - u[i]) / (u[i + p] - u[i]) * basis(u, i, p - 1, t);
  if (u[i + p + 1] > u[i + 1]) {
    v += (u[i + p + 1] - t) / (u[i + p + 1] - u[i + 1]) * basis(u, i + 1, p - 1, t);
  }
  return v;
}
```
<!-- context:end -->

## Connections
- [[basis()]] - `calls` [EXTRACTED]
- [[by_definition()]] - `calls` [EXTRACTED]
- [[size_t_7]] - `references` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_22]] - `references` [EXTRACTED]
- [[vector_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Importer_Registry_Tests
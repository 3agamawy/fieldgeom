---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 354"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# by_definition()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:67](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:67)

```cpp
Vec3 by_definition(const BSplineSurface& s, double u, double v) {
  const std::size_t columns = s.points.size() / s.rows;
  Vec3 sum;
  double weight = 0.0;
  for (std::size_t i = 0; i < s.rows; ++i) {
    const double bu = basis(s.knots_u, i, s.degree_u, u, s.knots_u[s.rows]);
    for (std::size_t j = 0; j < columns && bu != 0.0; ++j) {
      const double w = (s.weights.empty() ? 1.0 : s.weights[i * columns + j]) * bu *
                       basis(s.knots_v, j, s.degree_v, v, s.knots_v[columns]);
      sum = sum + w * s.points[i * columns + j];
      weight += w;
    }
  }
  return sum / weight;
}
```
<!-- context:end -->

## Connections
- [[BSplineSurface]] - `references` [EXTRACTED]
- [[TEST()_22]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[basis()_1]] - `calls` [EXTRACTED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_354
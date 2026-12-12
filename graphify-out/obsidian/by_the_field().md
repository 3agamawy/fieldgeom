---
source_file: "tests/curvature_test.cpp"
type: "code"
community: "Community 211"
location: "L258"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# by_the_field()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curvature_test.cpp]] · [tests/curvature_test.cpp:258](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curvature_test.cpp:258)

```cpp
// -------------------------------------------------------------------------------- imported files
// The reference: differences of the whole field's gradient across the point, which uses neither
// the face's formula nor the record.
bool by_the_field(const fg::compile::Program& program, const Vec3& on, const Vec3& n, double& k1,
                  double& k2) {
  const Vec3 other = std::abs(n.x) < 0.6 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0};
  Vec3 t[2];
  t[0] = cross(n, other);
  t[0] = t[0] / norm(t[0]);
  t[1] = cross(n, t[0]);
  const double h = 1e-4;
  double a[2][2];
  for (int j = 0; j < 2; ++j) {
    const fg::eval::Detail plus = fg::eval::evaluate(program, on + h * t[j]);
    const fg::eval::Detail minus = fg::eval::evaluate(program, on - h * t[j]);
    if (plus.sample.patch.bits != minus.sample.patch.bits) return false;  // an edge is near
    const Vec3 turn = plus.sample.gradient - minus.sample.gradient;
    for (int i = 0; i < 2; ++i) a[i][j] = dot(t[i], turn) / (2.0 * h);
  }
  const double b = 0.5 * (a[0][1] + a[1][0]);
  const double mean = 0.5 * (a[0][0] + a[1][1]);
  const double half = 0.5 * (a[0][0] - a[1][1]);
  const double spread = std::sqrt(half * half + b * b);
  k1 = mean + spread;
  k2 = mean - spread;
  return true;
}
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[TEST()_16]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[curvature_test.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_211
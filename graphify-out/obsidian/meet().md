---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L229"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# meet()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:229](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:229)

```cpp
// The point nearest to m that lies on all the sheets, or as near to all of them as can be.
Vec3 meet(const std::vector<Sheet>& sheets, const Vec3& m) {
  double a[3][3] = {};
  double b[3] = {};
  for (const Sheet& s : sheets) {
    const double n[3] = {s.n.x, s.n.y, s.n.z};
    const double d = dot(s.n, s.p - m);
    for (int i = 0; i < 3; ++i) {
      b[i] += d * n[i];
      for (int j = 0; j < 3; ++j) a[i][j] += n[i] * n[j];
    }
  }
  // Jacobi's method: the eigenvectors of a end up in the columns of v.
  double v[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
  for (int sweep = 0; sweep < 12; ++sweep) {
    for (int p = 0; p < 2; ++p) {
      for (int q = p + 1; q < 3; ++q) {
        if (std::abs(a[p][q]) < 1e-18) continue;
        const double theta = (a[q][q] - a[p][p]) / (2.0 * a[p][q]);
        const double t = (theta >= 0 ? 1.0 : -1.0) / (std::abs(theta) + hypot2(theta, 1.0));
        const double c = 1.0 / hypot2(t, 1.0);
        const double s = t * c;
        for (int k = 0; k < 3; ++k) {
          const double x = a[k][p];
          const double y = a[k][q];
          a[k][p] = c * x - s * y;
          a[k][q] = s * x + c * y;
        }
        for (int k = 0; k < 3; ++k) {
          const double x = a[p][k];
          const double y = a[q][k];
          a[p][k] = c * x - s * y;
          a[q][k] = s * x + c * y;
          const double g = v[k][p];
          const double h = v[k][q];
          v[k][p] = c * g - s * h;
          v[k][q] = s * g + c * h;
        }
      }
    }
  }
  // Directions the sheets say nothing about are left alone.
  const double most = std::max({a[0][0], a[1][1], a[2][2]});
  Vec3 out = m;
  for (int k = 0; k < 3; ++k) {
    if (!(a[k][k] > 0.005 * most)) continue;
    const double t = (v[0][k] * b[0] + v[1][k] * b[1] + v[2][k] * b[2]) / a[k][k];
    out = out + t * Vec3{v[0][k], v[1][k], v[2][k]};
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-place_corners()]] - `calls` [EXTRACTED]
- [[Sheet]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[hypot2()]] - `calls` [INFERRED]
- [[surface.cpp]] - `contains` [EXTRACTED]
- [[vector_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179
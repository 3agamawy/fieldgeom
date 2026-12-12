---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L205"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# touching_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:205](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:205)

```cpp
// Where two surfaces touch, a curve in which they also cross runs through itself, like the middle
// of an 8. Looks for such a place near p: a point of both surfaces where they have one normal.
bool touching_point(const Carrier& a, const Carrier& b, Vec3& p) {
  const auto miss = [&](const Vec3& q) {
    const Vec3 n = cross(normal(a, q), normal(b, q));
    const double r = std::min({roundness(a, q), roundness(b, q), 1e3});
    return std::array<double, 5>{value(a, q), value(b, q), r * n.x, r * n.y, r * n.z};
  };
  for (int i = 0; i < 30; ++i) {
    const double e = 1e-5 * std::min({roundness(a, p), roundness(b, p), 1.0});
    const std::array<double, 5> f = miss(p);
    const Vec3 axes[3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
    double m[3][3] = {};
    double g[3] = {};
    double d[3][5];
    for (int x = 0; x < 3; ++x) {
      const std::array<double, 5> hi = miss(p + e * axes[x]);
      const std::array<double, 5> lo = miss(p - e * axes[x]);
      for (std::size_t k = 0; k < 5; ++k) d[x][k] = (hi[k] - lo[k]) / (2.0 * e);
    }
    for (int x = 0; x < 3; ++x) {
      for (std::size_t k = 0; k < 5; ++k) g[x] -= d[x][k] * f[k];
      for (int y = 0; y < 3; ++y) {
        for (std::size_t k = 0; k < 5; ++k) m[x][y] += d[x][k] * d[y][k];
      }
    }
    Vec3 step;
    if (!solve({m[0][0], m[0][1], m[0][2]}, {m[1][0], m[1][1], m[1][2]},
               {m[2][0], m[2][1], m[2][2]}, {g[0], g[1], g[2]}, step)) {
      return false;
    }
    p = p + step;
    if (norm(step) < 1e-11 * (1.0 + norm(p))) {
      const std::array<double, 5> left = miss(p);
      return std::fabs(left[0]) < kTouch && std::fabs(left[1]) < kTouch &&
             std::fabs(left[2]) + std::fabs(left[3]) + std::fabs(left[4]) < 1e-6;
    }
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[Carrier]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[follow()_1]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[normal()]] - `calls` [EXTRACTED]
- [[roundness()]] - `calls` [EXTRACTED]
- [[solve()]] - `calls` [EXTRACTED]
- [[value()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20
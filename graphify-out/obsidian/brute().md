---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 354"
location: "L171"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# brute()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:171](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:171)

```cpp
// The distance from p to the surface by brute force: the nearest of a grid of points, walked
// downhill from the best few with ever smaller steps.
double brute(const PatchSurface& s, const std::vector<Vec3>& grid, int n, const Vec3& p) {
  std::vector<std::size_t> best(grid.size());
  for (std::size_t i = 0; i < best.size(); ++i) {
    best[i] = i;
  }
  const auto far = [&](std::size_t i) { return dot(grid[i] - p, grid[i] - p); };
  std::partial_sort(best.begin(), best.begin() + 12, best.end(),
                    [&](std::size_t a, std::size_t b) { return far(a) < far(b); });
  double least = 1e300;
  const double lo[2] = {s.ku.front(), s.kv.front()};
  const double hi[2] = {s.ku.back(), s.kv.back()};
  for (int k = 0; k < 12; ++k) {
    double at[2] = {lo[0] + (hi[0] - lo[0]) * static_cast<double>(best[k] / (n + 1)) / n,
                    lo[1] + (hi[1] - lo[1]) * static_cast<double>(best[k] % (n + 1)) / n};
    double here = far(best[k]);
    for (double step = 1.0 / n; step > 1e-9;) {
      bool moved = false;
      for (int way = 0; way < 8; ++way) {
        static constexpr int kWay[8][2] = {{1, 0}, {-1, 0}, {0, 1},  {0, -1},
                                           {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};
        const double u = std::clamp(at[0] + kWay[way][0] * step * (hi[0] - lo[0]), lo[0], hi[0]);
        const double v = std::clamp(at[1] + kWay[way][1] * step * (hi[1] - lo[1]), lo[1], hi[1]);
        const Vec3 d = point_at(s, u, v).at - p;
        if (dot(d, d) < here) {
          here = dot(d, d);
          at[0] = u;
          at[1] = v;
          moved = true;
        }
      }
      step = moved ? step : 0.5 * step;
    }
    least = std::min(least, here);
  }
  return std::sqrt(least);
}
```
<!-- context:end -->

## Connections
- [[PatchSurface]] - `references` [EXTRACTED]
- [[TEST()_15]] - `calls` [EXTRACTED]
- [[TEST()_5]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[point_at()_1]] - `calls` [INFERRED]
- [[vector_89]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_354
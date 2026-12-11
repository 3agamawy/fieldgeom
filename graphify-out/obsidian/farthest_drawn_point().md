---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 46"
location: "L105"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_46
---

# farthest_drawn_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:105](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:105)

```cpp
// Seeded points spread evenly over the drawn area, each with its distance to the true surface.
double farthest_drawn_point(const Drawn& d, std::size_t count) {
  const Surface& s = d.surface;
  std::vector<double> area(s.triangles.size() / 3);
  for (std::size_t t = 0; t < area.size(); ++t) {
    const Triangle k = triangle(s, t);
    area[t] = norm(cross(k.b - k.a, k.c - k.a));
  }
  std::mt19937_64 rng(20261206);
  std::discrete_distribution<std::size_t> pick(area.begin(), area.end());
  std::uniform_real_distribution<double> unit(0.0, 1.0);
  double worst = 0.0;
  for (std::size_t i = 0; i < count; ++i) {
    const Triangle k = triangle(s, pick(rng));
    double u = unit(rng);
    double v = unit(rng);
    if (u + v > 1.0) {
      u = 1.0 - u;
      v = 1.0 - v;
    }
    const Vec3 p = k.a + u * (k.b - k.a) + v * (k.c - k.a);
    worst = std::max(worst, distance_to_true(*d.scene->program, p, 0.01 * s.tolerance));
  }
  return worst;
}
```
<!-- context:end -->

## Connections
- [[Drawn]] - `references` [EXTRACTED]
- [[TEST()_33]] - `calls` [EXTRACTED]
- [[distance_to_true()]] - `calls` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_46]] - `references` [EXTRACTED]
- [[triangle()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_46
---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 46"
location: "L131"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_46
---

# farthest_true_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:131](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:131)

```cpp
// The reverse: seeded points of the true surface, each with its distance to the drawn one.
double farthest_true_point(const Drawn& d, std::size_t count) {
  const Surface& s = d.surface;
  const fg::Box3 box = d.scene->program->bounds;
  std::mt19937_64 rng(7);
  std::uniform_real_distribution<double> unit(-0.05, 1.05);
  double worst = 0.0;
  std::size_t found = 0;
  for (std::size_t i = 0; i < 40 * count && found < count; ++i) {
    const Vec3 p =
        box.lo + Vec3{unit(rng) * (box.hi.x - box.lo.x), unit(rng) * (box.hi.y - box.lo.y),
                      unit(rng) * (box.hi.z - box.lo.z)};
    const fg::query::Closest c = fg::query::closest_point(*d.scene->program, p);
    if (!c.found) continue;
    ++found;
    double best = std::numeric_limits<double>::infinity();
    for (std::size_t t = 0; t < s.triangles.size() / 3; ++t) {
      const Triangle k = triangle(s, t);
      best = std::min(best, distance_to_triangle(c.point, k.a, k.b, k.c));
    }
    worst = std::max(worst, best + c.point_error);
  }
  EXPECT_EQ(found, count);
  return worst;
}
```
<!-- context:end -->

## Connections
- [[Drawn]] - `references` [EXTRACTED]
- [[TEST()_39]] - `calls` [EXTRACTED]
- [[distance_to_triangle()_1]] - `calls` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_56]] - `references` [EXTRACTED]
- [[triangle()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_46
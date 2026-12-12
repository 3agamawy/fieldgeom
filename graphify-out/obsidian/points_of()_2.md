---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# points_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:116](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:116)

```cpp
std::vector<Vec3> points_of(const Bricks& b, std::mt19937_64& rng, int count) {
  const fg::Box3 box = b.set->info().bounds;
  const Vec3 size = box.hi - box.lo;
  const double more = 0.2 * std::max({size.x, size.y, size.z});
  const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
  std::vector<Vec3> out;
  for (int i = 0; i < count; ++i) {
    Vec3 p{box.lo.x - more + unit() * (size.x + 2.0 * more),
           box.lo.y - more + unit() * (size.y + 2.0 * more),
           box.lo.z - more + unit() * (size.z + 2.0 * more)};
    if (i % 2 == 1) {
      // Pulled to the surface, to within a distance between a tenth of the part and a nanometre.
      const FaceSetSample s = b.set->eval(p);
      if (s.has_closest) {
        const Vec3 at = s.closest.mid();
        const double near = more * std::pow(10.0, -8.0 * unit());
        p = at + near * Vec3{2.0 * unit() - 1.0, 2.0 * unit() - 1.0, 2.0 * unit() - 1.0};
      }
    }
    out.push_back(p);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[TEST()_40]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[motion_of()]] - `calls` [EXTRACTED]
- [[mt19937_64_13]] - `references` [EXTRACTED]
- [[stand()]] - `calls` [EXTRACTED]
- [[vector_127]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48
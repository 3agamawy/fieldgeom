---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 189"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_189
---

# points_around()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[boundary_test.cpp]] · [tests/boundary_test.cpp:103](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:103)

```cpp
// Half of the points anywhere around the part, half close to its surface.
std::vector<Vec3> points_around(const fg::boundary::Table& t, int count) {
  std::mt19937_64 rng(0x5eed'7ab1);
  const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
  const fg::Box3 box = t.solid->info().bounds;
  const Vec3 size = box.hi - box.lo;
  const double more = 0.2 * std::max({size.x, size.y, size.z});
  std::vector<Vec3> out;
  for (int i = 0; i < count; ++i) {
    Vec3 p = box.lo - Vec3{more, more, more} +
             Vec3{unit() * (size.x + 2.0 * more), unit() * (size.y + 2.0 * more),
                  unit() * (size.z + 2.0 * more)};
    if (i % 2 == 1) {
      const double near = more * std::pow(10.0, -5.0 * unit());
      p = t.solid->eval(p).closest.mid() +
          near * Vec3{2.0 * unit() - 1.0, 2.0 * unit() - 1.0, 2.0 * unit() - 1.0};
    }
    out.push_back(p);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `references` [INFERRED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[Table]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[agrees_with_its_formula()]] - `calls` [EXTRACTED]
- [[boundary_test.cpp]] - `contains` [EXTRACTED]
- [[vector_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_189
---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L286"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# motion_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:286](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:286)

```cpp
// Runs that start near the surface and move and turn in small steps.
Motion motion_of(const Bricks& b, std::uint64_t seed, std::size_t runs, int steps) {
  const fg::Box3 box = b.set->info().bounds;
  const double size = norm(box.hi - box.lo);
  std::mt19937_64 rng(seed);
  const auto any = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; };
  Motion m;
  m.runs = runs;
  m.body = tool(static_cast<float>(size));
  const std::vector<Vec3> starts = points_of(b, rng, static_cast<int>(runs));
  for (std::size_t r = 0; r < runs; ++r) {
    const Vec3 way = (0.002 * size) * Vec3{any(), any(), any()};
    double turn[4] = {any(), any(), any(), any()};
    const double spin[4] = {0.02 * any(), 0.02 * any(), 0.02 * any(), 0.02 * any()};
    for (int i = 0; i < steps; ++i) {
      const Vec3 at = starts[r] + static_cast<double>(i) * way;
      brick::Pose p{at.x, at.y, at.z, {}, static_cast<std::uint32_t>(r), 0};
      for (int k = 0; k < 4; ++k) {
        turn[k] += spin[k];
        p.turn[k] = static_cast<float>(turn[k]);
      }
      m.poses.push_back(p);
    }
  }
  return m;
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[Motion]] - `references` [EXTRACTED]
- [[TEST()_17]] - `calls` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[norm()_4]] - `calls` [INFERRED]
- [[points_of()_1]] - `calls` [EXTRACTED]
- [[size_t_24]] - `references` [EXTRACTED]
- [[tool()]] - `calls` [EXTRACTED]
- [[uint64_t_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48
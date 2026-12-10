---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# passes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:61](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:61)

```cpp
// Finishing passes: over a raster the tool comes down along its axis until the tip touches. `tilt`:
// from all sides, or else all from above, each turned a little further.
std::vector<brick::Pose> passes(const fg::brep::Bricks& bricks, std::size_t runs, bool tilt,
                                unsigned threads) {
  const fg::Box3 box = bricks.set->info().bounds;
  const double size = norm(box.hi - box.lo);
  const Vec3 mid = 0.5 * (box.lo + box.hi);
  const brick::View view = bricks.view();
  std::vector<brick::Pose> out(runs * kRaster * kRaster);
  const auto work = [&](std::size_t thread) {
    for (std::size_t k = thread; k < runs; k += threads) {
      const double share = (static_cast<double>(k) + 0.5) / static_cast<double>(runs);
      const double up = tilt ? 1.0 - share : 1.0;
      const double turn = 2.399963229728653 * static_cast<double>(k);
      const double flat = std::sqrt(std::max(0.0, 1.0 - up * up));
      const Vec3 axis{flat * std::cos(turn), flat * std::sin(turn), up};
      const Vec3 side = cross(axis, Vec3{-std::sin(turn), std::cos(turn), 0.0});
      const Vec3 a = (1.0 / norm(side)) * side;
      const Vec3 b = cross(axis, a);
      for (std::size_t i = 0; i < kRaster * kRaster; ++i) {
        const double n = static_cast<double>(kRaster);
        const double u = (static_cast<double>(i / kRaster) + 0.5) / n - 0.5;
        const double v = (static_cast<double>(i % kRaster) + 0.5) / n - 0.5;
        Vec3 p = mid + (0.8 * size * u) * a + (0.8 * size * v) * b + (0.6 * size) * axis;
        double down = 0.0;
        for (int hop = 0; hop < 200 && down < 1.1 * size; ++hop) {
          const brick::Answer at = brick::lookup(view, p.x, p.y, p.z);
          double far = static_cast<double>(at.value) - 3.0;
          if (at.state != brick::kCertified) {
            far = std::max(far, 0.01 * size);
          }
          if (far < 1e-3) {
            break;
          }
          p = p - far * axis;
          down += far;
        }
        p = p - 3.0 * axis;  // the body starts at the tip
        out[k * kRaster * kRaster + i] = {
            p.x,
            p.y,
            p.z,
            {static_cast<float>(1.0 + axis.z), static_cast<float>(-axis.y),
             static_cast<float>(axis.x), 0.0F},
            static_cast<std::uint32_t>(k),
            0};
      }
    }
  };
  std::vector<std::thread> pool;
  for (unsigned t = 1; t < threads; ++t) {
    pool.emplace_back(work, t);
  }
  work(0);
  for (std::thread& t : pool) {
    t.join();
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[Pose]] - `references` [EXTRACTED]
- [[check()_4]] - `calls` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[prepare()_1]] - `calls` [EXTRACTED]
- [[size_t_50]] - `references` [EXTRACTED]
- [[vector_106]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69
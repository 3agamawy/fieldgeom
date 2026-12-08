---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 162"
location: "L191"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# make_runs()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:191](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:191)

```cpp
Runs make_runs(const fg::brep::Bricks& bricks, std::size_t runs, std::size_t raster,
               unsigned threads) {
  Runs out;
  const fg::Box3 box = bricks.set->info().bounds;
  const double size = norm(box.hi - box.lo);
  const Vec3 mid = 0.5 * (box.lo + box.hi);
  // A 6 mm tool for a part of 100 mm, 7.5 diameters out of a holder 4 times as thick.
  const double r = 0.03 * size;
  const auto add = [&](double up, double radius) {
    out.body.push_back({0.0F, 0.0F, static_cast<float>(up), static_cast<float>(radius)});
  };
  for (int i = 0; i < 24; ++i) {
    add(r * (1.0 + 0.6 * i), r);
  }
  for (int i = 0; i < 8; ++i) {
    add(r * (19.0 + 2.5 * i), 4.0 * r);
  }
  out.scores.resize(runs);
  out.poses.resize(runs * raster * raster);
  const brick::View view = bricks.view();
  timed(threads, runs, [&](std::size_t k) {
    // The sides are spread evenly over the upper half of a sphere.
    const double up = 1.0 - (static_cast<double>(k) + 0.5) / static_cast<double>(runs);
    const double turn = 2.399963229728653 * static_cast<double>(k);
    const double flat = std::sqrt(1.0 - up * up);
    const Vec3 axis{flat * std::cos(turn), flat * std::sin(turn), up};
    // The turn that takes z to the axis.
    const double q[4] = {1.0 + axis.z, -axis.y, axis.x, 0.0};
    const Vec3 side =
        cross(axis, std::fabs(axis.x) < 0.7 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0});
    const Vec3 a = (1.0 / norm(side)) * side;
    const Vec3 b = cross(axis, a);
    for (std::size_t i = 0; i < raster * raster; ++i) {
      const double u = (static_cast<double>(i / raster) + 0.5) / static_cast<double>(raster) - 0.5;
      const double v = (static_cast<double>(i % raster) + 0.5) / static_cast<double>(raster) - 0.5;
      Vec3 p = mid + (0.7 * size * u) * a + (0.7 * size * v) * b + (0.6 * size) * axis;
      double down = 0.0;
      for (int hop = 0; hop < 64 && down < 1.2 * size; ++hop) {
        const brick::Answer at = brick::lookup(view, p.x, p.y, p.z);
        double far = static_cast<double>(at.value) - r;
        if (at.state != brick::kCertified) {
          far = std::max(far, 0.01 * size);
        }
        if (far < 1e-3) {
          break;
        }
        p = p - far * axis;
        down += far;
      }
      p = p - r * axis;  // the body starts at the tip
      out.poses[k * raster * raster + i] = {
          p.x,
          p.y,
          p.z,
          {static_cast<float>(q[0]), static_cast<float>(q[1]), static_cast<float>(q[2]), 0.0F},
          static_cast<std::uint32_t>(k),
          0};
    }
  });
  return out;
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[Runs]] - `references` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[norm()_4]] - `calls` [INFERRED]
- [[simulate()]] - `calls` [EXTRACTED]
- [[size_t_17]] - `references` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]
- [[timed()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162
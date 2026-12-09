---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 162"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# make_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:66](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:66)

```cpp
// Points in the box of the solid and a fifth of its size around it: anywhere, or as the pixels of
// one slice after another.
std::vector<Vec3> make_points(const fg::Box3& box, std::size_t n, bool slices) {
  const Vec3 size = box.hi - box.lo;
  const double more = 0.2 * std::max({size.x, size.y, size.z});
  const Vec3 lo = box.lo - Vec3{more, more, more};
  const Vec3 span = size + Vec3{2.0 * more, 2.0 * more, 2.0 * more};
  std::vector<Vec3> out(n);
  std::mt19937_64 rng(0x5eed'0004);
  const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
  constexpr std::size_t kWide = 1024;
  const std::size_t layers = (n + kWide * kWide - 1) / (kWide * kWide);
  for (std::size_t i = 0; i < n; ++i) {
    if (slices) {
      const auto x = static_cast<double>(i % kWide);
      const auto y = static_cast<double>(i / kWide % kWide);
      const auto z = static_cast<double>(i / (kWide * kWide));
      out[i] = {lo.x + span.x * (x + 0.5) / kWide, lo.y + span.y * (y + 0.5) / kWide,
                lo.z + span.z * (z + 0.5) / static_cast<double>(layers)};
    } else {
      const double x = unit();
      const double y = unit();
      out[i] = {lo.x + span.x * x, lo.y + span.y * y, lo.z + span.z * unit()};
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[near_points()]] - `calls` [EXTRACTED]
- [[run()_2]] - `calls` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]
- [[vector_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162
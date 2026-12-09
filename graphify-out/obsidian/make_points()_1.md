---
source_file: "bench/engine_race.cpp"
type: "code"
community: "Community 228"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_228
---

# make_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine_race.cpp]] · [bench/engine_race.cpp:61](vscode://file/C:/Users/3agamawy/fieldgeom/bench/engine_race.cpp:61)

```cpp
// Points in the box and a fifth of its size around it, the same ones every time.
std::vector<fg::Vec3> make_points(const fg::Box3& box, std::size_t count) {
  std::mt19937_64 rng(0x5eed'4ace);
  const auto unit = [&rng] { return 1.4 * static_cast<double>(rng() >> 11) * 0x1.0p-53 - 0.2; };
  std::vector<fg::Vec3> out(count);
  for (fg::Vec3& p : out) {
    const fg::Vec3 size = box.hi - box.lo;
    const double x = unit();
    const double y = unit();
    const double z = unit();
    p = box.lo + fg::Vec3{x * size.x, y * size.y, z * size.z};
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[engine_race.cpp]] - `contains` [EXTRACTED]
- [[main()_2]] - `calls` [EXTRACTED]
- [[processor()]] - `calls` [EXTRACTED]
- [[size_t_24]] - `references` [EXTRACTED]
- [[vector_60]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_228
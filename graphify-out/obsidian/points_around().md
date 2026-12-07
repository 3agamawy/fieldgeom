---
source_file: "tests/determinism_test.cpp"
type: "code"
community: "Community 151"
location: "L105"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# points_around()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[determinism_test.cpp]] · [tests/determinism_test.cpp:105](vscode://file/C:/Users/3agamawy/fieldgeom/tests/determinism_test.cpp:105)

```cpp
// Points in the box and around it, from the generator's own integers: no library decides how
// they become numbers.
std::vector<fg::Vec3> points_around(const fg::Box3& box, int count, std::uint64_t seed) {
  std::mt19937_64 rng(seed);
  const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
  const fg::Vec3 size = box.hi - box.lo;
  const double more = 0.2 * std::max({size.x, size.y, size.z});
  std::vector<fg::Vec3> out;
  for (int i = 0; i < count; ++i) {
    const double x = box.lo.x - more + unit() * (size.x + 2.0 * more);
    const double y = box.lo.y - more + unit() * (size.y + 2.0 * more);
    const double z = box.lo.z - more + unit() * (size.z + 2.0 * more);
    out.push_back({x, y, z});
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[determinism_test.cpp]] - `contains` [EXTRACTED]
- [[digest_of()]] - `calls` [EXTRACTED]
- [[uint64_t_12]] - `references` [EXTRACTED]
- [[vector_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151
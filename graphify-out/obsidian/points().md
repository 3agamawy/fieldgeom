---
source_file: "tests/shape_test.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L206"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_test.cpp]] · [tests/shape_test.cpp:206](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:206)

```cpp
std::vector<fg::Vec3> points(int count, std::uint64_t seed, double reach) {
  std::mt19937_64 rng(seed);
  const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
  std::vector<fg::Vec3> out;
  for (int i = 0; i < count; ++i) {
    const double x = (2.0 * unit() - 1.0) * reach;
    const double y = (2.0 * unit() - 1.0) * reach;
    const double z = (2.0 * unit() - 1.0) * reach;
    out.push_back({x, y, z});
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[TEST()_15]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[shape_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_20]] - `references` [EXTRACTED]
- [[vector_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission
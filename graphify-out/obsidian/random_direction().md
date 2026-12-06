---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# random_direction()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:27)

```cpp
// A direction, evenly spread over the sphere.
Vec3 random_direction(std::mt19937_64& rng) {
  for (;;) {
    const Vec3 v{between(rng, -1.0, 1.0), between(rng, -1.0, 1.0), between(rng, -1.0, 1.0)};
    const double len = norm(v);
    if (len > 0.1 && len <= 1.0) {
      return v / len;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_4]] - `references` [EXTRACTED]
- [[norm()_1]] - `calls` [INFERRED]
- [[random_frame()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders
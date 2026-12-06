---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# random_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:37](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:37)

```cpp
Frame3 random_frame(std::mt19937_64& rng, double reach) {
  const Vec3 z = random_direction(rng);
  const Vec3 x = any_perpendicular(z);
  return {{between(rng, -reach, reach), between(rng, -reach, reach), between(rng, -reach, reach)},
          x,
          cross(z, x),
          z};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[between()]] - `calls` [INFERRED]
- [[cross()_1]] - `calls` [INFERRED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_2]] - `references` [EXTRACTED]
- [[random_case()]] - `calls` [EXTRACTED]
- [[random_direction()]] - `calls` [EXTRACTED]
- [[random_surface()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders
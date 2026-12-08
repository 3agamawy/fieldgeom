---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 141"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# random_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:95](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:95)

```cpp
Frame3 random_frame(std::mt19937_64& rng, double reach) {
  const Vec3 z = random_direction(rng);
  const Vec3 x = fg::any_perpendicular(z);
  return {random_point(rng, reach), x, cross(z, x), z};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[TEST()_2]] - `calls` [EXTRACTED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[cross()_2]] - `calls` [INFERRED]
- [[hyperbola_ref()]] - `calls` [EXTRACTED]
- [[mt19937_64_1]] - `references` [EXTRACTED]
- [[parabola_ref()]] - `calls` [EXTRACTED]
- [[random_direction()]] - `calls` [EXTRACTED]
- [[random_point()]] - `calls` [INFERRED]
- [[random_turn()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141
---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# box_foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:73](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:73)

```cpp
Foot box_foot(const Params& k, const IVec3& p) {
  const Interval c[3] = {p.x, p.y, p.z};
  Nearest best;
  for (int axis = 0; axis < 3; ++axis) {
    for (int side = 0; side < 2; ++side) {
      // The nearest point of this rectangle: on its plane along `axis`, clamped along the others.
      Interval q[3];
      Interval d2(0.0);
      for (int j = 0; j < 3; ++j) {
        q[j] = j == axis ? Interval(side == 0 ? -k[j] : k[j]) : clamp(c[j], -k[j], k[j]);
        d2 += sqr(c[j] - q[j]);
      }
      double n[3] = {0.0, 0.0, 0.0};
      n[axis] = side == 0 ? -1.0 : 1.0;
      best.offer(
          d2,
          {{q[0], q[1], q[2]}, {n[0], n[1], n[2]}, static_cast<std::uint32_t>(2 * axis + side)});
    }
  }
  return best.foot();
}
```
<!-- context:end -->

## Connections
- [[Foot_1]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Params_2]] - `references` [EXTRACTED]
- [[clamp()]] - `calls` [INFERRED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders
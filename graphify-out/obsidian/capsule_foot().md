---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# capsule_foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:117](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:117)

```cpp
Foot capsule_foot(const Params& k, const IVec3& p) {
  const double r = k[0];
  const double h = k[1];
  const Interval zc = clamp(p.z, -h, h);  // the nearest point of the segment is (0, 0, zc)
  IVec3 u;
  if (!direction({p.x, p.y, p.z - zc}, u)) {
    u = kAlongX;  // on the segment
  }
  const double z = p.z.mid();
  const std::uint32_t face = z < -h ? 1U : (z > h ? 2U : 0U);
  return {{Interval(r) * u.x, Interval(r) * u.y, zc + Interval(r) * u.z}, u.mid(), face};
}
```
<!-- context:end -->

## Connections
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[Foot_1]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Params_2]] - `references` [EXTRACTED]
- [[clamp()]] - `calls` [INFERRED]
- [[direction()]] - `calls` [INFERRED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders
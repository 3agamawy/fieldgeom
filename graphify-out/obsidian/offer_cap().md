---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L96"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# offer_cap()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:96](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:96)

```cpp
// The nearest point of the disc of radius r at height z_cap, and its squared distance.
void offer_cap(Nearest& best, double r, double z_cap, std::uint32_t face, const IVec3& p,
               const Interval& rho, const IVec3& u) {
  const Interval rc = min(rho, Interval(r));
  best.offer(sqr(rho - rc) + sqr(p.z - Interval(z_cap)),
             {{rc * u.x, rc * u.y, Interval(z_cap)}, {0.0, 0.0, z_cap < 0.0 ? -1.0 : 1.0}, face});
}
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Nearest_1]] - `references` [EXTRACTED]
- [[cone_foot()]] - `calls` [EXTRACTED]
- [[cylinder_foot()]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]
- [[uint32_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders
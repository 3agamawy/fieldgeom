---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# cylinder_foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:103](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:103)

```cpp
Foot cylinder_foot(const Params& k, const IVec3& p) {
  const double r = k[0];
  const double h = k[1];
  const IVec3 u = radial(p);
  const Interval rho = rho_of(p);
  const Interval zc = clamp(p.z, -h, h);
  Nearest best;
  best.offer(sqr(rho - Interval(r)) + sqr(p.z - zc),
             {{Interval(r) * u.x, Interval(r) * u.y, zc}, {u.x.mid(), u.y.mid(), 0.0}, 0});
  offer_cap(best, r, -h, 1, p, rho, u);
  offer_cap(best, r, h, 2, p, rho, u);
  return best.foot();
}
```
<!-- context:end -->

## Connections
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[Foot_1]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Params_2]] - `references` [EXTRACTED]
- [[clamp()]] - `calls` [INFERRED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[offer_cap()]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[radial()]] - `calls` [EXTRACTED]
- [[rho_of()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders
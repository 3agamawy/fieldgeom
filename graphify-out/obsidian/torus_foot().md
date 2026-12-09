---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Community 22"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_22
---

# torus_foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:159](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:159)

```cpp
Foot torus_foot(const Params& k, const IVec3& p) {
  const IVec3 u = radial(p);
  // In the half-plane through the axis and p, the tube is a circle around (R, 0).
  IVec3 w;
  if (!direction({rho_of(p) - Interval(k[0]), Interval(0.0), p.z}, w)) {
    w = kAlongX;  // on the centre circle: straight out
  }
  const Interval ring = Interval(k[0]) + Interval(k[1]) * w.x;
  return {{ring * u.x, ring * u.y, Interval(k[1]) * w.z},
          {w.x.mid() * u.x.mid(), w.x.mid() * u.y.mid(), w.z.mid()},
          0};
}
```
<!-- context:end -->

## Connections
- [[dot-direction()]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[Foot_2]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Params_1]] - `references` [EXTRACTED]
- [[foot()_2]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[radial()]] - `calls` [EXTRACTED]
- [[rho_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_22
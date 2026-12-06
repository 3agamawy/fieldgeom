---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L130"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# cone_foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:130](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:130)

```cpp
Foot cone_foot(const Params& k, const IVec3& p) {
  const double r1 = k[0];
  const double r2 = k[1];
  const double h = k[2];
  const IVec3 u = radial(p);
  const Interval rho = rho_of(p);
  const Interval run = Interval(r2) - Interval(r1);
  const Interval rise = Interval(2.0) * Interval(h);
  const Interval a = rho - Interval(r1);
  const Interval b = p.z + Interval(h);
  // The side at parameter t in [0, 1] is the circle of radius r1 + t * run at height t * rise - h.
  const Interval t = clamp((a * run + b * rise) / (sqr(run) + sqr(rise)), 0.0, 1.0);
  const Interval sr = Interval(r1) + t * run;
  const Interval sz = t * rise - Interval(h);
  const double slope = std::sqrt(run.mid() * run.mid() + rise.mid() * rise.mid());
  const double nr = rise.mid() / slope;  // outward normal of the side in the (rho, z) half-plane
  const double nz = -run.mid() / slope;
  Nearest best;
  best.offer(sqr(rho - sr) + sqr(p.z - sz),
             {{sr * u.x, sr * u.y, sz}, {nr * u.x.mid(), nr * u.y.mid(), nz}, 0});
  if (r1 > 0.0) {
    offer_cap(best, r1, -h, 1, p, rho, u);
  }
  if (r2 > 0.0) {
    offer_cap(best, r2, h, 2, p, rho, u);
  }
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
---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L296"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# foot_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:296](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:296)

```cpp
FG_HD FootF foot_of(std::uint32_t head, const float* v, V3 p) {
  const std::uint32_t kind = head & 15U;
  const bool direct = ((head >> 4) & kDirect) != 0U;
  FootF o;
  o.stretch = 0.0F;
  o.valid = true;
  if (kind == kPlane) {
    o.n = v3(v);
    o.off = dot(o.n, p) + v[3];
    o.sense = 1.0F;
    o.s = o.off;
    return o;
  }
  if (kind == kSphere) {
    const Radial c = finish_radial(v3(v), p, v[3], v[4], direct);
    o.n = unit_of(c);
    o.off = c.m;
    o.sense = v[5];
    o.s = v[5] * c.m;
    o.stretch = c.rho > 0.0F ? v[3] / c.rho : kFar;
    return o;
  }
  const Radial c = radial(v, p, direct);
  const V3 z = v3(v + 3);
  const V3 u = unit_of(c);
  if (kind == kCylinder) {
    o.n = u;
    o.off = c.m;
    o.stretch = c.rho > 0.0F ? v[6] / c.rho : kFar;
  } else if (kind == kCone) {
    // m is the change of rho since the centre of the brick.
    o.off = v[9] + (v[11] * c.m - v[12] * c.up);
    o.valid = v[10] + (v[12] * c.m + v[11] * c.up) > 0.0F;
    o.n = v[11] * u - v[12] * z;
    o.stretch = c.rho > 0.0F ? 1.0F + size(o.off) / c.rho : kFar;
  } else {
    const float h = v[9] + c.up;
    const float t = root(c.m * c.m + h * h);
    o.n = t > 0.0F ? (c.m / t) * u + (h / t) * z : u;
    o.off = t - v[10];
    o.stretch = c.rho > 0.0F && t > 0.0F ? (v[6] + v[10]) / c.rho + v[10] / t : kFar;
  }
  o.sense = v[8];
  o.s = v[8] * o.off;
  return o;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[dot()_4]] - `calls` [EXTRACTED]
- [[evaluate()_2]] - `calls` [EXTRACTED]
- [[finish_radial()]] - `calls` [EXTRACTED]
- [[radial()_1]] - `calls` [EXTRACTED]
- [[root()_1]] - `calls` [EXTRACTED]
- [[size()]] - `calls` [EXTRACTED]
- [[uint32_t_46]] - `references` [EXTRACTED]
- [[unit_of()]] - `calls` [EXTRACTED]
- [[v3()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86
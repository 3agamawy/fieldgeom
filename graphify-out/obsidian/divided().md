---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 153"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# divided()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_math.h]] · [src/brep/patch_math.h:106](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:106)

```cpp
// The surface's point and derivatives: the numerator divided by the weight.
inline SurfacePoint divided(const Jet& j) {
  const double by = 1.0 / j.at.w;
  const auto xyz = [](const Control& c) { return Vec3{c.x, c.y, c.z}; };
  SurfacePoint o;
  o.at = by * xyz(j.at);
  o.u = by * (xyz(j.u) - j.u.w * o.at);
  o.v = by * (xyz(j.v) - j.v.w * o.at);
  o.uu = by * (xyz(j.uu) - j.uu.w * o.at - (2.0 * j.u.w) * o.u);
  o.uv = by * (xyz(j.uv) - j.uv.w * o.at - j.u.w * o.v - j.v.w * o.u);
  o.vv = by * (xyz(j.vv) - j.vv.w * o.at - (2.0 * j.v.w) * o.v);
  return o;
}
```
<!-- context:end -->

## Connections
- [[Jet]] - `references` [EXTRACTED]
- [[SurfacePoint]] - `references` [EXTRACTED]
- [[low_point()]] - `calls` [EXTRACTED]
- [[patch_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153
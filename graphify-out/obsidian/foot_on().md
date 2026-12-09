---
source_file: "include/fieldgeom/prim/formula_edges.h"
type: "code"
community: "Community 147"
location: "L161"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_147
---

# foot_on()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.h]] · [include/fieldgeom/prim/formula_edges.h:161](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula_edges.h:161)

```cpp
// The nearest place on one smooth face of a shape, seen from any side. False: the nearest place on
// that surface is not on the face, so nothing inside the face is nearest. `e`: how exact q is.
FG_HOT bool foot_on(const Step& l, V q, std::uint32_t face, float e, Foot& out) {
  const float* k = l.k;
  e *= 4.0F;
  const bool shut = ((l.open >> face) & 1U) == 0U;
  switch (l.shape) {
    case 2: {
      const std::uint32_t axis = face / 2U;
      const float c[3] = {q.x, q.y, q.z};
      float g[3] = {q.x, q.y, q.z};
      float n[3] = {0.0F, 0.0F, 0.0F};
      for (std::uint32_t i = 0; i < 3; ++i) {
        if (i != axis &&
            max_of(beyond(l, -c[i], k[i], 2U * i), beyond(l, c[i], k[i], 2U * i + 1U)) > e) {
          return false;
        }
      }
      n[axis] = (face & 1U) != 0U ? 1.0F : -1.0F;
      g[axis] = n[axis] * k[axis];
      out = {{g[0], g[1], g[2]}, {n[0], n[1], n[2]}, face};
      return shut;
    }
    case 3: {
      const float rho = length(q.x, q.y);
      if (face == 0U) {
        const float ux = rho > 0.0F ? q.x / rho : 1.0F;
        const float uy = rho > 0.0F ? q.y / rho : 0.0F;
        out = {{k[0] * ux, k[0] * uy, q.z}, {ux, uy, 0.0F}, 0U};
        return max_of(beyond(l, -q.z, k[1], 1U), beyond(l, q.z, k[1], 2U)) <= e;
      }
      const float n = face == 2U ? 1.0F : -1.0F;
      out = {{q.x, q.y, n * k[1]}, {0.0F, 0.0F, n}, face};
      return shut && rho <= k[0] + e;
    }
    case 5: {
      const float rho = length(q.x, q.y);
      if (face != 0U) {
        const float n = face == 2U ? 1.0F : -1.0F;
        const float r = face == 2U ? k[1] : k[0];
        out = {{q.x, q.y, n * k[2]}, {0.0F, 0.0F, n}, face};
        return shut && r > 0.0F && rho <= r + e;
      }
      const float run = k[1] - k[0];
      const float rise = 2.0F * k[2];
      const float slope = length(run, rise);
      const float t = ((rho - k[0]) * run + (q.z + k[2]) * rise) / (slope * slope);
      const float ux = rho > 0.0F ? q.x / rho : 1.0F;
      const float uy = rho > 0.0F ? q.y / rho : 0.0F;
      const float r = k[0] + t * run;
      out = {{r * ux, r * uy, t * rise - k[2]},
             {rise / slope * ux, rise / slope * uy, -run / slope},
             0U};
      return (t * slope >= -e || (l.open & 2U) != 0U) &&
             ((t - 1.0F) * slope <= e || (l.open & 4U) != 0U) && r >= -e;
    }
    case kPlate: {
      if (face < 2U) {
        out = {
            {q.x, q.y, face == 1U ? k[2] : -k[2]}, {0.0F, 0.0F, face == 1U ? 1.0F : -1.0F}, face};
        return shut && outline(k, q) + (face == 0U ? l.round : 0.0F) <= e;
      }
      const bool round = face >= 10U;
      const std::uint32_t part = round ? face - 8U : face;
      const float below = beyond(l, -q.z, k[2] - l.round, 0U);  // the round edge starts there
      if (round ? below < -e : (below > e || beyond(l, q.z, k[2], 1U) > e)) {
        return false;
      }
      // (u, 0 or 1): in the plane of the outline, from the middle of the part, outwards.
      const float a = abs_of(q.x) - k[0];
      const float b = abs_of(q.y) - k[1];
      const float sx = part < 4U ? ((part & 1U) != 0U ? 1.0F : -1.0F)
                                 : (((part - 6U) & 1U) != 0U ? 1.0F : -1.0F);
      const float sy = part < 6U ? ((part & 1U) != 0U ? 1.0F : -1.0F)
                                 : (((part - 6U) & 2U) != 0U ? 1.0F : -1.0F);
      V from{0.0F, 0.0F, 0.0F};  // where r = 0 is
      V u{0.0F, 0.0F, 0.0F};
      float r = 0.0F;
      if (part < 4U) {
        if (b > e) {
```
*… 46 more lines: [include/fieldgeom/prim/formula_edges.h:159-284](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula_edges.h:159)*
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Foot_4]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [INFERRED]
- [[beyond()]] - `calls` [INFERRED]
- [[close_look()]] - `calls` [INFERRED]
- [[foot()_2]] - `calls` [INFERRED]
- [[formula_edges.h]] - `contains` [EXTRACTED]
- [[length()_1]] - `calls` [INFERRED]
- [[max_of()]] - `calls` [INFERRED]
- [[outline()]] - `calls` [INFERRED]
- [[uint32_t_23]] - `references` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_147
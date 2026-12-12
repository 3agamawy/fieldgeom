---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 147"
location: "L288"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_147
---

# foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:288](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:288)

```cpp
FG_HOT Foot foot(const Step& l, V q) {
  const float* k = l.k;
  const float rho = length(q.x, q.y);
  const float ux = rho > 0.0F ? q.x / rho : 1.0F;
  const float uy = rho > 0.0F ? q.y / rho : 0.0F;
  // In the half-plane through the axis: (r, z) of the foot and of its normal.
  const auto around = [&](float r, float z, float nr, float nz, std::uint32_t face) {
    return Foot{{r * ux, r * uy, z}, {nr * ux, nr * uy, nz}, face};
  };
  switch (l.shape) {
    case 0: {
      const float d = k[0] * q.x + k[1] * q.y + k[2] * q.z - k[3];
      return {{q.x - d * k[0], q.y - d * k[1], q.z - d * k[2]}, {k[0], k[1], k[2]}, 0U};
    }
    case 1:
    case 4: {
      const float h = l.shape == 1U ? 0.0F : k[1];
      const float zc = min_of(max_of(q.z, -h), h);
      const float n = length({q.x, q.y, q.z - zc});
      const V u = n > 0.0F ? V{q.x / n, q.y / n, (q.z - zc) / n} : V{1.0F, 0.0F, 0.0F};
      const std::uint32_t face = l.shape == 1U ? 0U : (q.z < -h ? 1U : (q.z > h ? 2U : 0U));
      return {{k[0] * u.x, k[0] * u.y, zc + k[0] * u.z}, u, face};
    }
    case 2: {
      // Written so that the GPU needs no memory for it: no index that depends on q.
      const float c[3] = {q.x, q.y, q.z};
      float g[3];
      float ex[3];
      int axis = 0;
      float most = -kFar;
      bool outside = false;
      for (int i = 0; i < 3; ++i) {
        const auto low = static_cast<std::uint32_t>(2 * i);
        ex[i] = max_of(beyond(l, -c[i], k[i], low), beyond(l, c[i], k[i], low + 1U));
        g[i] = within(l, c[i], k[i], low, low + 1U);
        if (!outside && (i == 0 || ex[i] > 0.0F || ex[i] > most)) {
          axis = i;
          most = ex[i];
        }
        outside = outside || ex[i] > 0.0F;
      }
      float out[3];
      float side = 0.0F;
      for (int i = 0; i < 3; ++i) {
        const auto low = static_cast<std::uint32_t>(2 * i);
        if (!outside && i == axis) {
          g[i] = beyond(l, c[i], k[i], low + 1U) > beyond(l, -c[i], k[i], low) ? k[i] : -k[i];
        }
        out[i] = i == axis || ex[i] > 0.0F ? (g[i] < 0.0F ? -1.0F : 1.0F) : 0.0F;
        side = i == axis ? out[i] : side;
      }
      return {{g[0], g[1], g[2]},
              {out[0], out[1], out[2]},
              static_cast<std::uint32_t>(2 * axis) + (side > 0.0F ? 1U : 0U)};
    }
    case 3: {
      const float dr = rho - k[0];
      const float high = beyond(l, q.z, k[1], 2U);
      const float dz = max_of(beyond(l, -q.z, k[1], 1U), high);
      if (dr >= 0.0F || dr >= dz) {
        const float z = within(l, q.z, k[1], 1U, 2U);
        return around(k[0], z, 1.0F, dz > 0.0F ? (z < 0.0F ? -1.0F : 1.0F) : 0.0F, 0U);
      }
      const bool top = high == dz;
      return around(rho, top ? k[1] : -k[1], 0.0F, top ? 1.0F : -1.0F, top ? 2U : 1U);
    }
    case 5: {
      const float run = k[1] - k[0];
      const float rise = 2.0F * k[2];
      const float a = rho - k[0];
      const float b = q.z + k[2];
      const float slope = length(run, rise);
      const float t = along_cone(l, (a * run + b * rise) / (run * run + rise * rise));
      const float side = length(a - t * run, b - t * rise);
      const float bottom = (l.open & 2U) != 0U ? kFar : length(max_of(a, 0.0F), b);
      const float top = (l.open & 4U) != 0U ? kFar : length(max_of(rho - k[1], 0.0F), q.z - k[2]);
      if (side <= bottom && side <= top) {
        const float end = t == 0.0F ? -1.0F : (t == 1.0F ? 1.0F : 0.0F);
        return around(k[0] + t * run, t * rise - k[2], rise / slope, end - run / slope, 0U);
      }
```
*… 58 more lines: [include/fieldgeom/prim/formula.h:288-425](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:288)*
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [EXTRACTED]
- [[along_cone()]] - `calls` [EXTRACTED]
- [[around_low_end()]] - `calls` [EXTRACTED]
- [[beyond()_1]] - `calls` [EXTRACTED]
- [[foot_on()]] - `calls` [INFERRED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[min_of()]] - `calls` [EXTRACTED]
- [[near_of()_1]] - `calls` [EXTRACTED]
- [[outline()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_2]] - `calls` [EXTRACTED]
- [[within()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_147
---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L203"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# distance()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:203](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:203)

```cpp
// The formulas of prim/kernels.h. The numbers are those of prim::Shape.
FG_HD float distance(const Step& l, V q) {
  const float* k = l.k;
  switch (l.shape) {
    case 0:  // plane
      return k[0] * q.x + k[1] * q.y + k[2] * q.z - k[3];
    case 1:  // sphere
      return length(q) - k[0];
    case 2: {  // box
      const V d{max_of(beyond(l, -q.x, k[0], 0U), beyond(l, q.x, k[0], 1U)),
                max_of(beyond(l, -q.y, k[1], 2U), beyond(l, q.y, k[1], 3U)),
                max_of(beyond(l, -q.z, k[2], 4U), beyond(l, q.z, k[2], 5U))};
      const float in = max_of(d.x, max_of(d.y, d.z));
      return in <= 0.0F ? in : length({max_of(d.x, 0.0F), max_of(d.y, 0.0F), max_of(d.z, 0.0F)});
    }
    case 3: {  // cylinder
      const float dr = length(q.x, q.y) - k[0];
      const float dz = max_of(beyond(l, -q.z, k[1], 1U), beyond(l, q.z, k[1], 2U));
      const float in = max_of(dr, dz);
      return in <= 0.0F ? in : length(max_of(dr, 0.0F), max_of(dz, 0.0F));
    }
    case 4:  // capsule
      return length({q.x, q.y, max_of(abs_of(q.z) - k[1], 0.0F)}) - k[0];
    case 5: {  // cone
      const float rho = length(q.x, q.y);
      const float run = k[1] - k[0];
      const float rise = 2.0F * k[2];
      const float a = rho - k[0];
      const float b = q.z + k[2];
      const float t = min_of(max_of((a * run + b * rise) / (run * run + rise * rise), 0.0F), 1.0F);
      const float side = length(a - t * run, b - t * rise);
      const float bottom = length(max_of(a, 0.0F), b);
      const float top = length(max_of(rho - k[1], 0.0F), q.z - k[2]);
      const float d = min_of(side, min_of(bottom, top));
      return max_of(abs_of(q.z) - k[2], a * rise - b * run) < 0.0F ? -d : d;
    }
    case kTorus:
      return length(length(q.x, q.y) - k[0], q.z) - k[1];
    default: {
      const float o = outline(k, q);
      const float up = beyond(l, q.z, k[2], 1U);
      if (up > 0.0F) {
        return length(max_of(o, 0.0F), up);
      }
      const float low = around_low_end(l, o, q);
      return low <= 0.0F ? max_of(low, up) : low;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [EXTRACTED]
- [[around_low_end()]] - `calls` [EXTRACTED]
- [[beyond()]] - `calls` [EXTRACTED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[min_of()]] - `calls` [EXTRACTED]
- [[outline()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163
---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 116"
location: "L120"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# halve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_math.h]] · [src/brep/patch_math.h:120](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:120)

```cpp
// The two halves of a patch: cut in u (by = 0) or in v (by = 1).
inline void halve(const Control* c, int du, int dv, int by, Control* low, Control* high) {
  const int n = by == 0 ? du : dv;
  const int lines = by == 0 ? dv + 1 : du + 1;
  const int step = by == 0 ? dv + 1 : 1;
  const int next = by == 0 ? 1 : dv + 1;
  Control b[kMaxSurfaceDegree + 1];
  for (int k = 0; k < lines; ++k) {
    const int first = k * next;
    for (int i = 0; i <= n; ++i) {
      b[i] = c[first + i * step];
    }
    low[first] = b[0];
    high[first + n * step] = b[n];
    for (int r = 1; r <= n; ++r) {
      for (int i = 0; i + r <= n; ++i) {
        b[i] = {0.5 * (b[i].x + b[i + 1].x), 0.5 * (b[i].y + b[i + 1].y),
                0.5 * (b[i].z + b[i + 1].z), 0.5 * (b[i].w + b[i + 1].w)};
      }
      low[first + r * step] = b[0];
      high[first + (n - r) * step] = b[n - r];
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[patch_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116
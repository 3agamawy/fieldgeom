---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 153"
location: "L145"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# keep()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_math.h]] · [src/brep/patch_math.h:145](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:145)

```cpp
// The part of a patch between t0 and t1 in u (by = 0) or in v (by = 1), in place.
inline void keep(Control* c, int du, int dv, int by, double t0, double t1) {
  const int n = by == 0 ? du : dv;
  const int lines = by == 0 ? dv + 1 : du + 1;
  const int step = by == 0 ? dv + 1 : 1;
  const int next = by == 0 ? 1 : dv + 1;
  Control b[kMaxSurfaceDegree + 1];
  for (int k = 0; k < lines; ++k) {
    Control* line = c + k * next;
    Control out[kMaxSurfaceDegree + 1];
    // Control point number j: the scheme fed t1 in j of its steps and t0 in the others.
    for (int j = 0; j <= n; ++j) {
      for (int i = 0; i <= n; ++i) {
        b[i] = line[i * step];
      }
      for (int r = 1; r <= n; ++r) {
        const double t = r <= j ? t1 : t0;
        for (int i = 0; i + r <= n; ++i) {
          b[i] = {(1.0 - t) * b[i].x + t * b[i + 1].x, (1.0 - t) * b[i].y + t * b[i + 1].y,
                  (1.0 - t) * b[i].z + t * b[i + 1].z, (1.0 - t) * b[i].w + t * b[i + 1].w};
        }
      }
      out[j] = b[0];
    }
    for (int i = 0; i <= n; ++i) {
      line[i * step] = out[i];
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[patch_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153
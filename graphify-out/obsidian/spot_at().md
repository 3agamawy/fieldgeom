---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L170"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# spot_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:170](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:170)

```cpp
FG_HD PatchSpot spot_at(const Piece& piece, float s, float t) {
  V3 a[4];  // the coefficients of s^i, and their first two derivatives in t
  V3 b[4];
  V3 d[4];
  for (int i = 0; i < 4; ++i) {
    const V3* c = piece.c + 4 * i;
    a[i] = c[0] + t * (c[1] + t * (c[2] + t * c[3]));
    b[i] = c[1] + t * (2.0F * c[2] + (3.0F * t) * c[3]);
    d[i] = 2.0F * c[2] + (6.0F * t) * c[3];
  }
  PatchSpot o;
  o.at = a[0] + s * (a[1] + s * (a[2] + s * a[3]));
  o.u = a[1] + s * (2.0F * a[2] + (3.0F * s) * a[3]);
  o.uu = 2.0F * a[2] + (6.0F * s) * a[3];
  o.v = b[0] + s * (b[1] + s * (b[2] + s * b[3]));
  o.uv = b[1] + s * (2.0F * b[2] + (3.0F * s) * b[3]);
  o.vv = d[0] + s * (d[1] + s * (d[2] + s * d[3]));
  return o;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[Piece_2]] - `references` [EXTRACTED]
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[patch_foot()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60
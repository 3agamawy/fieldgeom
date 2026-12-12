---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# Piece

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Piece` · in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:24](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:24)

```cpp
// The place at (s, t), both from -0.5 to 0.5, is x, y, z plus the sum of c[4 i + j] s^i t^j.
struct Piece {
  double x, y, z;
  V3 c[16];
  float uv[4];  // the parameters at s = t = 0, and how they change with s and with t
  // How much the second derivatives of half the squared distance (ss, st and tt) can differ between
  // two places, for a point on the piece itself. What a point farther off adds is worked out for
  // each point, and `loss` is what rounding does to that, times the distance.
  float vary[3];
  float loss[3];
  float stretch;       // a step of 1 in the plane of the parameters is at most this long
  float sense;         // +1: the cross product of the derivatives points out of the solid
  std::uint32_t root;  // in Patches::nodes. kNoTrim: all of the piece is inside the face
  std::uint32_t ends;  // where the surface ends at a side of the piece: first and last s and t, as
                       // bits 0 to 3
};
```
<!-- context:end -->

## Connections
- [[Patches]] - `references` [EXTRACTED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[c_13]] - `defines` [EXTRACTED]
- [[ends_7]] - `defines` [EXTRACTED]
- [[loss_1]] - `defines` [EXTRACTED]
- [[patch_foot()]] - `references` [EXTRACTED]
- [[root_11]] - `defines` [EXTRACTED]
- [[sense_3]] - `defines` [EXTRACTED]
- [[spot_at()]] - `references` [EXTRACTED]
- [[stretch_7]] - `defines` [EXTRACTED]
- [[uint32_t_103]] - `references` [EXTRACTED]
- [[uv_5]] - `defines` [EXTRACTED]
- [[vary_1]] - `defines` [EXTRACTED]
- [[x_24]] - `defines` [EXTRACTED]
- [[y_20]] - `defines` [EXTRACTED]
- [[z_24]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60
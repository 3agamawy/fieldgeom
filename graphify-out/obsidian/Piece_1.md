---
source_file: "bench/freeform_trial.h"
type: "code"
community: "Community 299"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_299
---

# Piece

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::trial::Piece` · in [[freeform_trial.h]] · [bench/freeform_trial.h:24](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.h:24)

```cpp
// The place at (s, t), both from -0.5 to 0.5, is centre + sum of c[i][j] s^i t^j.
struct Piece {
  float c[4][4][3];
  double centre[3];
  float uv[4];  // the parameters at s = t = 0 and how they change with s and with t
  // How much the second derivatives of half the squared distance (ss, st and tt) can differ between
  // two places of the piece, for a point on the piece itself. What a point farther off adds is
  // worked out for each point. `loss`: what rounding does to that, times the distance.
  float vary[3];
  float loss[3];
  float err;
  std::uint32_t root;  // the nodes over the sides of its face. kNone: the boundary is not near
  std::uint32_t ends;  // where the surface ends at a side of the piece, as bits 0 to 3
};
```
<!-- context:end -->

## Connections
- [[Part_1]] - `references` [EXTRACTED]
- [[c_7]] - `defines` [EXTRACTED]
- [[centre_6]] - `defines` [EXTRACTED]
- [[ends_3]] - `defines` [EXTRACTED]
- [[err_4]] - `defines` [EXTRACTED]
- [[freeform_trial.h]] - `contains` [EXTRACTED]
- [[loss]] - `defines` [EXTRACTED]
- [[root_5]] - `defines` [EXTRACTED]
- [[uint32_t_46]] - `references` [EXTRACTED]
- [[uv_1]] - `defines` [EXTRACTED]
- [[vary]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_299
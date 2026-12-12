---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L327"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# way_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:327](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:327)

```cpp
// The way a piece runs between t0 and t1: its derivative there, up to a positive factor.
IVec3 way_at(const PieceCurve& c, const Piece& piece, double t0, double t1) {
  const int n = static_cast<int>(piece.degree);
  const IVec3* xyz = &c.xyz[piece.first];
  const Interval* w = &c.w[piece.first];
  IVec3 step[kTop + 1];
  IVec3 part[kTop + 1];
  for (int i = 0; i < n; ++i) {
    step[i] = xyz[i + 1] - xyz[i];
  }
  restricted(step, n - 1, t0, t1, part);
  const IVec3 along = hull_of(part, n - 1);
  if (!piece.rational) {
    return along;
  }
  // (X / W)' = (X' W - X W') / W^2
  Interval weight_step[kTop + 1];
  Interval weight_part[kTop + 1];
  for (int i = 0; i < n; ++i) {
    weight_step[i] = w[i + 1] - w[i];
  }
  restricted(weight_step, n - 1, t0, t1, weight_part);
  const Interval weight_along = hull_of(weight_part, n - 1);
  restricted(xyz, n, t0, t1, part);
  restricted(w, n, t0, t1, weight_part);
  return hull_of(weight_part, n) * along - weight_along * hull_of(part, n);
}
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Piece_14]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[hull_of()]] - `calls` [EXTRACTED]
- [[nearest_on()_2]] - `calls` [EXTRACTED]
- [[restricted()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6
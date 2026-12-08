---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 12"
location: "L687"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_12
---

# point_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:687](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:687)

```cpp
IVec3 point_at(const PieceCurve& c, std::uint32_t index, const Interval& t) {
  const Piece& piece = c.pieces[index];
  const int n = static_cast<int>(piece.degree);
  const double t0 = std::clamp(t.lo(), 0.0, 1.0);
  const double t1 = std::clamp(t.hi(), 0.0, 1.0);
  IVec3 part[kTop + 1];
  Interval weight[kTop + 1];
  if (t0 == t1) {
    // One place: de Casteljau's steps.
    const Interval at(t0);
    const Interval rest = Interval(1.0) - at;
    std::copy(&c.xyz[piece.first], &c.xyz[piece.first] + n + 1, part);
    std::copy(&c.w[piece.first], &c.w[piece.first] + n + 1, weight);
    for (int r = 1; r <= n; ++r) {
      for (int i = 0; i + r <= n; ++i) {
        part[i] = rest * part[i] + at * part[i + 1];
        if (piece.rational) {
          weight[i] = rest * weight[i] + at * weight[i + 1];
        }
      }
    }
    return piece.rational ? divide(part[0], weight[0]) : part[0];
  }
  // A stretch: it lies inside the hull of its own control points.
  restricted(&c.xyz[piece.first], n, t0, t1, part);
  if (!piece.rational) {
    return hull_of(part, n);
  }
  restricted(&c.w[piece.first], n, t0, t1, weight);
  IVec3 out = divide(part[0], weight[0]);
  for (int i = 1; i <= n; ++i) {
    out = hull(out, divide(part[i], weight[i]));
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[TEST()_3]] - `calls` [INFERRED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[cross_pieces()]] - `calls` [INFERRED]
- [[crossings()]] - `calls` [EXTRACTED]
- [[divide()]] - `calls` [EXTRACTED]
- [[hull_of()]] - `calls` [EXTRACTED]
- [[middle_of()]] - `calls` [INFERRED]
- [[nearest_on()_2]] - `calls` [EXTRACTED]
- [[restricted()]] - `calls` [EXTRACTED]
- [[uint32_t_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_12
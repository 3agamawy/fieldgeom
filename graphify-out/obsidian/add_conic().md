---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L480"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# add_conic()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:480](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:480)

```cpp
// A piece of degree 2 from its three control points in the frame's own coordinates.
void add_conic(const Frame3& f, const Interval* x, const Interval* y, const Interval* w,
               bool rational, PieceCurve& out) {
  Piece piece;
  piece.first = static_cast<std::uint32_t>(out.xyz.size());
  piece.degree = 2;
  piece.rational = rational;
  for (int i = 0; i < 3; ++i) {
    out.xyz.push_back(w[i] * IVec3(f.origin) + x[i] * IVec3(f.x) + y[i] * IVec3(f.y));
    out.w.push_back(w[i]);
  }
  add_box(out, piece);
  out.pieces.push_back(piece);
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[add_box()]] - `calls` [EXTRACTED]
- [[add_ellipse()]] - `calls` [EXTRACTED]
- [[add_hyperbola()]] - `calls` [EXTRACTED]
- [[add_parabola()]] - `calls` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6
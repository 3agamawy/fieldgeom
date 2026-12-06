---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Edge Tessellation"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Edge_Tessellation
---

# cut()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:45](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:45)

```cpp
// Cuts the stretch of the curve between two neighbouring knots, from s0 up to s1, into equal
// pieces and appends the parameters where they end. The pieces are made finer until the curve
// lies within three quarters of `tol` of each chord at a quarter, a half and three quarters of
// the piece. False when the curve has no finite points there.
bool cut(const BSplineCurve& c, double s0, double s1, double tol, std::vector<double>& ts) {
  std::uint32_t pieces = 1;
  // A curve of degree 1 is straight between its knots, with weights or without.
  if (c.degree > 1) {
    const double goal = 0.75 * tol;
    // A first guess from how much the curve bends: the chord of a piece of width w misses the
    // curve by about w * w / 8 times its second derivative.
    double bend = 0.0;
    const double h = (s1 - s0) / 4;
    for (int i = 1; i <= 3; ++i) {
      const Vec3 d = point_at(c, s0 + (i - 1) * h) - 2.0 * point_at(c, s0 + i * h) +
                     point_at(c, s0 + (i + 1) * h);
      bend = std::max(bend, norm(d));
    }
    if (!std::isfinite(bend)) return false;
    pieces = static_cast<std::uint32_t>(
        std::clamp(std::ceil(std::sqrt(2.0 * bend / goal)), 1.0, double{kMaxPieces}));
    for (;;) {
      bool fine = true;
      Vec3 a = point_at(c, s0);
      for (std::uint32_t i = 0; i < pieces && fine; ++i) {
        const double w = (s1 - s0) / pieces;
        const Vec3 b = point_at(c, s0 + w * (i + 1));
        for (const double part : {0.25, 0.5, 0.75}) {
          const double miss = distance_to_chord(point_at(c, s0 + w * (i + part)), a, b);
          if (!std::isfinite(miss)) return false;
          fine = fine && miss <= goal;
        }
        a = b;
      }
      if (fine || pieces >= kMaxPieces) break;
      pieces = std::min(kMaxPieces, pieces + pieces / 4 + 1);
    }
  }
  for (std::uint32_t i = 1; i <= pieces; ++i) ts.push_back(s0 + (s1 - s0) * i / pieces);
  return true;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[distance_to_chord()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[point_at()]] - `calls` [EXTRACTED]
- [[stretch()]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]
- [[vector_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Edge_Tessellation
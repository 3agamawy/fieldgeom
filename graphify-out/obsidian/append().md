---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L407"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# append()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:407](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:407)

```cpp
// Appends the part of a curve, whose numbers were checked, from t0 up to t1. One piece for each
// stretch between two knots. Its control points are values of the curve's blossom: the curve's
// own recurrence (de Boor), run with the start of the piece for some of its steps and the end
// of the piece for the others. Returns the reason when the part is not one curve.
const char* append(const BSplineCurve& c, double t0, double t1, PieceCurve& out) {
  const std::size_t n = c.points.size();
  const std::uint32_t p = c.degree;
  t0 = std::max(t0, c.knots[p]);
  t1 = std::min(t1, c.knots[n]);
  if (!(t0 < t1)) {
    return "has no length on its curve";
  }
  // A knot strictly inside that counts more than `degree` times cuts the curve in two.
  for (std::size_t i = 0; i + p < c.knots.size(); ++i) {
    if (c.knots[i] == c.knots[i + p] && c.knots[i] > t0 && c.knots[i] < t1) {
      return "is a B-spline curve that is not in one piece";
    }
  }
  const bool rational = !c.weights.empty();
  for (std::size_t k = p; k < n; ++k) {
    const double a = std::max(c.knots[k], t0);
    const double b = std::min(c.knots[k + 1], t1);
    if (!(a < b)) {
      continue;
    }
    Piece piece;
    piece.first = static_cast<std::uint32_t>(out.xyz.size());
    piece.degree = p;
    piece.rational = rational;
    for (std::uint32_t j = 0; j <= p; ++j) {
      IVec3 x[kTop + 1];
      Interval w[kTop + 1];
      for (std::uint32_t i = 0; i <= p; ++i) {
        const std::size_t at = k - p + i;
        w[i] = Interval(rational ? c.weights[at] : 1.0);
        x[i] = w[i] * IVec3(c.points[at]);
      }
      for (std::uint32_t r = 1; r <= p; ++r) {
        const Interval t(r <= p - j ? a : b);
        for (std::uint32_t i = p; i >= r; --i) {
          const std::size_t at = k - p + i;
          const Interval from(c.knots[at]);
          const Interval share = (t - from) / (Interval(c.knots[at + p - r + 1]) - from);
          const Interval rest = Interval(1.0) - share;
          x[i] = rest * x[i - 1] + share * x[i];
          if (rational) {
            w[i] = rest * w[i - 1] + share * w[i];
          }
        }
      }
      out.xyz.push_back(x[p]);
      out.w.push_back(rational ? w[p] : Interval(1.0));
    }
    add_box(out, piece);
    out.pieces.push_back(piece);
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[add_box()]] - `calls` [EXTRACTED]
- [[add_spline()]] - `calls` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[pieces_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6
---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L629"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# pieces_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:629](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:629)

```cpp
const char* pieces_of(const Model& m, const Edge& e, PieceCurve& out) {
  if (e.curve >= m.curves.size()) {
    return "has no curve";
  }
  if (!std::isfinite(e.t0) || !std::isfinite(e.t1)) {
    return "has no length on its curve";
  }
  const Curve& c = m.curves[e.curve];
  const double from = std::min(e.t0, e.t1);
  const double to = std::max(e.t0, e.t1);
  switch (c.kind) {
    case CurveKind::Hyperbola:
      return add_hyperbola(c.frame, c.params[0], c.params[1], from, to, out);
    case CurveKind::Parabola:
      return add_parabola(c.frame, c.params[0], from, to, out);
    case CurveKind::BSpline:
      break;
    default:
      return "has no curve that could be read, or one of a kind that is not evaluated";
  }
  if (c.spline >= m.splines.size()) {
    return "is a B-spline curve whose numbers could not be read";
  }
  const BSplineCurve& s = m.splines[c.spline];
  if (const char* why = refuse(s)) {
    return why;
  }
  const double lo = s.knots[s.degree];
  const double hi = s.knots[s.points.size()];
  const Undo undo(out);
  if (to > hi || from < lo) {
    // The edge passes the place where a closed curve starts: up to the curve's end, and on from
    // its start. A part of no length is left out.
    if (to > hi && from < lo) {
      return "has no length on its curve";
    }
    const double a = to > hi ? from : from + (hi - lo);
    const double b = to > hi ? to - (hi - lo) : to;
    if (a < hi) {
      if (const char* why = append(s, a, hi, out)) {
        return undo(why);
      }
    }
    if (lo < b) {
      if (const char* why = append(s, lo, b, out)) {
        return undo(why);
      }
    }
    return out.pieces.size() > undo.pieces ? nullptr : undo("has no length on its curve");
  }
  if (const char* why = append(s, from, to, out)) {
    return undo(why);
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-edge()_4]] - `calls` [INFERRED]
- [[dot-undo()]] - `calls` [INFERRED]
- [[Edge_16]] - `references` [EXTRACTED]
- [[Model_27]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[add_hyperbola()]] - `calls` [EXTRACTED]
- [[add_parabola()]] - `calls` [EXTRACTED]
- [[append()]] - `calls` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[refuse()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6
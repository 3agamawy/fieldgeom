---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 116"
location: "L191"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# profile_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:191](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:191)

```cpp
const char* profile_of(const Model& m, const Curve& c, double t0, double t1, Profile& out) {
  switch (c.kind) {
    case CurveKind::Line:
      if (!(t1 > t0) || !std::isfinite(t0) || !std::isfinite(t1)) {
        return "sweeps a line, and nothing says which part of it";
      }
      out.degree = 1;
      out.cuts = {t0, t1};
      out.points = {weighted(c.frame.origin + t0 * c.frame.x, 1.0),
                    weighted(c.frame.origin + t1 * c.frame.x, 1.0)};
      return nullptr;
    case CurveKind::Circle:
      out = ellipse(c.frame, c.params[0], c.params[0]);
      return nullptr;
    case CurveKind::Ellipse:
      out = ellipse(c.frame, c.params[0], c.params[1]);
      return nullptr;
    case CurveKind::BSpline: {
      if (c.spline >= m.splines.size()) {
        return "sweeps a curve whose data could not be read";
      }
      const BSplineCurve& s = m.splines[c.spline];
      if (s.degree < 1 || s.degree > kMaxSurfaceDegree) {
        return "sweeps a curve of a degree above the highest that is evaluated";
      }
      out.degree = static_cast<int>(s.degree);
      if (!sound(s.knots, s.points.size(), out.degree) ||
          (!s.weights.empty() && s.weights.size() != s.points.size())) {
        return "sweeps a curve whose data do not fit together";
      }
      std::vector<Control> line;
      for (std::size_t i = 0; i < s.points.size(); ++i) {
        const double w = s.weights.empty() ? 1.0 : s.weights[i];
        if (!(w > 0.0) || !std::isfinite(w) || !is_finite(s.points[i])) {
          return "sweeps a curve with a weight that is not positive or a point that is not finite";
        }
        line.push_back(weighted(s.points[i], w));
      }
      to_pieces(line.data(), 1, line.size(), out.degree, s.knots, out.points);
      out.cuts = cuts_of(s.knots, s.points.size(), out.degree);
      return nullptr;
    }
    default:
      return "sweeps a curve of a kind that is not read for it";
  }
}
```
<!-- context:end -->

## Connections
- [[Curve_5]] - `references` [EXTRACTED]
- [[Model_3]] - `references` [EXTRACTED]
- [[Profile_1]] - `references` [EXTRACTED]
- [[cuts_of()]] - `calls` [EXTRACTED]
- [[ellipse()]] - `calls` [EXTRACTED]
- [[from_extrusion()]] - `calls` [EXTRACTED]
- [[from_revolution()]] - `calls` [EXTRACTED]
- [[is_finite()]] - `calls` [INFERRED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[sound()]] - `calls` [EXTRACTED]
- [[to_pieces()]] - `calls` [EXTRACTED]
- [[weighted()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116
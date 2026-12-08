---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 117"
location: "L258"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_117
---

# parameter_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:258](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:258)

```cpp
double parameter_of(const Curve& c, Vec3 p) noexcept {
  const Vec3 d = p - c.frame.origin;
  switch (c.kind) {
    case CurveKind::Line:
      return dot(d, c.frame.x);
    case CurveKind::Circle:
      return std::atan2(dot(d, c.frame.y), dot(d, c.frame.x));
    case CurveKind::Ellipse: {
      const double a = c.params[0];
      const double b = c.params[1];
      const double x = dot(d, c.frame.x);
      const double y = dot(d, c.frame.y);
      double t = std::atan2(y / b, x / a);
      // The angle above is exact for a point on the ellipse. For a point beside it, a few
      // Newton steps move to the foot of the perpendicular.
      for (int i = 0; i < 4; ++i) {
        const double ex = a * std::cos(t);
        const double ey = b * std::sin(t);
        const double dx = -a * std::sin(t);
        const double dy = b * std::cos(t);
        const double f = (ex - x) * dx + (ey - y) * dy;
        const double df = dx * dx + dy * dy - (ex - x) * ex - (ey - y) * ey;
        if (!(df > 0.0)) break;
        const double step = f / df;
        if (!(std::fabs(step) < 1.0)) break;
        t -= step;
      }
      if (t > kTwoPi / 2) t -= kTwoPi;
      if (t <= -kTwoPi / 2) t += kTwoPi;
      return t;
    }
    case CurveKind::Hyperbola: {
      // With s = sinh(u) = y / b: tanh(u / 2) = s / (1 + cosh(u)).
      const double s = dot(d, c.frame.y) / c.params[1];
      return s / (1.0 + std::sqrt(1.0 + s * s));
    }
    case CurveKind::Parabola:
      return dot(d, c.frame.y) / (2.0 * c.params[0]);
    default:
      return 0.0;
  }
}
```
<!-- context:end -->

## Connections
- [[Curve_3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[dot()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_117
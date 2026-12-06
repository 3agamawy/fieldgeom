---
source_file: "src/brep/check.cpp"
type: "code"
community: "Importer Registry Tests"
location: "L246"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Importer_Registry_Tests
---

# parameter_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.cpp]] · [src/brep/check.cpp:246](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:246)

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
    default:
      return 0.0;
  }
}
```
<!-- context:end -->

## Connections
- [[Curve]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[check.cpp]] - `contains` [EXTRACTED]
- [[dot()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Importer_Registry_Tests
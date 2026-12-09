---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 320"
location: "L420"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_320
---

# point_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:420](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:420)

```cpp
Vec3 point_at(const Curve& c, double t) noexcept {
  switch (c.kind) {
    case CurveKind::Line:
      return c.frame.origin + t * c.frame.x;
    case CurveKind::Circle:
      return c.frame.origin + (c.params[0] * std::cos(t)) * c.frame.x +
             (c.params[0] * std::sin(t)) * c.frame.y;
    case CurveKind::Ellipse:
      return c.frame.origin + (c.params[0] * std::cos(t)) * c.frame.x +
             (c.params[1] * std::sin(t)) * c.frame.y;
    case CurveKind::Hyperbola: {
      const double down = 1.0 - t * t;
      return c.frame.origin + (c.params[0] * (1.0 + t * t) / down) * c.frame.x +
             (2.0 * c.params[1] * t / down) * c.frame.y;
    }
    case CurveKind::Parabola:
      return c.frame.origin + (c.params[0] * t * t) * c.frame.x +
             (2.0 * c.params[0] * t) * c.frame.y;
    default:
      return c.frame.origin;
  }
}
```
<!-- context:end -->

## Connections
- [[Curve_16]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[middle_of()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_320
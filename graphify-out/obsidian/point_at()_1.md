---
source_file: "src/brep/check.cpp"
type: "code"
community: "Expected Shell Data"
location: "L231"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# point_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.cpp]] · [src/brep/check.cpp:231](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:231)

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
    default:
      return c.frame.origin;
  }
}
```
<!-- context:end -->

## Connections
- [[Curve]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[check()_1]] - `calls` [EXTRACTED]
- [[check.cpp]] - `contains` [EXTRACTED]
- [[planar_area()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data
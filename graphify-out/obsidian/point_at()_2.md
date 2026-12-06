---
source_file: "src/brep/check.cpp"
type: "code"
community: "Web Stack Licences"
location: "L231"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# point_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:231](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:231)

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
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[check()_2]] - `calls` [EXTRACTED]
- [[planar_area()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences
---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L285"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# read_conic()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:285](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:285)

```cpp
// A circle, an ellipse, a hyperbola or a parabola. The x of a circle comes only when `circle_x`.
void read_conic(Line& line, Curve& c, bool circle_x) {
  const bool circle = line.take("circle");
  c.kind = circle                   ? CurveKind::Circle
           : line.take("ellipse")   ? CurveKind::Ellipse
           : line.take("hyperbola") ? CurveKind::Hyperbola
           : line.take("parabola")  ? CurveKind::Parabola
                                    : CurveKind::Unsupported;
  if (c.kind == CurveKind::Unsupported) return line.fail();
  const bool with_x = !circle || circle_x;
  const Vec3 o = line.vector("o=");
  const Vec3 x = with_x ? line.vector("x=") : Vec3{};
  const Vec3 z = line.vector("z=");
  c.frame = with_x ? line.frame(o, z, x) : line.frame(o, z);
  const bool two = c.kind == CurveKind::Ellipse || c.kind == CurveKind::Hyperbola;
  c.params[0] = line.number(circle ? "r=" : (two ? "a=" : "f="));
  if (two) c.params[1] = line.number("b=");
  if (!(c.params[0] > 0.0) || (two && !(c.params[1] > 0.0))) line.fail();
}
```
<!-- context:end -->

## Connections
- [[Curve_14]] - `references` [EXTRACTED]
- [[Line]] - `references` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[read_edge()]] - `calls` [EXTRACTED]
- [[read_swept()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243
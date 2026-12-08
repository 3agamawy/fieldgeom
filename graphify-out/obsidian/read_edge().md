---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L220"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# read_edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:220](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:220)

```cpp
void read_edge(Line& line, Model& m) {
  Edge e;
  Curve c;
  const auto ends = [&] {
    e.v0 = line.index("V", m.vertices.size());
    e.v1 = line.index("V", m.vertices.size());
  };
  if (line.take("line")) {
    c.kind = CurveKind::Line;
    ends();
    if (!line.good()) return;
    const Vec3 from = m.vertices[e.v0].point;
    const Vec3 along = m.vertices[e.v1].point - from;
    e.t1 = norm(along);
    if (!(e.t1 > 0.0)) return line.fail();
    c.frame = line.frame(from, any_perpendicular(along / e.t1), along / e.t1);
  } else if (line.take("spline")) {
    read_spline(line, m, c, e);
    ends();
  } else {
    const bool circle = line.take("circle");
    c.kind = circle                   ? CurveKind::Circle
             : line.take("ellipse")   ? CurveKind::Ellipse
             : line.take("hyperbola") ? CurveKind::Hyperbola
             : line.take("parabola")  ? CurveKind::Parabola
                                      : CurveKind::Unsupported;
    if (c.kind == CurveKind::Unsupported) return line.fail();
    const Vec3 o = line.vector("o=");
    const Vec3 x = circle ? Vec3{} : line.vector("x=");
    const Vec3 z = line.vector("z=");
    c.frame = circle ? line.frame(o, z) : line.frame(o, z, x);
    const bool two = c.kind == CurveKind::Ellipse || c.kind == CurveKind::Hyperbola;
    c.params[0] = line.number(circle ? "r=" : (two ? "a=" : "f="));
    if (two) c.params[1] = line.number("b=");
    ends();
    if (!line.good() || !(c.params[0] > 0.0) || (two && !(c.params[1] > 0.0))) return line.fail();
    e.t0 = parameter_of(c, m.vertices[e.v0].point);
    e.t1 = e.v0 == e.v1 ? e.t0 : parameter_of(c, m.vertices[e.v1].point);
    const bool turns = circle || c.kind == CurveKind::Ellipse;
    if (turns && e.t1 <= e.t0) e.t1 += 360.0 / kDegrees;
    if (!(e.t1 > e.t0)) return line.fail();
  }
  e.curve = static_cast<std::uint32_t>(m.curves.size());
  m.curves.push_back(c);
  m.edges.push_back(e);
}
```
<!-- context:end -->

## Connections
- [[Line]] - `references` [EXTRACTED]
- [[Model_11]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[read_equation()]] - `calls` [EXTRACTED]
- [[read_spline()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243
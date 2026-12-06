---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Spline and Edge Tests"
location: "L785"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Spline_and_Edge_Tests
---

# Ring

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:785](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:785)

```cpp
// A closed edge on a circle of the generated cylinder, with the circle written as a B-spline
// curve that starts a quarter turn before the edge's vertex.
struct Ring {
  std::string text;
  std::uint64_t curve = 0;
  fg::brep::Curve was;
  Vec3 vertex;

  explicit Ring(double gap) {
    text = read_file("cylinder_seam.stp");
    const fg::io::ImportResult r = import_text(text);
    EXPECT_EQ(r.parts.size(), 1u);
    if (r.parts.size() != 1) return;
    const fg::brep::Model& m = r.parts[0].model;
    for (const fg::brep::Edge& e : m.edges) {
      if (e.v0 != e.v1 || m.curves[e.curve].kind != fg::brep::CurveKind::Circle) continue;
      was = m.curves[e.curve];
      curve = was.source.entity_id;
      vertex = m.vertices[e.v0].point;
      break;
    }
    EXPECT_NE(curve, 0u);
    // The direction from the centre to the vertex, and the one a quarter turn on.
    const double r0 = was.params[0];
    const Vec3 u = (vertex - was.frame.origin) / r0;
    const Vec3 v = cross(was.frame.z, u);
    const BSplineCurve c = circle(was.frame.origin, u, v, r0, 3);
    std::string points;
    std::string ids;
    char buffer[200];
    for (int i = 0; i <= 8; ++i) {
      Vec3 p = c.points[static_cast<std::size_t>(i)];
      if (i == 8) p = p + gap * v;  // the curve ends beside its start
      std::snprintf(buffer, sizeof buffer, "#%d=CARTESIAN_POINT('',(%.16E,%.16E,%.16E));\n",
                    9100 + i, p.x, p.y, p.z);
      points += buffer;
      ids += (i == 0 ? "#" : ",#") + std::to_string(9100 + i);
    }
    const std::string written =
        "(BOUNDED_CURVE()B_SPLINE_CURVE(2,(" + ids +
        "),.CIRCULAR_ARC.,.T.,.F.)B_SPLINE_CURVE_WITH_KNOTS((3,2,2,2,3),(0.,0.25,0.5,0.75,1.),"
        ".UNSPECIFIED.)CURVE()GEOMETRIC_REPRESENTATION_ITEM()RATIONAL_B_SPLINE_CURVE((1.,"
        "0.7071067811865476,1.,0.7071067811865476,1.,0.7071067811865476,1.,0.7071067811865476,"
        "1.))REPRESENTATION_ITEM(''))";
    const std::string start = "\n#" + std::to_string(curve) + "=";
    const std::size_t at = text.find(start);
    const std::size_t end = text.find(';', at);
    text.replace(at + start.size(), end - at - start.size(), written);
    text.insert(text.rfind("ENDSEC;"), points);
  }
};
```
<!-- context:end -->

## Connections
- [[dot-Ring()]] - `method` [EXTRACTED]
- [[Curve]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[curve_5]] - `defines` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[string_17]] - `references` [EXTRACTED]
- [[text_1]] - `defines` [EXTRACTED]
- [[uint64_t_6]] - `references` [EXTRACTED]
- [[vertex_2]] - `defines` [EXTRACTED]
- [[was]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Spline_and_Edge_Tests
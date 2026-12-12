---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 246"
location: "L105"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# edge_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:105](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:105)

```cpp
// A box around one edge, whatever its curve. `pieces`: the edge's stretch of a B-spline curve,
// a hyperbola or a parabola, when it has one. False when nothing bounds the edge.
bool edge_box(const Model& m, const Edge& e, const PieceCurve* pieces, Box3& out) {
  if (e.curve >= m.curves.size() || e.v0 >= m.vertices.size() || e.v1 >= m.vertices.size()) {
    return false;
  }
  if (pieces != nullptr) {
    out = pieces->box;
    return out.is_finite();
  }
  const Curve& c = m.curves[e.curve];
  const Vec3 a = m.vertices[e.v0].point;
  const Vec3 b = m.vertices[e.v1].point;
  switch (c.kind) {
    case CurveKind::Line:
      out = hull(IVec3(a), IVec3(b)).box();
      return is_finite(a) && is_finite(b);
    case CurveKind::Circle:
    case CurveKind::Ellipse: {
      Stretch whole;
      whole.kind = c.kind;
      whole.frame = c.frame;
      whole.a = c.params[0];
      whole.b = c.kind == CurveKind::Circle ? c.params[0] : c.params[1];
      if (!(whole.a > 0.0 && whole.b > 0.0 && std::isfinite(whole.a) && std::isfinite(whole.b))) {
        return false;
      }
      out = box_of(whole);
      return out.is_finite();
    }
    case CurveKind::BSpline: {
      // A B-spline curve that is not evaluated still stays inside the hull of its control
      // points, as long as its numbers describe a curve at all.
      if (c.spline >= m.splines.size() || !inside_its_points(m.splines[c.spline])) {
        return false;
      }
      bool first = true;
      for (const Vec3& p : m.splines[c.spline].points) {
        out = first ? Box3{p, p} : hull(out, Box3{p, p});
        first = false;
      }
      return true;
    }
    default:
      return false;
  }
}
```
<!-- context:end -->

## Connections
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[Edge_16]] - `references` [EXTRACTED]
- [[Model_7]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[box_of()]] - `calls` [INFERRED]
- [[face_box()]] - `calls` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[inside_its_points()]] - `calls` [INFERRED]
- [[is_finite()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_246
---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 103"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_103
---

# edge_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:95](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:95)

```cpp
// A box around one edge, whatever its curve. False when nothing bounds it.
bool edge_box(const Model& m, const Edge& e, Box3& out) {
  if (e.curve >= m.curves.size() || e.v0 >= m.vertices.size() || e.v1 >= m.vertices.size()) {
    return false;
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
      // A B-spline curve stays inside the hull of its control points.
      if (c.spline >= m.splines.size() || m.splines[c.spline].points.empty()) {
        return false;
      }
      bool first = true;
      for (const Vec3& p : m.splines[c.spline].points) {
        if (!is_finite(p)) {
          return false;
        }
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
- [[Edge]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[box_of()]] - `calls` [INFERRED]
- [[face_box()]] - `calls` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[hull()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_103
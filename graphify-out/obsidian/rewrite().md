---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 354"
location: "L1011"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# rewrite()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:1011](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:1011)

```cpp
// Writes a surface again as a freeform one. Planes become B-spline surfaces whose parameters run
// unevenly. With As::Splines, the swept surfaces are written as B-spline surfaces as well.
void rewrite(Model& m, Face& face, As as, std::mt19937_64& rng) {
  const Surface old = m.surfaces[face.surface];
  const fg::Frame3& f = old.frame;
  Surface s;
  s.source = old.source;
  fg::brep::Curve c;
  if (old.kind == SurfaceKind::Plane) {
    double far = 1.0;
    for (const fg::brep::Loop& loop : face.loops) {
      for (const fg::brep::CoEdge& ce : loop.coedges) {
        for (int k = 0; k <= 16; ++k) {
          const fg::brep::Edge& e = m.edges[ce.edge];
          Vec3 p;
          if (point_on(m, e, e.t0 + (e.t1 - e.t0) * k / 16, p)) {
            far = std::max(far, fg::norm(p - f.origin));
          }
        }
      }
    }
    const std::uint32_t degree = as == As::Swept ? 1 : 3;
    BSplineSurface b;
    b.degree_u = b.degree_v = degree;
    b.rows = degree + 1;
    const double uneven = degree == 3 ? draw(rng, -0.1, 0.1) : 0.0;
    for (std::uint32_t i = 0; i <= degree; ++i) {
      for (std::uint32_t j = 0; j <= degree; ++j) {
        const double x = 2.0 * i / degree - 1.0 + (i == 1 && degree == 3 ? uneven : 0.0);
        const double y = 2.0 * j / degree - 1.0 + (j == 1 && i == 2 ? uneven : 0.0);
        b.points.push_back(f.origin + (1.1 * far * x) * f.x + (1.1 * far * y) * f.y);
      }
    }
    b.knots_u.assign(degree + 1, 0.0);
    b.knots_u.resize(2 * degree + 2, 1.0);
    b.knots_v = b.knots_u;
    s.kind = SurfaceKind::BSpline;
    s.spline = static_cast<std::uint32_t>(m.spline_surfaces.size());
    m.spline_surfaces.push_back(b);
    face.surface = static_cast<std::uint32_t>(m.surfaces.size());
    m.surfaces.push_back(s);
    return;
  }
  s.kind = SurfaceKind::Revolution;
  s.frame = f;
  if (old.kind == SurfaceKind::Cylinder) {
    if (rng() % 2 == 0) {
      s.kind = SurfaceKind::Extrusion;
      c.kind = fg::brep::CurveKind::Circle;
      c.frame = f;
      c.params[0] = old.params[0];
    } else {
      c.kind = fg::brep::CurveKind::Line;
      c.frame = {f.origin + old.params[0] * f.x, f.z, f.x, f.y};
    }
  } else if (old.kind == SurfaceKind::Cone) {
    c.kind = fg::brep::CurveKind::Line;
    const Vec3 way = std::sin(old.params[1]) * f.x + std::cos(old.params[1]) * f.z;
    c.frame = {f.origin + old.params[0] * f.x, way, f.y, cross(way, f.y)};
  } else if (old.kind == SurfaceKind::Torus) {
    c.kind = fg::brep::CurveKind::Circle;
    c.frame = {f.origin + old.params[0] * f.x, f.x, f.z, -f.y};
    c.params[0] = old.params[1];
  } else {
    // Half a circle from the south pole to the north pole.
    c.kind = fg::brep::CurveKind::BSpline;
    c.spline = static_cast<std::uint32_t>(m.splines.size());
    const double r = old.params[0];
    fg::brep::BSplineCurve half;
    half.degree = 2;
    half.points = {f.origin - r * f.z, f.origin - r * f.z + r * f.x, f.origin + r * f.x,
                   f.origin + r * f.x + r * f.z, f.origin + r * f.z};
    half.weights = {1.0, std::sqrt(0.5), 1.0, std::sqrt(0.5), 1.0};
    half.knots = {0.0, 0.0, 0.0, 1.0, 1.0, 2.0, 2.0, 2.0};
    m.splines.push_back(half);
  }
  s.curve = static_cast<std::uint32_t>(m.curves.size());
  m.curves.push_back(c);
  face.surface = static_cast<std::uint32_t>(m.surfaces.size());
  m.surfaces.push_back(s);
```
*… 40 more lines: [tests/patch_test.cpp:1009-1128](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:1009)*
<!-- context:end -->

## Connections
- [[As]] - `references` [EXTRACTED]
- [[Face_25]] - `references` [EXTRACTED]
- [[Model_29]] - `references` [EXTRACTED]
- [[TEST_P()_2]] - `calls` [EXTRACTED]
- [[draw()_1]] - `calls` [EXTRACTED]
- [[mt19937_64_11]] - `references` [EXTRACTED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[point_on()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_354
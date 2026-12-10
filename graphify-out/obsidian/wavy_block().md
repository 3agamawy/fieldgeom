---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 354"
location: "L316"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# wavy_block()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:316](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:316)

```cpp
// A block, 20 x 20 mm, from z = -6 up to a wavy B-spline surface. The control points are placed so
// that x = 20 u and y = 20 v, which makes the side of any point a matter of one height.
Model wavy_block(std::mt19937_64& rng, std::uint32_t degree, double wave, bool turned) {
  Model m;
  BSplineSurface top;
  top.degree_u = top.degree_v = degree;
  top.rows = degree + 4;
  top.knots_u.assign(degree + 1, 0.0);
  for (const double k : {0.2, 0.5, 0.7}) {
    top.knots_u.push_back(k);
  }
  top.knots_u.insert(top.knots_u.end(), degree + 1, 1.0);
  top.knots_v = top.knots_u;
  const auto place = [&](std::uint32_t i) {  // where the function t has its control value i
    double sum = 0.0;
    for (std::uint32_t k = 1; k <= degree; ++k) {
      sum += top.knots_u[i + k];
    }
    return kWide * sum / degree;
  };
  for (std::uint32_t i = 0; i < top.rows; ++i) {
    for (std::uint32_t j = 0; j < top.rows; ++j) {
      top.points.push_back({place(i), place(j), draw(rng, -wave, wave)});
    }
  }
  const std::uint32_t n = top.rows;
  m.spline_surfaces.push_back(top);
  // The corners: 0 to 3 around the bottom, 4 to 7 around the top above them.
  const double corner[4][2] = {{0.0, 0.0}, {kWide, 0.0}, {kWide, kWide}, {0.0, kWide}};
  const std::uint32_t at[4] = {0, (n - 1) * n, n * n - 1, n - 1};
  for (int k = 0; k < 8; ++k) {
    fg::brep::Vertex v;
    v.point = {corner[k % 4][0], corner[k % 4][1], k < 4 ? kDeep : top.points[at[k % 4]].z};
    m.vertices.push_back(v);
  }
  const auto edge = [&](fg::brep::Curve c, std::uint32_t v0, std::uint32_t v1, double t1) {
    fg::brep::Edge e;
    e.curve = static_cast<std::uint32_t>(m.curves.size());
    e.v0 = v0;
    e.v1 = v1;
    e.t1 = t1;
    m.curves.push_back(c);
    m.edges.push_back(e);
  };
  const auto line = [&](std::uint32_t v0, std::uint32_t v1) {
    const Vec3 d = m.vertices[v1].point - m.vertices[v0].point;
    const double len = fg::norm(d);
    fg::brep::Curve c;
    c.kind = fg::brep::CurveKind::Line;
    const Vec3 x = d / len;
    const Vec3 y = std::abs(x.z) > 0.5 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 0.0, 1.0};
    c.frame = {m.vertices[v0].point, x, y, cross(x, y)};
    edge(c, v0, v1, len);
  };
  // Edges 0 to 3 around the bottom, 4 to 7 up, 8 to 11 around the top.
  for (std::uint32_t k = 0; k < 4; ++k) {
    line(k, (k + 1) % 4);
  }
  for (std::uint32_t k = 0; k < 4; ++k) {
    line(k, k + 4);
  }
  for (std::uint32_t k = 0; k < 4; ++k) {
    fg::brep::BSplineCurve rim;
    rim.degree = degree;
    for (std::uint32_t i = 0; i < n; ++i) {
      const std::uint32_t j = n - 1 - i;
      rim.points.push_back(top.points[k == 0   ? i * n
                                      : k == 1 ? (n - 1) * n + i
                                      : k == 2 ? j * n + n - 1
                                               : j]);
    }
    rim.knots = top.knots_u;
    if (k >= 2) {
      for (std::size_t i = 0; i < rim.knots.size(); ++i) {
        rim.knots[i] = 1.0 - top.knots_u[top.knots_u.size() - 1 - i];
      }
    }
    fg::brep::Curve c;
    c.kind = fg::brep::CurveKind::BSpline;
    c.spline = static_cast<std::uint32_t>(m.splines.size());
```
*… 38 more lines: [tests/patch_test.cpp:314-431](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:314)*
<!-- context:end -->

## Connections
- [[Model_26]] - `references` [EXTRACTED]
- [[TEST()_26]] - `calls` [EXTRACTED]
- [[draw()_1]] - `calls` [EXTRACTED]
- [[mt19937_64_11]] - `references` [EXTRACTED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_62]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_354
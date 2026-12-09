---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L304"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# read_bspline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:304](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:304)

```cpp
void read_bspline(Line& line, Model& m, Surface& s) {
  BSplineSurface b;
  const std::vector<double> degrees = line.list("degrees=");
  const double rows = line.number("rows=");
  b.knots_u = line.list("knots_u=");
  b.knots_v = line.list("knots_v=");
  if (line.take("weights=")) b.weights = line.list("");
  const std::vector<double> p = line.list("points=");
  const auto whole = [](double v, double most) {
    return v >= 1.0 && v <= most && v == std::floor(v);
  };
  constexpr double kMost = kMaxSurfaceDegree;
  if (!line.good() || degrees.size() != 2 || !whole(degrees[0], kMost) ||
      !whole(degrees[1], kMost) || !whole(rows, 1e9) || p.size() % 3 != 0 ||
      (p.size() / 3) % static_cast<std::size_t>(rows) != 0) {
    return line.fail();
  }
  const std::size_t n = p.size() / 3;
  b.degree_u = static_cast<std::uint32_t>(degrees[0]);
  b.degree_v = static_cast<std::uint32_t>(degrees[1]);
  b.rows = static_cast<std::uint32_t>(rows);
  const std::size_t columns = n / b.rows;
  if (b.rows <= b.degree_u || columns <= b.degree_v ||
      b.knots_u.size() != b.rows + b.degree_u + 1 || b.knots_v.size() != columns + b.degree_v + 1 ||
      !knots_ok(b.knots_u) || !knots_ok(b.knots_v) || !weights_ok(b.weights, n)) {
    return line.fail();
  }
  for (std::size_t i = 0; i < n; ++i) b.points.push_back({p[3 * i], p[3 * i + 1], p[3 * i + 2]});
  s.kind = SurfaceKind::BSpline;
  s.spline = static_cast<std::uint32_t>(m.spline_surfaces.size());
  m.spline_surfaces.push_back(std::move(b));
}
```
<!-- context:end -->

## Connections
- [[Line]] - `references` [EXTRACTED]
- [[Model_15]] - `references` [EXTRACTED]
- [[Surface_13]] - `references` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[knots_ok()]] - `calls` [EXTRACTED]
- [[read_face()]] - `calls` [EXTRACTED]
- [[weights_ok()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243
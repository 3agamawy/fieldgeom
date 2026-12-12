---
source_file: "tests/curvature_test.cpp"
type: "code"
community: "Community 391"
location: "L167"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_391
---

# turned()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curvature_test.cpp]] · [tests/curvature_test.cpp:167](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curvature_test.cpp:167)

```cpp
// A surface turned about z: the curve (rho[j], z[j]) with weights w[j], a quarter of the way round.
fg::brep::PatchSurface turned(const std::vector<double>& rho, const std::vector<double>& z,
                              const std::vector<double>& w, std::uint32_t degree) {
  fg::brep::Model m;
  fg::brep::BSplineSurface s;
  s.degree_u = 2;
  s.degree_v = degree;
  s.rows = 3;
  for (int i = 0; i < 3; ++i) {
    for (std::size_t j = 0; j < rho.size(); ++j) {
      s.points.push_back({rho[j] * kArcX[i], rho[j] * kArcY[i], z[j]});
      s.weights.push_back(kArcW[i] * w[j]);
    }
  }
  s.knots_u = {0.0, 0.0, 0.0, 1.0, 1.0, 1.0};
  s.knots_v.assign(degree + 1, 0.0);
  s.knots_v.insert(s.knots_v.end(), degree + 1, 1.0);
  m.spline_surfaces.push_back(s);
  fg::brep::Surface surface;
  surface.kind = fg::brep::SurfaceKind::BSpline;
  surface.spline = 0;
  m.surfaces.push_back(surface);
  fg::brep::Face face;
  face.surface = 0;
  m.faces.push_back(face);
  fg::brep::PatchSurface out;
  const char* why = fg::brep::patches_of(m, m.faces[0], out);
  EXPECT_EQ(why, nullptr) << (why == nullptr ? "" : why);
  return out;
}
```
<!-- context:end -->

## Connections
- [[PatchSurface]] - `references` [EXTRACTED]
- [[TEST()_34]] - `calls` [EXTRACTED]
- [[curvature_test.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_80]] - `references` [EXTRACTED]
- [[vector_115]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_391
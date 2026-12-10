---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 175"
location: "L349"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_175
---

# face_cloud()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:349](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:349)

```cpp
// Samples every face of one solid on an n by n grid of its surface's parameters, keeping the
// samples that the slow test puts inside the face, and adds the points of its loops.
inline FaceCloud face_cloud(const brep::Model& m, std::uint32_t solid, const Twin& twin, int n) {
  FaceCloud cloud;
  const int per_edge = 4 * n;
  for (const brep::Shell& shell : m.solids[solid].shells) {
    for (const std::uint32_t fi : shell.faces) {
      const brep::Face& face = m.faces[fi];
      const brep::Surface& s = m.surfaces[face.surface];
      // Where the loops reach, in the surface's parameters.
      double lo_u = 0.0;
      double hi_u = 2 * kPi;
      double lo_v = -kPi / 2;
      double hi_v = kPi / 2;
      if (s.kind == brep::SurfaceKind::Torus) {
        lo_v = 0.0;
        hi_v = 2 * kPi;
      }
      bool edges = false;
      double edge_step = 0.0;
      if (s.kind == brep::SurfaceKind::Plane || s.kind == brep::SurfaceKind::Cylinder ||
          s.kind == brep::SurfaceKind::Cone) {
        const bool plane = s.kind == brep::SurfaceKind::Plane;
        lo_v = 1e300;
        hi_v = -1e300;
        if (plane) {
          lo_u = 1e300;
          hi_u = -1e300;
        }
        for (const brep::Loop& loop : face.loops) {
          for (const Vec3& p : loop_points(m, loop, per_edge)) {
            const Vec3 l = to_local(s.frame, p);
            const double v = plane ? l.y : l.z;
            lo_v = std::min(lo_v, v);
            hi_v = std::max(hi_v, v);
            if (plane) {
              lo_u = std::min(lo_u, l.x);
              hi_u = std::max(hi_u, l.x);
            }
          }
        }
        // A cone face may run to its apex with no vertex or edge there: the loops then go around
        // the apex, and the heights between them miss the tip.
        if (s.kind == brep::SurfaceKind::Cone) {
          const double apex = -s.params[0] / std::tan(s.params[1]);
          if (std::isfinite(apex) &&
              winding(m, face, s.frame.origin + apex * s.frame.z, per_edge) != 0) {
            lo_v = std::min(lo_v, apex);
            hi_v = std::max(hi_v, apex);
          }
        }
      }
      for (const brep::Loop& loop : face.loops) {
        const std::vector<Vec3> pts = loop_points(m, loop, per_edge);
        for (std::size_t i = 0; i < pts.size(); ++i) {
          cloud.points.push_back({pts[i], Vec3{}, fi, true});
          edge_step = std::max(edge_step, norm(pts[(i + 1) % pts.size()] - pts[i]));
          edges = true;
        }
      }
      double cell = 0.0;
      FacePoint last{};
      for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= n; ++j) {
          FacePoint fp =
              surface_point(s, lo_u + (hi_u - lo_u) * i / n, lo_v + (hi_v - lo_v) * j / n);
          fp.face = fi;
          fp.on_edge = false;
          if (i > 0 && j > 0) {
            const FacePoint back = surface_point(s, lo_u + (hi_u - lo_u) * (i - 1) / n,
                                                 lo_v + (hi_v - lo_v) * (j - 1) / n);
            cell = std::max(cell, norm(fp.point - back.point));
          }
          bool keep = false;
          if (s.kind == brep::SurfaceKind::Sphere || s.kind == brep::SurfaceKind::Torus) {
            keep = !edges || on_twin_surface(twin, fp.point, fp.normal);
          } else {
            keep = winding(m, face, fp.point, per_edge) != 0;
          }
          if (keep) {
```
*… 10 more lines: [tests/brep_support.h:347-436](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:347)*
<!-- context:end -->

## Connections
- [[FaceCloud]] - `references` [EXTRACTED]
- [[Model_13]] - `references` [EXTRACTED]
- [[TEST()_34]] - `calls` [INFERRED]
- [[TEST()_11]] - `calls` [INFERRED]
- [[Twin]] - `references` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[load()_2]] - `calls` [INFERRED]
- [[loaded()_1]] - `calls` [INFERRED]
- [[loop_points()]] - `calls` [EXTRACTED]
- [[make_case()]] - `calls` [INFERRED]
- [[on_twin_surface()]] - `calls` [EXTRACTED]
- [[surface_point()]] - `calls` [EXTRACTED]
- [[uint32_t_27]] - `references` [EXTRACTED]
- [[winding()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_175
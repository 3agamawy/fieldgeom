---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 290"
location: "L183"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_290
---

# surface_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:183](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:183)

```cpp
void surface_json(const brep::Model& m, const brep::Face& face, const ToModel& to, JsonWriter& w) {
  w.key("surface").begin_object();
  if (face.surface >= m.surfaces.size()) {
    w.key("kind").text("unknown");
    w.end_object();
    return;
  }
  const brep::Surface& s = m.surfaces[face.surface];
  w.key("kind").text(brep::to_string(s.kind));
  const double r = s.params[0];
  switch (s.kind) {
    case brep::SurfaceKind::Plane:
      w.key("point");
      put(w, to.point(s.frame.origin));
      // Out of the material, as the file turns the face.
      w.key("normal");
      put(w, to.way(face.same_sense ? s.frame.z : -1.0 * s.frame.z));
      break;
    case brep::SurfaceKind::Cylinder:
      axis_json(w, s, to);
      w.key("radius").exact(to.length(r));
      w.key("diameter").exact(to.length(2.0 * r));
      break;
    case brep::SurfaceKind::Cone: {
      axis_json(w, s, to);
      const double a = s.params[1];
      w.key("half_angle").exact(a);
      w.key("half_angle_degrees").exact(a * 180.0 / std::numbers::pi);
      // The radius where the axis starts; it grows by tan(half angle) along the axis.
      w.key("radius_at_axis_point").exact(to.length(r));
      if (std::tan(a) > 0.0) {
        w.key("apex");
        put(w, to.point(s.frame.origin - (r / std::tan(a)) * s.frame.z));
      }
      double lo = 0.0, hi = 0.0;
      cone_ends(m, face, s, lo, hi);
      if (lo <= hi) {
        w.key("radii_at_ends").begin_array(true).exact(to.length(lo)).exact(to.length(hi));
        w.end_array();
      }
      break;
    }
    case brep::SurfaceKind::Sphere:
      w.key("centre");
      put(w, to.point(s.frame.origin));
      w.key("radius").exact(to.length(r));
      w.key("diameter").exact(to.length(2.0 * r));
      break;
    case brep::SurfaceKind::Torus:
      axis_json(w, s, to);
      w.key("major_radius").exact(to.length(r));
      w.key("minor_radius").exact(to.length(s.params[1]));
      break;
    case brep::SurfaceKind::BSpline:
      if (s.spline < m.spline_surfaces.size()) {
        const brep::BSplineSurface& b = m.spline_surfaces[s.spline];
        const std::size_t columns = b.rows > 0 ? b.points.size() / b.rows : 0;
        w.key("degrees").begin_array(true).count(b.degree_u).count(b.degree_v).end_array();
        w.key("counts").begin_array(true).count(b.rows).count(columns).end_array();
        w.key("rational").flag(!b.weights.empty());
      }
      break;
    case brep::SurfaceKind::Revolution:
      axis_json(w, s, to);
      if (s.curve < m.curves.size()) w.key("curve").text(brep::to_string(m.curves[s.curve].kind));
      break;
    case brep::SurfaceKind::Extrusion:
      w.key("direction");
      put(w, to.way(s.frame.z));
      if (s.curve < m.curves.size()) w.key("curve").text(brep::to_string(m.curves[s.curve].kind));
      break;
    case brep::SurfaceKind::Unsupported:
      break;
  }
  w.end_object();
}
```
<!-- context:end -->

## Connections
- [[Face_22]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Model_23]] - `references` [EXTRACTED]
- [[ToModel]] - `references` [EXTRACTED]
- [[axis_json()]] - `calls` [EXTRACTED]
- [[cone_ends()]] - `calls` [EXTRACTED]
- [[design_face_json()]] - `calls` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]
- [[face_json()]] - `calls` [EXTRACTED]
- [[put()_4]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_290
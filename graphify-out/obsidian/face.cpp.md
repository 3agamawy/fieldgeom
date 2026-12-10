---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# face.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/service/face.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp) · 299 lines

Recent commits:

- 2026-12-09 · `8d708072c` · Viewer: a picked face gives the numbers of the file (item 10)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (299 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "face.h"
>
> #include <algorithm>
> #include <cmath>
> #include <limits>
> #include <numbers>
> #include <set>
> #include <vector>
>
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/brep/tessellate.h"
> #include "fieldgeom/compile/program.h"
>
> namespace fg::service {
> namespace {
>
> constexpr double kInf = std::numeric_limits<double>::infinity();
> // How close a polyline keeps to a curve whose length has no formula here, mm.
> constexpr double kChord = 1e-4;
>
> // From the part's own frame to the model's: the inverse of the map that places the solid. A part
> // placed by nothing keeps its numbers bit for bit.
> struct ToModel {
>   bool identity = true;
>   double a[3][3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
>   Vec3 t{};
>   double scale = 1.0;  // a model length is an own length times this
>
>   Vec3 linear(const Vec3& v) const {
>     return {a[0][0] * v.x + a[0][1] * v.y + a[0][2] * v.z,
>             a[1][0] * v.x + a[1][1] * v.y + a[1][2] * v.z,
>             a[2][0] * v.x + a[2][1] * v.y + a[2][2] * v.z};
>   }
>   Vec3 point(const Vec3& p) const { return identity ? p : linear(p) + t; }
>   Vec3 way(const Vec3& v) const {  // a direction, of length 1
>     if (identity) return v;
>     const Vec3 w = linear(v);
>     const double l = norm(w);
>     return l > 0.0 ? w / l : w;
>   }
>   double length(double l) const { return identity ? l : scale * l; }
> };
>
> ToModel to_model(const api::Scene& scene, const eval::PatchId& p) {
>   ToModel out;
>   if (scene.program == nullptr) return out;
>   for (const compile::Leaf& leaf : scene.program->leaves) {
>     if (leaf.kind != compile::LeafKind::FaceSet || leaf.source.v != p.node ||
>         leaf.instance != p.instance) {
>       continue;
>     }
>     if (leaf.place.identity) return out;
>     // own = M world + c, so world = inverse(M) (own - c).
>     double m[3][3];
>     for (int i = 0; i < 3; ++i) {
>       for (int j = 0; j < 3; ++j) m[i][j] = leaf.place.to_local.m[i][j].mid();
>     }
>     const Vec3 c{leaf.place.to_local.c.x.mid(), leaf.place.to_local.c.y.mid(),
>                  leaf.place.to_local.c.z.mid()};
>     const double det = m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) -
>                        m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
>                        m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
>     if (!(std::fabs(det) > 0.0)) return out;
>     for (int i = 0; i < 3; ++i) {
>       for (int j = 0; j < 3; ++j) {
>         // The cofactor of (j, i), over the determinant.
>         const int r0 = (j + 1) % 3, r1 = (j + 2) % 3, c0 = (i + 1) % 3, c1 = (i + 2) % 3;
>         out.a[i][j] = (m[r0][c0] * m[r1][c1] - m[r0][c1] * m[r1][c0]) / det;
>       }
>     }
>     out.identity = false;
>     out.t = -1.0 * out.linear(c);
>     out.scale = leaf.place.stretch.mid();
>     return out;
>   }
>   return out;
> }
>
> void put(JsonWriter& w, const Vec3& v) {
>   w.begin_array(true).exact(v.x).exact(v.y).exact(v.z).end_array();
> }
>
> const brep::Curve* curve_of(const brep::Model& m, const brep::Edge& e) {
>   return e.curve < m.curves.size() ? &m.curves[e.curve] : nullptr;
> }
>
> // The angle an edge on a circle sweeps, radians.
> double sweep(const brep::Model& m, const brep::Edge& e, const brep::Curve& c) {
>   if (e.v0 == e.v1) return 2.0 * std::numbers::pi;
>   const auto angle = [&](const Vec3& p) {
>     const Vec3 d = p - c.frame.origin;
>     return std::atan2(dot(d, c.frame.y), dot(d, c.frame.x));
>   };
>   double d = angle(m.vertices[e.v1].point) - angle(m.vertices[e.v0].point);
>   if (!e.same_sense) d = -d;
>   while (d <= 0.0) d += 2.0 * std::numbers::pi;
>   return d;
> }
>
> void edge_json(const brep::Model& m, const brep::Edge& e, const ToModel& to, JsonWriter& w) {
>   w.begin_object(true);
>   w.key("id").count(e.source.entity_id);
>   const brep::Curve* c = curve_of(m, e);
>   w.key("kind").text(c != nullptr ? brep::to_string(c->kind) : "unknown");
>   const bool ends = e.v0 < m.vertices.size() && e.v1 < m.vertices.size();
>   if (c != nullptr && c->kind == brep::CurveKind::Line && ends) {
>     w.key("length").exact(to.length(norm(m.vertices[e.v1].point - m.vertices[e.v0].point)));
>   } else if (c != nullptr && c->kind == brep::CurveKind::Circle && ends) {
>     const double r = c->params[0];
>     w.key("radius").exact(to.length(r));
>     w.key("diameter").exact(to.length(2.0 * r));
>     w.key("length").exact(to.length(r * sweep(m, e, *c)));
>   } else {
>     if (c != nullptr && c->kind == brep::CurveKind::Ellipse) {
>       w.key("radii").begin_array(true);
>       w.exact(to.length(c->params[0])).exact(to.length(c->params[1]));
>       w.end_array();
>     }
>     // Along a polyline that keeps within kChord of the curve: a little short, never long.
>     std::vector<Vec3> points;
>     if (brep::edge_polyline(m, e, kChord, points)) {
>       double length = 0.0;
>       for (std::size_t i = 1; i < points.size(); ++i) length += norm(points[i] - points[i - 1]);
>       w.key("length").exact(to.length(length));
>       w.key("measured_within").number(kChord);
>     }
>   }
>   w.end_object();
> }
>
> // The radii of a cone face at its two ends: of its circles about the axis, or else where its
> // edges come nearest to the apex and go farthest from it. 0 at an apex that the face holds.
> void cone_ends(const brep::Model& m, const brep::Face& face, const brep::Surface& s, double& lo,
>                double& hi) {
>   lo = kInf;
>   hi = -kInf;
>   const double r0 = s.params[0];
>   const double rise = std::tan(s.params[1]);
>   for (const brep::Loop& loop : face.loops) {
>     if (loop.coedges.empty()) {
>       lo = 0.0;  // the apex is a corner of the face
>       continue;
>     }
>     for (const brep::CoEdge& ce : loop.coedges) {
>       if (ce.edge >= m.edges.size()) continue;
>       const brep::Edge& e = m.edges[ce.edge];
>       const brep::Curve* c = curve_of(m, e);
>       if (c != nullptr && c->kind == brep::CurveKind::Circle &&
>           std::fabs(dot(c->frame.z, s.frame.z)) > 1.0 - 1e-12) {
>         lo = std::min(lo, c->params[0]);
>         hi = std::max(hi, c->params[0]);
>         continue;
>       }
>       std::vector<Vec3> points;
>       if (!brep::edge_polyline(m, e, kChord, points)) continue;
>       for (const Vec3& p : points) {
>         const double r = std::fabs(r0 + dot(p - s.frame.origin, s.frame.z) * rise);
>         lo = std::min(lo, r);
>         hi = std::max(hi, r);
>       }
>     }
>   }
> }
>
> void axis_json(JsonWriter& w, const brep::Surface& s, const ToModel& to) {
>   w.key("axis").begin_object(true);
>   w.key("point");
>   put(w, to.point(s.frame.origin));
>   w.key("direction");
>   put(w, to.way(s.frame.z));
>   w.end_object();
> }
>
> void surface_json(const brep::Model& m, const brep::Face& face, const ToModel& to, JsonWriter& w) {
>   w.key("surface").begin_object();
>   if (face.surface >= m.surfaces.size()) {
>     w.key("kind").text("unknown");
>     w.end_object();
>     return;
>   }
>   const brep::Surface& s = m.surfaces[face.surface];
>   w.key("kind").text(brep::to_string(s.kind));
>   const double r = s.params[0];
>   switch (s.kind) {
>     case brep::SurfaceKind::Plane:
>       w.key("point");
>       put(w, to.point(s.frame.origin));
>       // Out of the material, as the file turns the face.
>       w.key("normal");
>       put(w, to.way(face.same_sense ? s.frame.z : -1.0 * s.frame.z));
>       break;
>     case brep::SurfaceKind::Cylinder:
>       axis_json(w, s, to);
>       w.key("radius").exact(to.length(r));
>       w.key("diameter").exact(to.length(2.0 * r));
>       break;
>     case brep::SurfaceKind::Cone: {
>       axis_json(w, s, to);
>       const double a = s.params[1];
>       w.key("half_angle").exact(a);
>       w.key("half_angle_degrees").exact(a * 180.0 / std::numbers::pi);
>       // The radius where the axis starts; it grows by tan(half angle) along the axis.
>       w.key("radius_at_axis_point").exact(to.length(r));
>       if (std::tan(a) > 0.0) {
>         w.key("apex");
>         put(w, to.point(s.frame.origin - (r / std::tan(a)) * s.frame.z));
>       }
>       double lo = 0.0, hi = 0.0;
>       cone_ends(m, face, s, lo, hi);
>       if (lo <= hi) {
>         w.key("radii_at_ends").begin_array(true).exact(to.length(lo)).exact(to.length(hi));
>         w.end_array();
>       }
>       break;
>     }
>     case brep::SurfaceKind::Sphere:
>       w.key("centre");
>       put(w, to.point(s.frame.origin));
>       w.key("radius").exact(to.length(r));
>       w.key("diameter").exact(to.length(2.0 * r));
>       break;
>     case brep::SurfaceKind::Torus:
>       axis_json(w, s, to);
>       w.key("major_radius").exact(to.length(r));
>       w.key("minor_radius").exact(to.length(s.params[1]));
>       break;
>     case brep::SurfaceKind::BSpline:
>       if (s.spline < m.spline_surfaces.size()) {
>         const brep::BSplineSurface& b = m.spline_surfaces[s.spline];
>         const std::size_t columns = b.rows > 0 ? b.points.size() / b.rows : 0;
>         w.key("degrees").begin_array(true).count(b.degree_u).count(b.degree_v).end_array();
>         w.key("counts").begin_array(true).count(b.rows).count(columns).end_array();
>         w.key("rational").flag(!b.weights.empty());
>       }
>       break;
>     case brep::SurfaceKind::Revolution:
>       axis_json(w, s, to);
>       if (s.curve < m.curves.size()) w.key("curve").text(brep::to_string(m.curves[s.curve].kind));
>       break;
>     case brep::SurfaceKind::Extrusion:
>       w.key("direction");
>       put(w, to.way(s.frame.z));
>       if (s.curve < m.curves.size()) w.key("curve").text(brep::to_string(m.curves[s.curve].kind));
>       break;
>     case brep::SurfaceKind::Unsupported:
>       break;
>   }
>   w.end_object();
> }
>
> }  // namespace
>
> bool face_json(const api::Scene& scene, const eval::PatchId& patch, JsonWriter& w) {
>   const api::PatchInfo info = api::describe(scene, patch);
>   if (!info.known || !info.has_face) return false;
>   const io::Part& part = scene.import.parts[info.part];
>   const brep::Model& m = part.model;
>   const brep::Face& face = m.faces[info.face];
>   const ToModel to = to_model(scene, patch);
>   w.begin_object();
>   w.key("id").count(face.source.entity_id);
>   w.key("name").text(face.name);
>   w.key("part").text(part.name);
>   w.key("path").text(api::path_text(scene, info));
>   w.key("placed").flag(!to.identity);  // its numbers were moved from the part's own frame
>   surface_json(m, face, to, w);
>   std::set<std::uint32_t> mine;
>   w.key("edges").begin_array();
>   for (const brep::Loop& loop : face.loops) {
>     for (const brep::CoEdge& ce : loop.coedges) {
>       if (ce.edge >= m.edges.size() || !mine.insert(ce.edge).second) continue;
>       edge_json(m, m.edges[ce.edge], to, w);
>     }
>   }
>   w.end_array();
>   // The faces that share an edge with it, in the order of the file.
>   w.key("neighbours").begin_array();
>   for (std::size_t f = 0; f < m.faces.size(); ++f) {
>     if (f == info.face) continue;
>     bool shares = false;
>     for (const brep::Loop& loop : m.faces[f].loops) {
>       for (const brep::CoEdge& ce : loop.coedges) shares = shares || mine.contains(ce.edge);
>     }
>     if (!shares) continue;
>     const brep::Face& other = m.faces[f];
>     w.begin_object(true);
>     w.key("id").count(other.source.entity_id);
>     w.key("surface").text(other.surface < m.surfaces.size()
>                               ? brep::to_string(m.surfaces[other.surface].kind)
>                               : "unknown");
>     w.end_object();
>   }
>   w.end_array();
>   w.end_object();
>   return true;
> }
>
> }  // namespace fg::service
> ```
<!-- context:end -->

## Connections
- [[Model_10]] - `imports` [EXTRACTED]
- [[Numbers_2]] - `imports` [EXTRACTED]
- [[ToModel]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[axis_json()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cone_ends()]] - `contains` [EXTRACTED]
- [[curve_of()]] - `contains` [EXTRACTED]
- [[edge_json()]] - `contains` [EXTRACTED]
- [[face.h]] - `imports` [EXTRACTED]
- [[face_json()]] - `contains` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[put()_2]] - `contains` [EXTRACTED]
- [[set_9]] - `imports` [EXTRACTED]
- [[surface_json()]] - `contains` [EXTRACTED]
- [[sweep()]] - `contains` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[to_model()]] - `contains` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
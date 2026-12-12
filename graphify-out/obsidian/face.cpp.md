---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# face.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/service/face.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp) · 488 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-09 · `8d708072c` · Viewer: a picked face gives the numbers of the file (item 10)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (488 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "face.h"
>
> #include <algorithm>
> #include <cmath>
> #include <limits>
> #include <map>
> #include <numbers>
> #include <set>
> #include <span>
> #include <string_view>
> #include <utility>
> #include <variant>
> #include <vector>
>
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/brep/tessellate.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/graph/feature.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/prim/primitive.h"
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
>     if (leaf.kind != compile::LeafKind::FaceSet || leaf.source.v != p.node() ||
>         leaf.instance != p.instance()) {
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
> // What each number of a basic shape is, in the order a shape file lists them. A plane has no
> // sizes: its surface says all there is.
> std::span<const std::string_view> size_names(graph::Kind kind) {
>   static constexpr std::string_view kSphere[] = {"diameter"};
>   static constexpr std::string_view kBox[] = {"length along x", "length along y", "length along z"};
>   static constexpr std::string_view kCylinder[] = {"diameter", "height"};
>   static constexpr std::string_view kCapsule[] = {"diameter", "length between its two centres"};
>   static constexpr std::string_view kCone[] = {"diameter at the bottom", "diameter at the top",
>                                                "height"};
>   static constexpr std::string_view kTorus[] = {"ring diameter", "tube diameter"};
>   switch (kind) {
>     case graph::Kind::Sphere:
>       return kSphere;
>     case graph::Kind::Box:
>       return kBox;
>     case graph::Kind::Cylinder:
>       return kCylinder;
>     case graph::Kind::Capsule:
>       return kCapsule;
>     case graph::Kind::Cone:
>       return kCone;
>     case graph::Kind::Torus:
>       return kTorus;
>     default:
>       return {};
>   }
> }
>
> bool basic(graph::Kind kind) {
>   return static_cast<int>(kind) <= static_cast<int>(graph::Kind::Torus);
> }
>
> std::string_view side_name(const graph::Node* node, std::uint32_t face) {
>   if (node == nullptr || !basic(node->kind)) return "";
>   return prim::face_name(static_cast<prim::Shape>(node->kind), face);
> }
>
> // The sizes of the shape as the design states them, each with the parameter that holds it.
> void sizes_json(const api::Scene& scene, const graph::Node& node, JsonWriter& w) {
>   w.key("shape").begin_object();
>   w.key("kind").text(graph::kind_name(node.kind));
>   w.key("sizes").begin_array();
>   const std::span<const std::string_view> names = size_names(node.kind);
>   for (std::size_t i = 0; i < names.size() && i < node.args.size(); ++i) {
>     w.begin_object(true);
>     w.key("what").text(names[i]);
>     if (const graph::ParamId* id = std::get_if<graph::ParamId>(&node.args[i])) {
>       const graph::Param* p = scene.graph.find_param(*id);
>       if (p != nullptr) {
>         w.key("value").exact(p->value);
>         w.key("param").text(p->name);
>       }
>     } else {
>       w.key("value").exact(std::get<double>(node.args[i]));
>     }
>     w.end_object();
>   }
>   w.end_array();
>   // A scale above the shape: a length of the model is a stated length times this.
>   if (scene.program != nullptr) {
>     for (const compile::Leaf& leaf : scene.program->leaves) {
>       if (leaf.source.v != node.id.v) continue;
>       const double scale = leaf.place.stretch.mid();
>       if (scale != 1.0) w.key("scale").exact(scale);
>       break;
>     }
>   }
>   w.end_object();
> }
>
> // The feature that names this face, when one does.
> void feature_json(const api::Scene& scene, const eval::PatchId& patch, JsonWriter& w) {
>   for (const graph::Feature& f : scene.features.list) {
>     for (const graph::FaceName& n : f.faces) {
>       if (n.origin.node.v != patch.node() || n.origin.face != patch.face()) continue;
>       w.key("feature").begin_object(true);
>       w.key("name").text(f.name);
>       w.key("kind").text(f.kind);
>       w.key("role").text(n.role);
>       w.key("number").count(n.number);
>       w.key("note").text(f.note);
>       w.end_object();
>       return;
>     }
>   }
> }
>
> }  // namespace
>
> bool design_face_json(const api::Scene& scene, const eval::PatchId& patch, JsonWriter& w) {
>   if (patch.role() != SurfaceRole::PrimitiveFace) return false;
>   graph::NodeId id;
>   id.v = static_cast<decltype(id.v)>(patch.node());
>   const graph::Node* node = scene.graph.find(id);
>   if (node == nullptr || !basic(node->kind)) return false;
>   w.begin_object();
>   w.key("node").count(node->id.v);
>   w.key("kind").text(graph::kind_name(node->kind));
>   w.key("name").text(node->name);
>   w.key("face").count(patch.face());
>   w.key("side").text(side_name(node, patch.face()));
>   w.key("placed").flag(false);  // the numbers below are in the model's frame as they stand
>   w.key("provenance");
>   api::patch_json(patch, w);
>   sizes_json(scene, *node, w);
>   feature_json(scene, patch, w);
>
>   // The face as it is on the finished part, from the faces that were worked out for the design
>   // (fieldgeom/boundary/table.h). A design that has none (one with an offset) gives its sizes only.
>   const std::shared_ptr<const compile::Program> made =
>       scene.faces != nullptr ? scene.faces->get() : nullptr;
>   const std::shared_ptr<const brep::Model> model =
>       scene.faces != nullptr ? scene.faces->model() : nullptr;
>   const std::vector<compile::FaceFrom>* from = nullptr;
>   if (made != nullptr && model != nullptr) {
>     for (const compile::Leaf& leaf : made->leaves) {
>       if (leaf.from != nullptr && leaf.from->size() == model->faces.size()) from = leaf.from.get();
>     }
>   }
>   const auto is_mine = [&](const compile::FaceFrom& o) {
>     return o.source.v == patch.node() && o.face == patch.face() && o.instance == patch.instance();
>   };
>   std::vector<std::uint32_t> mine;
>   if (from != nullptr) {
>     for (std::uint32_t f = 0; f < from->size(); ++f) {
>       if (is_mine((*from)[f])) mine.push_back(f);
>     }
>   }
>   if (mine.empty()) {
>     w.end_object();
>     return true;
>   }
>   const brep::Model& m = *model;
>   const ToModel to;
>   surface_json(m, m.faces[mine.front()], to, w);
>   // An edge that two pieces of this face share lies inside the face: it is no edge of the part.
>   std::map<std::uint32_t, int> uses;
>   for (const std::uint32_t f : mine) {
>     for (const brep::Loop& loop : m.faces[f].loops) {
>       for (const brep::CoEdge& ce : loop.coedges) {
>         if (ce.edge < m.edges.size()) ++uses[ce.edge];
>       }
>     }
>   }
>   const auto borders = [&](std::uint32_t edge) {
>     const auto found = uses.find(edge);
>     return found != uses.end() && found->second == 1;
>   };
>   w.key("edges").begin_array();
>   for (const auto& [edge, count] : uses) {
>     if (count == 1) edge_json(m, m.edges[edge], to, w);
>   }
>   w.end_array();
>   // The faces of other shapes that share an edge with it, each once.
>   std::set<std::pair<std::uint64_t, std::uint32_t>> seen;
>   w.key("neighbours").begin_array();
>   for (std::uint32_t f = 0; f < m.faces.size(); ++f) {
>     const compile::FaceFrom& o = (*from)[f];
>     if (is_mine(o)) continue;
>     bool shares = false;
>     for (const brep::Loop& loop : m.faces[f].loops) {
>       for (const brep::CoEdge& ce : loop.coedges) shares = shares || borders(ce.edge);
>     }
>     if (!shares || !seen.insert({o.source.v, o.face}).second) continue;
>     const graph::Node* other = scene.graph.find(o.source);
>     const brep::Face& face = m.faces[f];
>     w.begin_object(true);
>     w.key("node").count(o.source.v);
>     w.key("name").text(other != nullptr ? other->name : "");
>     w.key("kind").text(other != nullptr ? graph::kind_name(other->kind) : "unknown");
>     w.key("side").text(side_name(other, o.face));
>     w.key("surface").text(face.surface < m.surfaces.size()
>                               ? brep::to_string(m.surfaces[face.surface].kind)
>                               : "unknown");
>     w.end_object();
>   }
>   w.end_array();
>   w.end_object();
>   return true;
> }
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
>   w.key("provenance");
>   api::patch_json(patch, w);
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
- [[Model_16]] - `imports` [EXTRACTED]
- [[Numbers_2]] - `imports` [EXTRACTED]
- [[ToModel]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[axis_json()]] - `contains` [EXTRACTED]
- [[basic()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cone_ends()]] - `contains` [EXTRACTED]
- [[curve_of()]] - `contains` [EXTRACTED]
- [[design_face_json()]] - `contains` [EXTRACTED]
- [[edge_json()]] - `contains` [EXTRACTED]
- [[face.h]] - `imports` [EXTRACTED]
- [[face_json()]] - `contains` [EXTRACTED]
- [[feature.h]] - `imports` [EXTRACTED]
- [[feature_json()]] - `contains` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[map_20]] - `imports` [EXTRACTED]
- [[primitive.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[put()_4]] - `contains` [EXTRACTED]
- [[set_12]] - `imports` [EXTRACTED]
- [[side_name()]] - `contains` [EXTRACTED]
- [[size_names()]] - `contains` [EXTRACTED]
- [[sizes_json()]] - `contains` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[string_view_44]] - `imports` [EXTRACTED]
- [[surface_json()]] - `contains` [EXTRACTED]
- [[sweep()]] - `contains` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[to_model()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[variant]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
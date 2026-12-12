---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# brep/fingerprint.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/fingerprint.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp) · 493 lines

Recent commits:

- 2026-12-09 · `9511bdf3d` · The fingerprint covers freeform faces (viewer fixes, item 6)
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-07 · `70e0d8966` · The fingerprint of a design: one formula straight from the graph, and a code
- 2026-12-07 · `eefd9f548` · The fingerprint of a part: its field equation and a code

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The own frame of a part and its code. The text of the equation is in fingerprint_text.cpp.
```

> [!abstract]- Full source (493 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The own frame of a part and its code. The text of the equation is in fingerprint_text.cpp.
> #include "fieldgeom/brep/fingerprint.h"
>
> #include <algorithm>
> #include <array>
> #include <cmath>
> #include <vector>
>
> #include "fieldgeom/core/own_frame.h"
> #include "fingerprint_text.h"
>
> namespace fg::brep {
> namespace {
>
> constexpr double kStep = kFingerprintStep;
> using Numbers = std::vector<std::int64_t>;
>
> // Edges that one face uses twice. Where such a seam lies says nothing about the shape.
> std::vector<char> seams_of(const Model& m) {
>   std::vector<char> seam(m.edges.size(), 0);
>   std::vector<std::size_t> last(m.edges.size(), 0);
>   for (std::size_t i = 0; i < m.faces.size(); ++i) {
>     for (const Loop& l : m.faces[i].loops) {
>       for (const CoEdge& c : l.coedges) {
>         if (c.edge >= m.edges.size()) continue;
>         seam[c.edge] = last[c.edge] == i + 1 ? 1 : seam[c.edge];
>         last[c.edge] = i + 1;
>       }
>     }
>   }
>   return seam;
> }
>
> // 1, or -1 for a direction that points to the lower half of space.
> double upper_half(Vec3 d) {
>   const double first = std::fabs(d.x) > 1e-4 ? d.x : (std::fabs(d.y) > 1e-4 ? d.y : d.z);
>   return first < 0.0 ? -1.0 : 1.0;
> }
>
> // The faces of one solid as whole numbers of steps, seen from a frame.
> class Counter {
>  public:
>   Counter(const Model& model, const std::vector<char>& seam, double reach)
>       : m_(model), seam_(seam), reach_(reach) {}
>
>   // All that says where a face is, the same whatever way it was written.
>   void face(const Face& f, const Frame3& frame, Numbers& out) {
>     frame_ = &frame;
>     to_ = &out;
>     out.clear();
>     if (f.surface < m_.surfaces.size()) {
>       surface(m_.surfaces[f.surface], f.same_sense ? 1.0 : -1.0);
>     } else {
>       put(-1);
>     }
>     std::size_t count = 0;
>     for (const Loop& loop : f.loops) {
>       for (const CoEdge& c : loop.coedges) {
>         if (c.edge >= m_.edges.size() || seam_[c.edge] != 0) continue;
>         if (count == edges_.size()) edges_.emplace_back();
>         to_ = &edges_[count++];
>         to_->clear();
>         edge(m_.edges[c.edge], c.reversed);
>       }
>     }
>     std::sort(edges_.begin(), edges_.begin() + static_cast<std::ptrdiff_t>(count));
>     for (std::size_t i = 0; i < count; ++i) {
>       out.push_back(static_cast<std::int64_t>(edges_[i].size()));
>       out.insert(out.end(), edges_[i].begin(), edges_[i].end());
>     }
>   }
>
>  private:
>   void put(std::int64_t v) { to_->push_back(v); }
>   void length(double v) { put(std::llround(std::clamp(v / kStep, -9e18, 9e18))); }
>   void vector(Vec3 v) {
>     length(v.x);
>     length(v.y);
>     length(v.z);
>   }
>   void point(Vec3 p) { vector(to_local(*frame_, p)); }
>   Vec3 turned(Vec3 d) const { return {dot(d, frame_->x), dot(d, frame_->y), dot(d, frame_->z)}; }
>   // A direction counts by how far it reaches at the far end of the part.
>   void direction(Vec3 d) { vector(reach_ * turned(d)); }
>   // One without a front and a back, with a weight.
>   void two_way(Vec3 d, double weight) {
>     d = turned(d);
>     vector((weight * upper_half(d)) * d);
>   }
>
>   void surface(const Surface& s, double sense) {
>     const Frame3& f = s.frame;
>     put(static_cast<std::int64_t>(s.kind));
>     if (!is_exact(s.kind) && !is_freeform(m_, s)) return;
>     if (s.kind == SurfaceKind::Plane) {
>       direction(sense * f.z);
>       length(sense * dot(f.origin - frame_->origin, f.z));
>       return;
>     }
>     if (s.kind == SurfaceKind::BSpline) {
>       put(sense > 0.0 ? 1 : 0);
>       const BSplineSurface& b = m_.spline_surfaces[s.spline];
>       put(b.degree_u);
>       put(b.degree_v);
>       put(b.rows);
>       put(static_cast<std::int64_t>(b.points.size()));
>       for (const Vec3& p : b.points) point(p);
>       weights(b.weights, true);
>       knots(b.knots_u, true);
>       knots(b.knots_v, true);
>       return;
>     }
>     if (s.kind == SurfaceKind::Revolution || s.kind == SurfaceKind::Extrusion) {
>       // Turning z round turns the normal round, and so does the sense of the face.
>       direction(sense * f.z);
>       const Curve& c = m_.curves[s.curve];
>       const auto across = [&](Vec3 v) { return v - dot(v, f.z) * f.z; };
>       // The curve is counted in a frame that goes with it where the sweep does not see it: round
>       // the axis of a revolution, along the way of an extrusion.
>       Frame3 with = *frame_;
>       if (s.kind == SurfaceKind::Revolution) {
>         with.origin = f.origin + dot(frame_->origin - f.origin, f.z) * f.z;
>         point(with.origin);
>         std::vector<Vec3> tries = {middle_of(c, with.origin) - with.origin, c.frame.x, c.frame.y};
>         if (!is_conic(c.kind) && has_data(m_, c)) {
>           for (const Vec3& q : m_.splines[c.spline].points) tries.push_back(q - with.origin);
>         }
>         Vec3 out = any_perpendicular(f.z);
>         for (const Vec3& t : tries) {
>           if (norm(across(t)) > 1e-9 * reach_) {
>             out = across(t) / norm(across(t));
>             break;
>           }
>         }
>         with = Frame3{with.origin, out, cross(f.z, out), f.z};
>       } else {
>         with.origin = with.origin + dot(middle_of(c, with.origin) - with.origin, f.z) * f.z;
>       }
>       const Frame3* own = frame_;
>       frame_ = &with;
>       swept(c);
>       frame_ = own;
>       return;
>     }
>     put(sense > 0.0 ? 1 : 0);
>     if (s.kind == SurfaceKind::Sphere) {
>       point(f.origin);
>       length(s.params[0]);
>       return;
>     }
>     if (s.kind == SurfaceKind::Torus) {
>       two_way(f.z, reach_);
>       point(f.origin);
>       length(s.params[0]);
>       length(s.params[1]);
>       return;
>     }
>     // The file may name any point of an axis. This is the one nearest to the part's own origin.
>     const double along = dot(frame_->origin - f.origin, f.z);
>     point(f.origin + along * f.z);
>     if (s.kind == SurfaceKind::Cylinder) {
>       two_way(f.z, reach_);
>       length(s.params[0]);
>     } else {  // a cone grows along z
>       direction(f.z);
>       length(s.params[0] + along * std::tan(s.params[1]));
>       length(reach_ * std::tan(s.params[1]));
>     }
>   }
>
>   // As the loop runs it.
>   void edge(const Edge& e, bool reversed) {
>     const Curve none;
>     const Curve& c = e.curve < m_.curves.size() ? m_.curves[e.curve] : none;
>     const bool up = e.same_sense != reversed;
>     put(static_cast<std::int64_t>(c.kind));
>     if (e.v0 != e.v1 && e.v0 < m_.vertices.size() && e.v1 < m_.vertices.size()) {
>       point(m_.vertices[reversed ? e.v1 : e.v0].point);
>       point(m_.vertices[reversed ? e.v0 : e.v1].point);
>     }
>     if (c.kind == CurveKind::Line) return;
>     curve(c, up);
>   }
>
>   // A point that says where a curve is: on a line the one nearest to `near`, the middle of a
>   // conic, the mean of the points of a B-spline curve.
>   Vec3 middle_of(const Curve& c, Vec3 near) const {
>     if (c.kind == CurveKind::Line) {
>       const Vec3 x = c.frame.x / norm(c.frame.x);
>       return c.frame.origin + dot(near - c.frame.origin, x) * x;
>     }
>     if (is_conic(c.kind) || !has_data(m_, c) || m_.splines[c.spline].points.empty()) {
>       return c.frame.origin;
>     }
>     const std::vector<Vec3>& p = m_.splines[c.spline].points;
>     Vec3 sum{};
>     for (const Vec3& q : p) sum = sum + q;
>     return sum / static_cast<double>(p.size());
>   }
>
>   // The curve a surface of revolution or extrusion sweeps, as it runs.
>   void swept(const Curve& c) {
>     put(static_cast<std::int64_t>(c.kind));
>     if (c.kind == CurveKind::Line) {
>       // The file may name any point of the line. This is the one nearest to the part's own origin.
>       const Vec3 x = c.frame.x / norm(c.frame.x);
>       point(c.frame.origin + dot(frame_->origin - c.frame.origin, x) * x);
>       direction(x);
>       return;
>     }
>     curve(c, true);
>   }
>
>   // A conic or a B-spline curve, run upwards or downwards. A line is said by its ends.
>   void curve(const Curve& c, bool up) {
>     if (is_conic(c.kind)) {
>       point(c.frame.origin);
>       direction((up ? 1.0 : -1.0) * c.frame.z);
>       length(c.params[0]);
>       if (c.kind == CurveKind::Ellipse) {
>         length(c.params[1]);
>         two_way(c.frame.x, c.params[0] - c.params[1]);  // a circle has no long axis
>       } else if (c.kind != CurveKind::Circle) {
>         length(c.params[1]);
>         direction(c.frame.x);
>       }
>     } else if (has_data(m_, c)) {
>       const BSplineCurve& b = m_.splines[c.spline];
>       const std::size_t n = b.points.size();
>       put(b.degree);
>       for (std::size_t i = 0; i < n; ++i) point(b.points[up ? i : n - 1 - i]);
>       weights(b.weights, up);
>       knots(b.knots, up);
>     }
>   }
>
>   // Weights by their share of the largest: all of them times one number give the same shape.
>   void weights(const std::vector<double>& w, bool up) {
>     if (w.empty()) return;
>     const std::size_t n = w.size();
>     const double most = *std::max_element(w.begin(), w.end());
>     for (std::size_t i = 0; i < n; ++i) length(reach_ * w[up ? i : n - 1 - i] / most);
>   }
>   // Knots by where they lie from the first to the last: the same shape in another parameter.
>   void knots(const std::vector<double>& t, bool up) {
>     const std::size_t k = t.size();
>     if (k == 0) return;
>     const double lo = t.front();
>     const double hi = t.back();
>     for (std::size_t i = 0; i < k; ++i) {
>       length(reach_ * (up ? t[i] - lo : hi - t[k - 1 - i]) / (hi - lo));
>     }
>   }
>
>   const Model& m_;
>   const std::vector<char>& seam_;
>   double reach_;
>   const Frame3* frame_ = nullptr;
>   Numbers* to_ = nullptr;
>   std::vector<Numbers> edges_;
> };
>
> OwnVectors pointers_of(const Model& m, const std::vector<char>& seam) {
>   OwnVectors o;
>   std::vector<Vec3> points;
>   double radius = 0.0;
>   std::vector<char> edge_seen(m.edges.size(), 0);
>   std::vector<char> vertex_seen(m.vertices.size(), 0);
>   const auto add_edge = [&](const Edge& e) {
>     if (e.v0 != e.v1) {
>       for (const std::uint32_t v : {e.v0, e.v1}) {
>         if (v >= m.vertices.size() || vertex_seen[v] != 0) continue;
>         vertex_seen[v] = 1;
>         points.push_back(m.vertices[v].point);
>       }
>       return;
>     }
>     if (e.curve >= m.curves.size() || !has_data(m, m.curves[e.curve])) return;
>     const Curve& k = m.curves[e.curve];
>     if (is_conic(k.kind)) {
>       points.push_back(k.frame.origin);
>       radius = std::max(radius, k.params[0]);
>       return;
>     }
>     const std::vector<Vec3>& p = m.splines[k.spline].points;
>     Vec3 sum{};
>     for (const Vec3& q : p) sum = sum + q;
>     points.push_back(sum / static_cast<double>(p.size()));
>     for (const Vec3& q : p) radius = std::max(radius, norm(q - points.back()));
>   };
>   for (const Face& f : m.faces) {
>     if (f.surface < m.surfaces.size()) {
>       const Surface& s = m.surfaces[f.surface];
>       switch (s.kind) {
>         case SurfaceKind::Plane:
>           o.pointers.push_back({1, (f.same_sense ? 1.0 : -1.0) * s.frame.z});
>           break;
>         case SurfaceKind::Cone:
>           o.pointers.push_back({2, s.frame.z});
>           break;
>         case SurfaceKind::Cylinder:
>         case SurfaceKind::Torus:
>           o.pointers.push_back({3, s.frame.z});
>           o.pointers.push_back({3, -s.frame.z});
>           radius = std::max(radius, s.params[0] + s.params[1]);
>           break;
>         case SurfaceKind::Sphere:
>           radius = std::max(radius, s.params[0]);
>           break;
>         case SurfaceKind::Revolution:
>         case SurfaceKind::Extrusion:
>           if (is_freeform(m, s)) {
>             const int tag = s.kind == SurfaceKind::Revolution ? 4 : 5;
>             o.pointers.push_back({tag, (f.same_sense ? 1.0 : -1.0) * s.frame.z});
>           }
>           break;
>         case SurfaceKind::BSpline:
>           if (is_freeform(m, s) && !m.spline_surfaces[s.spline].points.empty()) {
>             const std::vector<Vec3>& p = m.spline_surfaces[s.spline].points;
>             Vec3 sum{};
>             for (const Vec3& q : p) sum = sum + q;
>             points.push_back(sum / static_cast<double>(p.size()));
>             for (const Vec3& q : p) radius = std::max(radius, norm(q - points.back()));
>           }
>           break;
>         default:
>           break;
>       }
>       if (s.kind == SurfaceKind::Sphere || s.kind == SurfaceKind::Torus) {
>         points.push_back(s.frame.origin);
>       }
>       // Only what moves with the shape: the frame of a B-spline surface is no part of it, and
>       // a swept surface has only its z.
>       if (s.kind == SurfaceKind::Revolution || s.kind == SurfaceKind::Extrusion) {
>         o.spare.push_back(s.frame.z);
>       } else if (s.kind != SurfaceKind::BSpline) {
>         for (const Vec3 v : {s.frame.z, s.frame.x, s.frame.y}) o.spare.push_back(v);
>       }
>     }
>     for (const Loop& l : f.loops) {
>       for (const CoEdge& c : l.coedges) {
>         if (c.edge >= m.edges.size() || edge_seen[c.edge] != 0 || seam[c.edge] != 0) continue;
>         edge_seen[c.edge] = 1;
>         add_edge(m.edges[c.edge]);
>       }
>     }
>   }
>   set_origin(o, points, radius);
>   return o;
> }
>
> // The numbers of all faces as a frame sees them. The order of the faces does not matter.
> std::uint64_t seen_from(const Model& m, Counter& counter, const Frame3& frame) {
>   Numbers numbers;
>   std::uint64_t all = 0;
>   for (const Face& face : m.faces) {
>     counter.face(face, frame, numbers);
>     std::uint64_t h = 1;
>     for (const std::int64_t v : numbers) h = mixed(h, static_cast<std::uint64_t>(v));
>     all += mixed(h, 2);
>   }
>   return all;
> }
>
> std::string code_of(const Model& m, Counter& counter, const Frame3& frame, bool complete) {
>   std::vector<Numbers> faces(m.faces.size());
>   for (std::size_t i = 0; i < faces.size(); ++i) counter.face(m.faces[i], frame, faces[i]);
>   std::sort(faces.begin(), faces.end());
>   Numbers all;
>   for (const Numbers& f : faces) {
>     all.push_back(static_cast<std::int64_t>(f.size()));
>     all.insert(all.end(), f.begin(), f.end());
>   }
>   return fingerprint_code(complete ? "FG1" : "FG1-PART", all);
> }
>
> }  // namespace
>
> bool has_data(const Model& m, const Curve& c) {
>   return is_conic(c.kind) || (c.kind == CurveKind::BSpline && c.spline < m.splines.size());
> }
>
> Model in_frame(const Model& model, std::uint32_t solid, const Frame3& frame) {
>   Model o;
>   const auto turned = [&](Vec3 d) {
>     return Vec3{dot(d, frame.x), dot(d, frame.y), dot(d, frame.z)};
>   };
>   const auto moved = [&](const Frame3& f) {
>     return Frame3{to_local(frame, f.origin), turned(f.x), turned(f.y), turned(f.z)};
>   };
>   // Copies an element when it is met for the first time. `where` says where each one went.
>   const auto take = [](std::vector<std::uint32_t>& where, std::uint32_t i, const auto& from,
>                        auto& to) {
>     if (where.empty()) where.assign(from.size(), kNoIndex);
>     if (i >= from.size() || where[i] != kNoIndex) return false;
>     where[i] = static_cast<std::uint32_t>(to.size());
>     to.push_back(from[i]);
>     return true;
>   };
>   const auto now = [](const std::vector<std::uint32_t>& where, std::uint32_t i) {
>     return i < where.size() ? where[i] : kNoIndex;
>   };
>   std::vector<std::uint32_t> vertices;
>   std::vector<std::uint32_t> edges;
>   std::vector<std::uint32_t> curves;
>   std::vector<std::uint32_t> splines;
>   std::vector<std::uint32_t> spline_surfaces;
>   const auto vertex = [&](std::uint32_t i) {
>     if (take(vertices, i, model.vertices, o.vertices)) {
>       o.vertices.back().point = to_local(frame, o.vertices.back().point);
>     }
>     return now(vertices, i);
>   };
>   const auto curve = [&](std::uint32_t i) {
>     if (take(curves, i, model.curves, o.curves)) {
>       Curve& k = o.curves.back();
>       k.frame = moved(k.frame);
>       if (take(splines, k.spline, model.splines, o.splines)) {
>         for (Vec3& p : o.splines.back().points) p = to_local(frame, p);
>       }
>       k.spline = now(splines, k.spline);
>     }
>     return now(curves, i);
>   };
>   const auto edge = [&](std::uint32_t i) {
>     if (take(edges, i, model.edges, o.edges)) {
>       Edge& e = o.edges.back();
>       e.v0 = vertex(e.v0);
>       e.v1 = vertex(e.v1);
>       e.curve = curve(e.curve);
>     }
>     return now(edges, i);
>   };
>   Solid s = model.solids[solid];
>   for (Shell& shell : s.shells) {
>     for (std::uint32_t& index : shell.faces) {
>       Face f = model.faces[index];
>       if (f.surface < model.surfaces.size()) {
>         Surface t = model.surfaces[f.surface];
>         t.frame = moved(t.frame);
>         t.boxed = false;  // the box does not turn with the part
>         if (t.kind == SurfaceKind::BSpline) {
>           if (take(spline_surfaces, t.spline, model.spline_surfaces, o.spline_surfaces)) {
>             for (Vec3& p : o.spline_surfaces.back().points) p = to_local(frame, p);
>           }
>           t.spline = now(spline_surfaces, t.spline);
>         } else if (t.kind == SurfaceKind::Revolution || t.kind == SurfaceKind::Extrusion) {
>           t.curve = curve(t.curve);
>         }
>         f.surface = static_cast<std::uint32_t>(o.surfaces.size());
>         o.surfaces.push_back(t);
>       }
>       for (Loop& l : f.loops) {
>         if (l.coedges.empty()) l.vertex = vertex(l.vertex);
>         for (CoEdge& c : l.coedges) c.edge = edge(c.edge);
>       }
>       index = static_cast<std::uint32_t>(o.faces.size());
>       o.faces.push_back(std::move(f));
>     }
>   }
>   o.solids.push_back(std::move(s));
>   return o;
> }
>
> Fingerprint fingerprint(const Model& model, std::uint32_t solid) {
>   Fingerprint out;
>   const Model alone = in_frame(model, solid, Frame3{});
>   std::size_t dark = 0;
>   for (const Face& f : alone.faces) {
>     dark += is_exact(alone, f) ? 0 : 1;  // exact or freeform, with every edge
>   }
>   if (dark != 0) {
>     out.missing = std::to_string(dark) + " of " + std::to_string(alone.faces.size()) +
>                   " faces have no equation yet";
>   }
>   bool closed = !alone.faces.empty();
>   for (const Shell& s : alone.solids[0].shells) closed = closed && s.closed;
>   if (!closed) {
>     out.missing += dark != 0 ? ", and the solid is not closed" : "the solid is not closed";
>   }
>   out.complete = out.missing.empty();
>   const std::vector<char> seam = seams_of(alone);
>   const OwnVectors own = pointers_of(alone, seam);
>   Counter counter(alone, seam, own.reach);
>   out.frame = own_frame(own, [&](const Frame3& f) { return seen_from(alone, counter, f); });
>   out.code = code_of(alone, counter, out.frame, out.complete);
>   out.equation = equation_text(in_frame(alone, 0, out.frame), out);
>   return out;
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[Array_14]] - `imports` [EXTRACTED]
- [[Counter]] - `contains` [EXTRACTED]
- [[Fingerprint_3]] - `imports` [EXTRACTED]
- [[Numbers_3]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[code_of()_1]] - `contains` [EXTRACTED]
- [[fingerprint()_2]] - `contains` [EXTRACTED]
- [[fingerprint_text.h]] - `imports` [EXTRACTED]
- [[has_data()]] - `contains` [EXTRACTED]
- [[in_frame()]] - `contains` [EXTRACTED]
- [[own_frame.h]] - `imports` [EXTRACTED]
- [[pointers_of()]] - `contains` [EXTRACTED]
- [[seams_of()]] - `contains` [EXTRACTED]
- [[seen_from()]] - `contains` [EXTRACTED]
- [[upper_half()]] - `contains` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
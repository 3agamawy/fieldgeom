---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 145"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# brep/fingerprint.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/fingerprint.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp) · 482 lines

Recent commits:

- 2026-12-07 · `eefd9f54` · The fingerprint of a part: its field equation and a code

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The own frame of a part and its code. The text of the equation is in fingerprint_text.cpp.
```

> [!abstract]- Full source (482 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The own frame of a part and its code. The text of the equation is in fingerprint_text.cpp.
> #include "fieldgeom/brep/fingerprint.h"
>
> #include <algorithm>
> #include <array>
> #include <cmath>
> #include <map>
> #include <vector>
>
> #include "fieldgeom/core/sha256.h"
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
>     if (!is_exact(s.kind)) return;
>     if (s.kind == SurfaceKind::Plane) {
>       direction(sense * f.z);
>       length(sense * dot(f.origin - frame_->origin, f.z));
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
>       if (!b.weights.empty()) {
>         const double most = *std::max_element(b.weights.begin(), b.weights.end());
>         for (std::size_t i = 0; i < n; ++i) {
>           length(reach_ * b.weights[up ? i : n - 1 - i] / most);
>         }
>       }
>       const std::size_t k = b.knots.size();
>       const double lo = b.knots.front();
>       const double hi = b.knots.back();
>       for (std::size_t i = 0; i < k; ++i) {
>         length(reach_ * (up ? b.knots[i] - lo : hi - b.knots[k - 1 - i]) / (hi - lo));
>       }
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
> // A vector that moves with the part.
> struct Pointer {
>   int tag;  // what it comes from
>   Vec3 v;
> };
>
> struct Own {
>   Vec3 origin;
>   double reach = 1.0;             // how far the part goes from there, about
>   std::vector<Pointer> pointers;  // from what belongs to the shape
>   std::vector<Vec3> spare;        // from how the file describes it: unit vectors
> };
>
> Own pointers_of(const Model& m, const std::vector<char>& seam) {
>   Own o;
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
>         default:
>           break;
>       }
>       if (s.kind == SurfaceKind::Sphere || s.kind == SurfaceKind::Torus) {
>         points.push_back(s.frame.origin);
>       }
>       for (const Vec3 v : {s.frame.z, s.frame.x, s.frame.y}) o.spare.push_back(v);
>     }
>     for (const Loop& l : f.loops) {
>       for (const CoEdge& c : l.coedges) {
>         if (c.edge >= m.edges.size() || edge_seen[c.edge] != 0 || seam[c.edge] != 0) continue;
>         edge_seen[c.edge] = 1;
>         add_edge(m.edges[c.edge]);
>       }
>     }
>   }
>   for (const Vec3& p : points) o.origin = o.origin + p / static_cast<double>(points.size());
>   o.reach = radius;
>   for (const Vec3& p : points) o.reach = std::max(o.reach, norm(p - o.origin));
>   if (!(o.reach > 0.0)) o.reach = 1.0;
>   for (Pointer& p : o.pointers) p.v = o.reach * p.v;
>   for (const Vec3& p : points) o.pointers.push_back({0, p - o.origin});
>   return o;
> }
>
> using Key = std::array<std::int64_t, 3>;
> std::int64_t steps(double v) { return std::llround(v / kStep); }
>
> // Puts the pointers that `key` cannot tell apart together and returns the smallest group. Equally
> // small: the one with the largest key. Short ones do not count, because a short pointer gives a
> // direction badly. What is short comes down until there is a group.
> template <class KeyOf, class SizeOf>
> std::vector<Vec3> smallest_group(const Own& own, const KeyOf& key, const SizeOf& size) {
>   for (const double limit :
>        {0.19371 * own.reach, 0.019371 * own.reach, 0.0019371 * own.reach, kStep}) {
>     std::map<Key, std::vector<Vec3>> groups;
>     for (const Pointer& p : own.pointers) {
>       if (size(p.v) >= limit) groups[key(p)].push_back(p.v);
>     }
>     const std::vector<Vec3>* best = nullptr;
>     for (const auto& [k, group] : groups) {
>       if (best == nullptr || group.size() <= best->size()) best = &group;
>     }
>     if (best != nullptr) return *best;
>   }
>   return {};
> }
>
> std::uint64_t mixed(std::uint64_t h, std::uint64_t v) {
>   h = (h ^ v) * 0x9E3779B97F4A7C15ULL;
>   return h ^ (h >> 29);
> }
>
> // The frame the part itself gives. A symmetric part gives several that see the same numbers, and
> // any of those will do. Only right-handed frames are tried, so a mirrored part is another part.
> Frame3 own_frame(const Model& m, const Own& own, Counter& counter) {
>   struct Seen {
>     std::size_t times = 0;
>     Frame3 frame;
>   };
>   std::map<std::uint64_t, Seen> seen;
>   Numbers numbers;
>   const auto offer = [&](Vec3 a, Vec3 b) {
>     Frame3 f;
>     f.origin = own.origin;
>     f.z = a / norm(a);
>     for (int round = 0; round < 2; ++round) {  // twice: the second time takes the rounding out
>       b = b - dot(b, f.z) * f.z;
>       b = b / norm(b);
>     }
>     f.x = b;
>     f.y = cross(f.z, f.x);
>     std::uint64_t all = 0;
>     for (const Face& face : m.faces) {
>       counter.face(face, f, numbers);
>       std::uint64_t h = 1;
>       for (const std::int64_t v : numbers) h = mixed(h, static_cast<std::uint64_t>(v));
>       all += mixed(h, 2);  // the order of the faces does not matter
>     }
>     Seen& s = seen[all];
>     if (s.times++ == 0) s.frame = f;
>   };
>   const auto spare = [&](Vec3 a) {
>     for (const Vec3& v : own.spare) {
>       if (norm(cross(a, v)) > 0.5 * norm(a)) return v;
>     }
>     return any_perpendicular(a / norm(a));
>   };
>   const std::vector<Vec3> first = smallest_group(
>       own,
>       [](const Pointer& p) {
>         return Key{p.tag, steps(norm(p.v)), 0};
>       },
>       [](Vec3 v) { return norm(v); });
>   for (const Vec3& a : first) {
>     const Vec3 axis = a / norm(a);
>     const std::vector<Vec3> second = smallest_group(
>         own,
>         [&](const Pointer& p) {
>           return Key{p.tag, steps(norm(p.v)), steps(dot(p.v, axis))};
>         },
>         [&](Vec3 v) { return norm(cross(v, axis)); });
>     for (const Vec3& b : second) offer(a, b);
>     if (second.empty()) offer(a, spare(a));  // everything is round about this axis
>   }
>   if (first.empty()) {  // a ball
>     const Vec3 a = own.spare.empty() ? Vec3{0.0, 0.0, 1.0} : own.spare.front();
>     offer(a, spare(a));
>   }
>   // What most of the frames see: rounding can put a number on the other side of a step in one of
>   // them, but hardly in most.
>   const Seen* best = nullptr;
>   for (const auto& [hash, s] : seen) {
>     if (best == nullptr || s.times > best->times) best = &s;
>   }
>   return best->frame;
> }
>
> std::string code_of(const Model& m, Counter& counter, const Frame3& frame, bool complete) {
>   std::vector<Numbers> faces(m.faces.size());
>   for (std::size_t i = 0; i < faces.size(); ++i) counter.face(m.faces[i], frame, faces[i]);
>   std::sort(faces.begin(), faces.end());
>   Sha256 hash;
>   const auto put = [&](std::int64_t v) {
>     std::array<std::uint8_t, 8> bytes{};
>     for (std::size_t i = 0; i < 8; ++i) {
>       bytes[i] = static_cast<std::uint8_t>(static_cast<std::uint64_t>(v) >> (8 * i));
>     }
>     hash.update(bytes);
>   };
>   for (const Numbers& f : faces) {
>     put(static_cast<std::int64_t>(f.size()));
>     for (const std::int64_t v : f) put(v);
>   }
>   const std::string hex = to_hex(hash.finish());
>   std::string code = complete ? "FG1" : "FG1-PART";
>   for (std::size_t i = 0; i < 32; i += 8) code += "-" + hex.substr(i, 8);
>   return code;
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
>   for (const Face& f : alone.faces) dark += is_exact(alone, f) ? 0 : 1;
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
>   const Own own = pointers_of(alone, seam);
>   Counter counter(alone, seam, own.reach);
>   out.frame = own_frame(alone, own, counter);
>   out.code = code_of(alone, counter, out.frame, out.complete);
>   out.equation = equation_text(in_frame(alone, 0, out.frame), out);
>   return out;
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[Array_8]] - `imports` [EXTRACTED]
- [[Counter]] - `contains` [EXTRACTED]
- [[Key]] - `contains` [EXTRACTED]
- [[Numbers_1]] - `contains` [EXTRACTED]
- [[Own]] - `contains` [EXTRACTED]
- [[Pointer]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brepfingerprint.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[code_of()_1]] - `contains` [EXTRACTED]
- [[fingerprint()_1]] - `contains` [EXTRACTED]
- [[fingerprint_text.h]] - `imports` [EXTRACTED]
- [[has_data()]] - `contains` [EXTRACTED]
- [[in_frame()]] - `contains` [EXTRACTED]
- [[map_5]] - `imports` [EXTRACTED]
- [[mixed()]] - `contains` [EXTRACTED]
- [[own_frame()]] - `contains` [EXTRACTED]
- [[pointers_of()]] - `contains` [EXTRACTED]
- [[seams_of()]] - `contains` [EXTRACTED]
- [[sha256.h]] - `imports` [EXTRACTED]
- [[smallest_group()]] - `contains` [EXTRACTED]
- [[steps()]] - `contains` [EXTRACTED]
- [[upper_half()]] - `contains` [EXTRACTED]
- [[vector_84]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145
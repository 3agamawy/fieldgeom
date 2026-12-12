---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# face_set.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/face_set.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp) · 724 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-09 · `ded31d54b` · face set: clang-format two statements
- 2026-12-09 · `e3426a784` · face set: ask every face and edge within the gaps for the side
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-08 · `71b6088db` · A solid whose surface passes through itself is read as one body
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-07 · `165e0bdd0` · bricks: far fewer points left over, and each says how far the surface is at least
- 2026-12-06 · `29ab9b77e` · face set: a hierarchy over the edges of a large face, and over the faces for rays
- 2026-12-06 · `9137e9217` · brep: faces with B-spline, hyperbola or parabola edges are evaluated
- 2026-12-05 · `f36c6c372` · brep: a ray is given up beside a face's edge as well as on it
- and 2 earlier

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Distance queries on a prepared solid.
//
// The distance to a face is the smaller of two things: the distance to the nearest point of its
// whole surface, when that point is inside the face, and the distance to its boundary edges.
// (On each of the five surfaces the nearest point of the whole surface is the only place inside
// a face where the distance can have a low point. A freeform surface can have many: patch.h looks
// for all of them.) The distance to the solid is the smallest over its faces, and the sign comes
// from the feature the nearest point lies on.
```

> [!abstract]- Full source (724 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Distance queries on a prepared solid.
> //
> // The distance to a face is the smaller of two things: the distance to the nearest point of its
> // whole surface, when that point is inside the face, and the distance to its boundary edges.
> // (On each of the five surfaces the nearest point of the whole surface is the only place inside
> // a face where the distance can have a low point. A freeform surface can have many: patch.h looks
> // for all of them.) The distance to the solid is the smallest over its faces, and the sign comes
> // from the feature the nearest point lies on.
> #include "fieldgeom/brep/face_set.h"
>
> #include <algorithm>
> #include <cmath>
> #include <vector>
>
> #include "face_set_data.h"
> #include "fieldgeom/core/interval_math.h"
>
> namespace fg::brep {
>
> double box_distance(const Box3& b, const Vec3& p) {
>   const double dx = std::max({b.lo.x - p.x, p.x - b.hi.x, 0.0});
>   const double dy = std::max({b.lo.y - p.y, p.y - b.hi.y, 0.0});
>   const double dz = std::max({b.lo.z - p.z, p.z - b.hi.z, 0.0});
>   // Every step grows with its inputs, so a box inside another never gets a smaller value. The
>   // factor takes off more than the rounding of those steps can add.
>   return std::sqrt(dx * dx + dy * dy + dz * dz) * (1.0 - 1e-14);
> }
>
> namespace {
>
> // What one face says about the point.
> struct Hit {
>   std::uint32_t face = 0;  // index into Data::faces
>   double reach = 0.0;      // a lower bound of the distance to the face's box
>   Foot foot;               // the nearest point of the whole surface
>   Tri in = Tri::No;        // is it inside the face. Not asked when the surface is out of reach
>   bool interior = false;   // may it be the nearest point of the face
>   // The edges of the face that are within reach: Scratch::uses[first .. first+count), positions
>   // in PFace::trim.
>   std::uint32_t first = 0;
>   std::uint32_t count = 0;
> };
>
> // Working memory of one thread, reused from query to query.
> struct Scratch {
>   std::vector<Nearest> near;
>   std::vector<std::uint32_t> near_stamp;
>   std::vector<std::uint32_t> sign_stamp;
>   std::uint32_t stamp = 0;
>   std::vector<Hit> hits;
>   std::vector<std::uint32_t> uses;
>   std::vector<std::uint32_t> stack;
>   std::vector<std::uint32_t> edge_stack;
>   std::vector<std::uint32_t> met;  // the faces a ray may meet
>   std::vector<Interval> ray;
>   std::vector<PatchCrossing> through;
> };
>
> Scratch& scratch_for(const FaceSet::Data& d) {
>   thread_local Scratch s;
>   if (s.near.size() < d.edges.size()) {
>     s.near.resize(d.edges.size());
>     s.near_stamp.resize(d.edges.size(), 0);
>     s.sign_stamp.resize(d.edges.size(), 0);
>   }
>   if (++s.stamp == 0) {
>     std::fill(s.near_stamp.begin(), s.near_stamp.end(), 0U);
>     std::fill(s.sign_stamp.begin(), s.sign_stamp.end(), 0U);
>     s.stamp = 1;
>   }
>   s.hits.clear();
>   s.uses.clear();
>   return s;
> }
>
> const Nearest& near_of(const FaceSet::Data& d, Scratch& s, std::uint32_t edge, const Vec3& p) {
>   if (s.near_stamp[edge] != s.stamp) {
>     s.near[edge] = nearest_on(d, d.edges[edge], p);
>     s.near_stamp[edge] = s.stamp;
>   }
>   return s.near[edge];
> }
>
> // Brings `best` down to the distance of the face's nearest edge, if that is smaller.
> void try_edges(const FaceSet::Data& d, Scratch& s, const PFace& f, const Vec3& p, double& best) {
>   const auto one = [&](std::uint32_t edge) {
>     if (box_distance(d.edges[edge].box, p) <= best) {
>       best = std::min(best, near_of(d, s, edge, p).distance.hi());
>     }
>   };
>   if (f.nodes.empty()) {
>     for (const TrimUse& use : f.trim) {
>       one(use.edge);
>     }
>     return;
>   }
>   s.edge_stack.assign(1, 0U);
>   while (!s.edge_stack.empty()) {
>     const Node& node = f.nodes[s.edge_stack.back()];
>     s.edge_stack.pop_back();
>     if (box_distance(node.box, p) > best) {
>       continue;
>     }
>     if (node.child[0] == kNoIndex) {
>       for (std::uint32_t i = 0; i < node.count; ++i) {
>         one(f.trim[f.order[node.first + i]].edge);
>       }
>       continue;
>     }
>     const double left = box_distance(f.nodes[node.child[0]].box, p);
>     const double right = box_distance(f.nodes[node.child[1]].box, p);
>     s.edge_stack.push_back(node.child[left <= right ? 1 : 0]);
>     s.edge_stack.push_back(node.child[left <= right ? 0 : 1]);
>   }
> }
>
> // Looks at one face and brings `best` down to its distance, if that is smaller. A surface that is
> // farther away as a whole than something already found cannot be nearest inside its face, so then
> // the trim test is not made. Neither that nor the order the faces are looked at in can change the
> // final `best`: the feature it comes from is never out of reach.
> Hit hit_face(const FaceSet::Data& d, Scratch& s, std::uint32_t index, const Vec3& p, double& best) {
>   const PFace& f = d.faces[index];
>   Hit h;
>   h.face = index;
>   if (f.free != nullptr) {
>     // The face is asked with the distance to its own edges and nothing else, so that its answer
>     // does not depend on what was looked at before.
>     double edge = kInf;
>     try_edges(d, s, f, p, edge);
>     const PatchFoot at = f.free->nearest(p, edge);
>     best = std::min({best, edge, at.hi});
>     h.in = !(at.lo < kInf) ? Tri::No : (at.hi < kInf ? Tri::Yes : Tri::Maybe);
>     h.foot.distance = Interval(at.lo, at.hi);
>     h.foot.point = inflate(IVec3(at.at), f.free->surface().error + 1e-13 * (1.0 + d.reach));
>     h.foot.side = at.side != 0 ? Interval(at.side) : Interval(-1.0, 1.0);
>     h.foot.normal = IVec3(at.normal);
>     return h;
>   }
>   h.foot = foot(f.g, p);
>   try_edges(d, s, f, p, best);
>   if (h.foot.distance.lo() <= best) {
>     h.in = in_trim(d, f, h.foot.point);
>     if (h.in == Tri::Yes) {
>       best = std::min(best, h.foot.distance.hi());
>     }
>   }
>   return h;
> }
>
> // Collects the edges of a face that are within reach of the final `best`, says whether the
> // nearest point may lie inside the face, and returns a lower bound of the distance to the face
> // (which counts only as far as it is below `best`).
> // `side_reach` (at least `best`): edges this near are collected too, for the side.
> double finish_hit(const FaceSet::Data& d, Scratch& s, const Vec3& p, double best, double side_reach,
>                   Hit& h) {
>   const PFace& f = d.faces[h.face];
>   const bool near_surface = h.foot.distance.lo() <= best;
>   const bool freeform = f.free != nullptr;
>   const double reach =
>       std::max(side_reach, near_surface && !freeform ? std::max(best, h.foot.distance.hi()) : best);
>   h.first = static_cast<std::uint32_t>(s.uses.size());
>   for_edges(
>       d.edges, f, [&](const Box3& box) { return box_distance(box, p) > reach; },
>       [&](std::uint32_t i) {
>         s.uses.push_back(i);
>         return true;
>       });
>   h.count = static_cast<std::uint32_t>(s.uses.size()) - h.first;
>   if (!f.nodes.empty()) {
>     std::sort(s.uses.begin() + h.first, s.uses.end());
>   }
>   double lo = kInf;
>   for (std::uint32_t i = 0; i < h.count; ++i) {
>     lo = std::min(lo, near_of(d, s, f.trim[s.uses[h.first + i]].edge, p).distance.lo());
>   }
>   if (!near_surface) {
>     return lo;
>   }
>   // No: the point that was tested is a nearest point of the surface only up to rounding. If the
>   // true one is inside the face after all, the boundary passes between the two, no farther from
>   // p than the tested point is.
>   // (A freeform face keeps clear of its boundary by more than that.)
>   h.interior = h.in != Tri::No || (!freeform && lo <= h.foot.distance.hi());
>   return h.interior ? std::min(lo, h.foot.distance.lo()) : lo;
> }
>
> int sign_of(const Interval& v) { return v.lo() > 0.0 ? 1 : (v.hi() < 0.0 ? -1 : 0); }
>
> // The side of the solid p is on when its nearest surface point lies inside this edge: the sum of
> // the outward normals of the two faces that meet there points away from the material. 0: cannot
> // tell, as where the two faces fold back onto each other.
> int edge_sign(const FaceSet::Data& d, const PEdge& e, const IVec3& x, const Vec3& p) {
>   if (e.uses != 2 || e.seam) {
>     return 0;
>   }
>   const PFace& a = d.faces[e.face[0]];
>   const PFace& b = d.faces[e.face[1]];
>   IVec3 na;
>   IVec3 nb;
>   if (!a.exact || !b.exact || !face_normal(a, x, na) || !face_normal(b, x, nb)) {
>     return 0;
>   }
>   return sign_of(dot(IVec3(p) - x, Interval(a.sense) * na + Interval(b.sense) * nb));
> }
>
> int vertex_sign(const FaceSet::Data& d, std::uint32_t vertex, const Vec3& p) {
>   const PVertex& v = d.vertices[vertex];
>   return v.decided ? sign_of(dot(IVec3(p - v.point), v.normal)) : 0;
> }
>
> // Rays in directions that no part is likely to have a face along.
> const Vec3 kRays[6] = {
>     Vec3{0.31, 0.52, 0.79} / norm(Vec3{0.31, 0.52, 0.79}),
>     Vec3{-0.57, 0.23, 0.74} / norm(Vec3{-0.57, 0.23, 0.74}),
>     Vec3{0.44, -0.83, 0.29} / norm(Vec3{0.44, -0.83, 0.29}),
>     Vec3{-0.19, -0.41, -0.87} / norm(Vec3{-0.19, -0.41, -0.87}),
>     Vec3{0.91, 0.17, -0.33} / norm(Vec3{0.91, 0.17, -0.33}),
>     Vec3{-0.28, 0.93, -0.21} / norm(Vec3{-0.28, 0.93, -0.21}),
> };
>
> // Follows a ray from p and counts how often it passes through the surface. With `turns`, a passage
> // out of the material counts 1 and one into it -1: their sum is how many times the surface goes
> // around p. A ray that touches a surface, or passes too close to the boundary of a face to tell
> // which face it went through, is given up and the next direction is tried. False: no direction has
> // an answer.
> bool follow_ray(const FaceSet::Data& d, Scratch& s, const Vec3& p, bool turns, int& count) {
>   if (d.info.unbounded != 0 || !d.info.closed) {
>     return false;
>   }
>   const double pad = 1e-9 * (1.0 + d.reach);
>   const double margin = 4.0 * d.info.tolerance;
>   // Two faces of a file with gaps may disagree about where their common edge runs: a ray that
>   // passes that close to it may go through both of them or through neither. So a ray is given up
>   // beside a face as well as on it.
>   const auto clear_of_edges = [&](const PFace& f, const Vec3& at) {
>     return !(margin > 0.0) ||
>            for_edges(
>                d.edges, f, [&](const Box3& box) { return box_distance(box, at) > margin; },
>                [&](std::uint32_t i) {
>                  return nearest_on(d, d.edges[f.trim[i].edge], at).distance.lo() > margin;
>                });
>   };
>   for (const Vec3& way : kRays) {
>     count = 0;
>     bool ok = true;
>     for (const std::uint32_t index : d.boxes) {
>       ok = ok && !ray_may_meet(d.faces[index].box, p, way, pad + margin);
>     }
>     if (!ok) {
>       continue;
>     }
>     // The faces whose box the ray may meet, in their own order.
>     s.met.clear();
>     s.stack.assign(d.nodes.empty() ? 0 : 1, 0U);
>     while (!s.stack.empty()) {
>       const Node& node = d.nodes[s.stack.back()];
>       s.stack.pop_back();
>       if (!ray_may_meet(node.box, p, way, pad + margin)) {
>         continue;
>       }
>       if (node.child[0] != kNoIndex) {
>         s.stack.push_back(node.child[0]);
>         s.stack.push_back(node.child[1]);
>         continue;
>       }
>       for (std::uint32_t i = 0; i < node.count; ++i) {
>         if (ray_may_meet(d.faces[d.order[node.first + i]].box, p, way, pad + margin)) {
>           s.met.push_back(d.order[node.first + i]);
>         }
>       }
>     }
>     std::sort(s.met.begin(), s.met.end());
>     for (std::size_t k = 0; k < s.met.size() && ok; ++k) {
>       const PFace& f = d.faces[s.met[k]];
>       if (f.free != nullptr) {
>         if (!turns) {
>           // No crossings are counted on a freeform face.
>           for (const Box3& part : f.parts) {
>             ok = ok && !ray_may_meet(part, p, way, pad + margin);
>           }
>           continue;
>         }
>         ok = f.free->crossings(p, way, pad + margin, s.through);
>         for (std::size_t i = 0; i < s.through.size() && ok; ++i) {
>           const PatchCrossing& x = s.through[i];
>           ok = x.in != Tri::Maybe && clear_of_edges(f, x.at);
>           count += x.in == Tri::Yes ? (f.sense > 0.0 ? x.side : -x.side) : 0;
>         }
>         continue;
>       }
>       bool starts_on = false;
>       if (!ray_hits(f.g, p, way, s.ray, &starts_on)) {
>         ok = false;
>         break;
>       }
>       if (starts_on) {
>         // p lies on this face's surface. Beside the face that is no crossing. On the face, p
>         // is on the solid's own surface and has no side to find.
>         const Foot here = foot(f.g, p);
>         if (!(here.distance.lo() > 0.0) && in_trim(d, f, here.point) != Tri::No) {
>           return false;
>         }
>       }
>       for (const Interval& t : s.ray) {
>         const IVec3 x = IVec3(p) + t * IVec3(way);
>         const Tri in = in_trim(d, f, x);
>         if (in == Tri::Maybe) {
>           ok = false;
>           break;
>         }
>         int by = 1;
>         if (turns && in == Tri::Yes) {
>           IVec3 n;
>           by = face_normal(f, x, n) ? sign_of(Interval(f.sense) * dot(IVec3(way), n)) : 0;
>         }
>         ok = by != 0 && clear_of_edges(f, x.mid());
>         if (!ok) {
>           break;
>         }
>         count += in == Tri::Yes ? by : 0;
>       }
>     }
>     if (ok) {
>       return true;
>     }
>   }
>   return false;
> }
>
> // Inside or outside, as a ray says. Where the surface passes through itself a point is inside when
> // the surface goes around it at least once, the right way round.
> Tri by_rays(const FaceSet::Data& d, Scratch& s, const Vec3& p) {
>   int count = 0;
>   if (!follow_ray(d, s, p, d.info.crossing, count)) {
>     return Tri::Maybe;
>   }
>   if (!d.info.crossing) {
>     return (count & 1) != 0 ? Tri::Yes : Tri::No;
>   }
>   count = d.flip > 0.0 ? count : -count;
>   return count > 0 ? Tri::Yes : (count == 0 ? Tri::No : Tri::Maybe);
> }
>
> // How far from a place of a surface that passes through itself its two sides are asked.
> double beside(const FaceSet::Data& d) {
>   return 1e-6 + 32.0 * d.info.tolerance + 4e-9 * (1.0 + d.reach);
> }
>
> // Looks for a place next to q, the place of the surface nearest to p, that is on the other side of
> // the solid's boundary than p. Where there is one, the boundary is no farther from p than it is:
> // `way` is that distance.
> bool boundary_at(const FaceSet::Data& d, Scratch& s, const Vec3& p, const Vec3& q, bool inside,
>                  double& way) {
>   const double off = beside(d);
>   for (int k = 0; k < 13; ++k) {
>     // Straight on from p first.
>     const Vec3 to = k == 0 ? (q - p) / norm(q - p) : (k % 2 == 1 ? 1.0 : -1.0) * kRays[(k - 1) / 2];
>     const Vec3 x = q + off * to;
>     int around = 0;
>     if (follow_ray(d, s, x, true, around) && (d.flip * around > 0.0) != inside) {
>       way = norm(x - p) * (1.0 + 1e-14);
>       return true;
>     }
>   }
>   return false;
> }
>
> }  // namespace
>
> FaceSet::FaceSet() = default;
> FaceSet::~FaceSet() = default;
>
> const FaceSetInfo& FaceSet::info() const { return data_->info; }
>
> Tri FaceSet::in_trim(std::uint32_t face, const Vec3& q) const {
>   const Data& d = *data_;
>   if (face >= d.of_model.size() || d.of_model[face] == kNoIndex) {
>     return Tri::Maybe;
>   }
>   const PFace& f = d.faces[d.of_model[face]];
>   if (!f.exact) {
>     return Tri::Maybe;
>   }
>   if (f.free != nullptr) {
>     const PatchFoot at = f.free->nearest_untrimmed(q);
>     return f.free->inside(at.u, at.v);
>   }
>   return fg::brep::in_trim(d, f, foot(f.g, q).point);
> }
>
> Tri FaceSet::inside_by_rays(const Vec3& p) const { return by_rays(*data_, scratch_for(*data_), p); }
>
> double FaceSet::unevaluated(const Vec3& p) const {
>   double least = kInf;
>   for (const std::uint32_t index : data_->boxes) {
>     least = std::min(least, box_distance(data_->faces[index].box, p));
>   }
>   return least;
> }
>
> double FaceSet::gaps_near(const Vec3& p, double upper) const {
>   const Data& d = *data_;
>   // A face can be the nearest of the solid the file means only if its stated distance is within
>   // what the gaps of the whole solid add of the nearest one's (docs/specs/P2.md, section 14).
>   const double reach = upper + d.slack + 64.0 * 2.3e-16 * (norm(p) + d.reach);
>   if (!(reach < kInf)) {
>     return d.slack;
>   }
>   // The faces are sorted by their gaps, largest first: the first within reach has the largest.
>   // Past kMostLooks of them the next one's gap is taken, which is no smaller than what is left.
>   constexpr std::size_t kMostLooks = 32;
>   double gap = 0.0;
>   for (std::size_t i = 0; i < d.loose.size(); ++i) {
>     if (i == kMostLooks || box_distance(d.loose[i].box, p) <= reach) {
>       gap = d.loose[i].gap;
>       break;
>     }
>   }
>   return std::min(d.slack, 2.0 * gap + 64.0 * 2.3e-16 * (1.0 + d.reach));
> }
>
> std::vector<std::pair<std::uint32_t, double>> FaceSet::face_gaps() const {
>   std::vector<std::pair<std::uint32_t, double>> out;
>   for (const Data::Loose& l : data_->loose) {
>     out.emplace_back(data_->faces[l.face].model_face, l.gap);
>   }
>   return out;
> }
>
> // On a surface that passes through itself: is this piece of it the boundary of the solid, or does
> // it lie inside? Places beside it know. The distance changes by no more than the way there, so what
> // is known there holds here with that much added. Where some are inside and some outside, the
> // boundary is here.
> void FaceSet::on_crossing_surface(const Vec3& p, double off, const FaceSetQuery& query,
>                                   FaceSetSample& out) const {
>   double lo = -kInf;
>   double hi = kInf;
>   bool inside = false;
>   bool outside = false;
>   const Vec3 q = out.closest.mid();
>   for (int k = 0; k < 14 && !(inside && outside); ++k) {
>     const Vec3 to = (k % 2 == 0 ? 1.0 : -1.0) * (k < 2 ? out.gradient : kRays[k / 2 - 1]);
>     const Vec3 x = q + beside(*data_) * to;
>     FaceSetSample there = eval(x, {query.hierarchy, false, false, false});
>     const double way = norm(x - p) * (1.0 + 1e-14);
>     int around = 0;
>     if (!there.lower_ok && !there.upper_ok &&
>         follow_ray(*data_, scratch_for(*data_), x, true, around)) {
>       // The distance cannot be told from 0 there. The side can.
>       around = data_->flip > 0.0 ? around : -around;
>       there.lower_ok = around == 0;
>       there.upper_ok = around > 0;
>       there.value = Interval(0.0);
>       outside = outside || around == 0;
>       inside = inside || around > 0;
>     }
>     if (there.lower_ok) {
>       lo = std::max(lo, there.value.lo() - way);
>       outside = outside || there.value.lo() > 0.0;
>     }
>     if (there.upper_ok) {
>       hi = std::min(hi, there.value.hi() + way);
>       inside = inside || there.value.hi() < 0.0;
>     }
>   }
>   if (inside && outside) {
>     // Between the two lies the boundary.
>     const double most = off + 2.0 * beside(*data_);
>     lo = std::max(lo, -most);
>     hi = std::min(hi, most);
>   }
>   out.lower_ok = lo > -kInf;
>   out.upper_ok = hi < kInf;
>   out.has_closest = inside && outside;
>   out.value =
>       Interval(out.lower_ok ? std::min(lo, 0.0) : -off, out.upper_ok ? std::max(hi, 0.0) : off);
> }
>
> FaceSetSample FaceSet::eval(const Vec3& p, const FaceSetQuery& query) const {
>   const Data& d = *data_;
>   FaceSetSample out;
>   out.value = Interval::entire();
>   out.gradient = Vec3{0.0, 0.0, 1.0};
>   if (!is_finite(p) || d.info.unbounded != 0 || d.exact.empty()) {
>     return out;
>   }
>   Scratch& s = scratch_for(d);
>
>   // Every face that may hold the nearest point. The file's gaps can hide which of two features is
>   // the nearer by up to twice what they add to each distance: every face and edge within that of
>   // the nearest is asked for the side, so that two that disagree leave it to the rays.
>   const double band = 2.0 * (d.slack + 64.0 * 2.3e-16 * norm(p));
>   double best = kInf;
>   const auto visit = [&](std::uint32_t index, bool prune) {
>     const double reach = box_distance(d.faces[index].box, p);
>     if (prune && reach > best + band) {
>       return;
>     }
>     Hit h = hit_face(d, s, index, p, best);
>     h.reach = reach;
>     s.hits.push_back(h);
>   };
>   if (query.hierarchy) {
>     s.stack.assign(1, 0U);
>     while (!s.stack.empty()) {
>       const Node& node = d.nodes[s.stack.back()];
>       s.stack.pop_back();
>       if (box_distance(node.box, p) > best + band) {
>         continue;
>       }
>       if (node.child[0] == kNoIndex) {
>         for (std::uint32_t i = 0; i < node.count; ++i) {
>           visit(d.order[node.first + i], true);
>         }
>         continue;
>       }
>       const double left = box_distance(d.nodes[node.child[0]].box, p);
>       const double right = box_distance(d.nodes[node.child[1]].box, p);
>       // The nearer child is looked at first, which shrinks `best` soonest.
>       s.stack.push_back(node.child[left <= right ? 1 : 0]);
>       s.stack.push_back(node.child[left <= right ? 0 : 1]);
>     }
>   } else {
>     for (const std::uint32_t index : d.exact) {
>       visit(index, false);
>     }
>   }
>   if (!(best < kInf)) {
>     return out;
>   }
>   // The result is made from the faces whose box is within reach of the nearest point, taken in
>   // the order of the faces. Which faces were looked at beyond those does not matter, so the
>   // hierarchy cannot change a single bit of the answer.
>   s.hits.erase(std::remove_if(s.hits.begin(), s.hits.end(),
>                               [&](const Hit& h) { return h.reach > best + band; }),
>                s.hits.end());
>   std::sort(s.hits.begin(), s.hits.end(),
>             [](const Hit& a, const Hit& b) { return a.face < b.face; });
>
>   double lo = kInf;
>   double won = kInf;
>   const Hit* winner = nullptr;
>   std::uint32_t winning_edge = kNoIndex;
>   for (Hit& h : s.hits) {
>     lo = std::min(lo, finish_hit(d, s, p, best, best + band, h));
>     if (h.in == Tri::Yes && h.foot.distance.hi() < won) {
>       won = h.foot.distance.hi();
>       winner = &h;
>       winning_edge = kNoIndex;
>     }
>     for (std::uint32_t i = 0; i < h.count; ++i) {
>       const std::uint32_t edge = d.faces[h.face].trim[s.uses[h.first + i]].edge;
>       const Nearest& n = near_of(d, s, edge, p);
>       if (n.distance.hi() < won) {
>         won = n.distance.hi();
>         winner = &h;
>         winning_edge = edge;
>       }
>     }
>   }
>   if (winner == nullptr) {
>     return out;
>   }
>   const PFace& face = d.faces[winner->face];
>   const Vec3 normal = winner->foot.normal.mid();
>   out.face = face.model_face;
>   out.closest =
>       winning_edge == kNoIndex ? winner->foot.point : near_of(d, s, winning_edge, p).point;
>
>   // The band the unsigned distance lies in, widened by what the file's gaps and the rounding of
>   // its frames can hide.
>   const double widen = d.slack + 64.0 * 2.3e-16 * norm(p);
>   const double a = IntervalMath<double>::sub_down(lo, widen);
>   double b = IntervalMath<double>::add_up(best, widen);
>   // What is stated adds only the gaps that can matter here (docs/specs/P2.md, section 14). So does
>   // the one decision that rests on it, whether the band holds the surface. Every other decision
>   // keeps the gaps of the whole solid.
>   out.gaps = query.gaps_here ? gaps_near(p, best) : d.slack;
>   const double here = out.gaps + 64.0 * 2.3e-16 * norm(p);
>   const double a_here = IntervalMath<double>::sub_down(lo, here);
>   double b_here = IntervalMath<double>::add_up(best, here);
>   const double dark = unevaluated(p);
>   out.clear = std::max(0.0, std::min(a, dark));
>
>   int sign = 0;
>   bool exact = true;  // the surface nearest to p is the boundary of the solid there
>   if (!(a_here > 0.0)) {
>     out.sign_by = SignBy::Surface;
>     exact = !d.info.crossing;
>   } else if (d.info.closed) {
>     bool decided = !query.rays_only;
>     if (decided) {
>       const auto offer = [&](int side) {
>         if (side == 0 || (sign != 0 && sign != side)) {
>           decided = false;
>         }
>         sign = side;
>       };
>       for (const Hit& h : s.hits) {
>         const PFace& f = d.faces[h.face];
>         if (h.interior && h.foot.distance.lo() <= best + band) {
>           offer(sign_of(Interval(f.sense) * h.foot.side));
>         }
>         for (std::uint32_t i = 0; i < h.count; ++i) {
>           const TrimUse& use = f.trim[s.uses[h.first + i]];
>           if (s.sign_stamp[use.edge] == s.stamp) {
>             continue;
>           }
>           s.sign_stamp[use.edge] = s.stamp;
>           const Nearest& n = near_of(d, s, use.edge, p);
>           if (n.distance.lo() > best + band) {
>             continue;
>           }
>           const PEdge& e = d.edges[use.edge];
>           if ((n.where & kInside) != 0) {
>             offer(edge_sign(d, e, n.point, p));
>           }
>           if ((n.where & kStart) != 0) {
>             offer(vertex_sign(d, e.v0, p));
>           }
>           if ((n.where & kEnd) != 0) {
>             offer(vertex_sign(d, e.v1, p));
>           }
>         }
>       }
>       decided = decided && sign != 0;
>     }
>     sign = d.flip > 0.0 ? sign : -sign;
>     if (decided && !d.info.crossing) {
>       out.sign_by = SignBy::Features;
>     } else {
>       // Where the surface passes through itself, the surface nearest to p may lie inside the
>       // material. It is the boundary when p is inside once and behind it, or outside and before it.
>       const int facing = decided ? sign : 0;
>       int around = 0;
>       bool known = false;
>       if (d.info.crossing) {
>         known = follow_ray(d, s, p, true, around);
>         around = d.flip > 0.0 ? around : -around;
>         sign = known ? (around > 0 ? -1 : (around == 0 ? 1 : 0)) : 0;
>         exact = sign != 0 && facing == sign && around <= 1;
>       } else {
>         const Tri inside = by_rays(d, s, p);
>         sign = inside == Tri::Yes ? -1 : (inside == Tri::No ? 1 : 0);
>       }
>       out.sign_by = sign != 0 ? SignBy::Rays : SignBy::None;
>       // Walk along a ray in steps that are shorter than what is clear around each place. No surface
>       // is crossed on the way, so the first place that knows its side answers for all of them.
>       // (This uses the working memory of the thread again: nothing of it is read after this.)
>       if (query.walk && !query.rays_only && !known && d.info.freeform != 0) {
>         for (std::size_t k = 0; k < std::size(kRays) && sign == 0; ++k) {
>           Vec3 q = p;
>           double clear = out.clear;
>           for (int step = 0; step < 48 && sign == 0 && clear > 1e-6; ++step) {
>             q = q + (0.9 * clear) * kRays[k];
>             const FaceSetSample there = eval(q, {query.hierarchy, false, false, false});
>             if (there.lower_ok && there.value.lo() > 0.0) {
>               sign = 1;
>             } else if (there.upper_ok && there.value.hi() < 0.0) {
>               sign = -1;
>             }
>             clear = there.clear;
>             exact = !d.info.crossing || (sign > 0 && facing > 0);
>           }
>         }
>         out.sign_by = sign != 0 && out.sign_by == SignBy::None ? SignBy::Walk : out.sign_by;
>       }
>       double way = 0.0;
>       if (!exact && sign != 0 && (facing == 0 || !known) &&
>           boundary_at(d, s, p, out.closest.mid(), sign < 0, way)) {
>         exact = true;
>         b = std::max(b, way);
>         b_here = std::max(b_here, way);
>       }
>     }
>   }
>   out.value = sign > 0 ? Interval(a_here, b_here)
>                        : (sign < 0 ? Interval(-b_here, -a_here) : Interval(-b_here, b_here));
>   if (!d.info.closed) {
>     // No inside: the plain distance to the faces.
>     out.value = Interval(std::max(a_here, 0.0), b_here);
>   }
>
>   // A face that is not evaluated may be nearer than everything found. Then nothing is promised.
>   const bool shadowed = dark <= b;
>   out.lower_ok = out.upper_ok = d.info.closed && !shadowed;
>   // Without an inside there is no solid whose surface the point could be the nearest of.
>   out.has_closest = d.info.closed && !shadowed;
>   if (!exact) {
>     // The boundary of the solid is part of the surface, so it is no nearer. It may be farther.
>     out.lower_ok = out.lower_ok && sign > 0;
>     out.upper_ok = out.upper_ok && sign < 0;
>     out.has_closest = false;
>   }
>
>   // The distance grows straight away from the nearest point. On the surface that direction is
>   // lost, and the normal of the face stands in.
>   const Vec3 away = p - out.closest.mid();
>   const double length = norm(away);
>   if (sign != 0 && length > 1e-9 * (1.0 + d.reach)) {
>     out.gradient = (static_cast<double>(sign) / length) * away;
>   } else {
>     IVec3 n;
>     if (face_normal(face, out.closest, n)) {
>       out.gradient = (d.flip * face.sense) * n.mid();
>     } else if (winning_edge == kNoIndex) {
>       out.gradient = (d.flip * face.sense) * normal;
>     }
>   }
>   if (d.info.crossing && out.sign_by == SignBy::Surface && query.walk && !shadowed) {
>     on_crossing_surface(p, b, query, out);
>     out.gaps = d.slack;  // the places beside it answered with the gaps of the whole solid
>   }
>   // The file's curves lie within the tolerance of its surfaces, so a point of the surface as
>   // the file states it is that near to the point found.
>   if (d.info.tolerance > 0.0) {
>     out.closest = inflate(out.closest, d.info.tolerance);
>   }
>   return out;
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[FaceSetFaceSet()]] - `contains` [EXTRACTED]
- [[FaceSeteval()]] - `contains` [EXTRACTED]
- [[FaceSetface_gaps()]] - `contains` [EXTRACTED]
- [[FaceSetgaps_near()]] - `contains` [EXTRACTED]
- [[FaceSetin_trim()]] - `contains` [EXTRACTED]
- [[FaceSetinfo()]] - `contains` [EXTRACTED]
- [[FaceSetinside_by_rays()]] - `contains` [EXTRACTED]
- [[FaceSeton_crossing_surface()]] - `contains` [EXTRACTED]
- [[FaceSetunevaluated()]] - `contains` [EXTRACTED]
- [[Hit]] - `contains` [EXTRACTED]
- [[Scratch_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[beside()_1]] - `contains` [EXTRACTED]
- [[boundary_at()]] - `contains` [EXTRACTED]
- [[box_distance()]] - `contains` [EXTRACTED]
- [[by_rays()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[edge_sign()]] - `contains` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[finish_hit()]] - `contains` [EXTRACTED]
- [[follow_ray()]] - `contains` [EXTRACTED]
- [[hit_face()]] - `contains` [EXTRACTED]
- [[interval_math.h]] - `imports` [EXTRACTED]
- [[near_of()_1]] - `contains` [EXTRACTED]
- [[scratch_for()]] - `contains` [EXTRACTED]
- [[sign_of()]] - `contains` [EXTRACTED]
- [[try_edges()]] - `contains` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[vertex_sign()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17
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

File [src/brep/face_set.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp) · 562 lines

Recent commits:

- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-07 · `165e0bdd0` · bricks: far fewer points left over, and each says how far the surface is at least
- 2026-12-06 · `29ab9b77e` · face set: a hierarchy over the edges of a large face, and over the faces for rays
- 2026-12-06 · `9137e9217` · brep: faces with B-spline, hyperbola or parabola edges are evaluated
- 2026-12-05 · `f36c6c372` · brep: a ray is given up beside a face's edge as well as on it
- 2026-12-05 · `50a34c568` · compile: an imported solid is a leaf of a program
- 2026-12-05 · `72ee32b51` · brep: the face set, the field of an imported solid (P2 steps 3 to 8, 10)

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

> [!abstract]- Full source (562 lines)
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
> double finish_hit(const FaceSet::Data& d, Scratch& s, const Vec3& p, double best, Hit& h) {
>   const PFace& f = d.faces[h.face];
>   const bool near_surface = h.foot.distance.lo() <= best;
>   const bool freeform = f.free != nullptr;
>   const double reach = near_surface && !freeform ? std::max(best, h.foot.distance.hi()) : best;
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
> // Can the ray from p meet the box, grown by `pad`?
> bool ray_may_meet(const Box3& b, const Vec3& p, const Vec3& way, double pad) {
>   double t0 = 0.0;
>   double t1 = kInf;
>   const double lo[3] = {b.lo.x - pad - p.x, b.lo.y - pad - p.y, b.lo.z - pad - p.z};
>   const double hi[3] = {b.hi.x + pad - p.x, b.hi.y + pad - p.y, b.hi.z + pad - p.z};
>   const double w[3] = {way.x, way.y, way.z};
>   for (int i = 0; i < 3; ++i) {
>     if (std::fabs(w[i]) < 1e-12) {
>       if (lo[i] > 0.0 || hi[i] < 0.0) {
>         return false;
>       }
>       continue;
>     }
>     const double a = lo[i] / w[i];
>     const double c = hi[i] / w[i];
>     t0 = std::max(t0, std::min(a, c));
>     t1 = std::min(t1, std::max(a, c));
>   }
>   return t0 <= t1 + pad;
> }
>
> // Inside or outside by the number of times a ray from p passes through the surface. A ray that
> // touches a surface, or passes too close to the boundary of a face to tell which face it went
> // through, is given up and the next direction is tried.
> Tri by_rays(const FaceSet::Data& d, Scratch& s, const Vec3& p) {
>   if (d.info.unbounded != 0 || !d.info.closed) {
>     return Tri::Maybe;
>   }
>   const double pad = 1e-9 * (1.0 + d.reach);
>   const double margin = 4.0 * d.info.tolerance;
>   for (const Vec3& way : kRays) {
>     int count = 0;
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
>         // No crossings are counted on a freeform face.
>         for (const Box3& part : f.parts) {
>           ok = ok && !ray_may_meet(part, p, way, pad + margin);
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
>           return Tri::Maybe;
>         }
>       }
>       for (const Interval& t : s.ray) {
>         const IVec3 x = IVec3(p) + t * IVec3(way);
>         const Tri in = in_trim(d, f, x);
>         if (in == Tri::Maybe) {
>           ok = false;
>           break;
>         }
>         // Two faces of a file with gaps may disagree about where their common edge runs: a ray
>         // that passes that close to it may go through both of them or through neither. So the
>         // ray is given up beside the face as well as on it.
>         if (margin > 0.0) {
>           const Vec3 at = x.mid();
>           ok = for_edges(
>               d.edges, f, [&](const Box3& box) { return box_distance(box, at) > margin; },
>               [&](std::uint32_t i) {
>                 return nearest_on(d, d.edges[f.trim[i].edge], at).distance.lo() > margin;
>               });
>           if (!ok) {
>             break;
>           }
>         }
>         count += in == Tri::Yes ? 1 : 0;
>       }
>     }
>     if (ok) {
>       return (count & 1) != 0 ? Tri::Yes : Tri::No;
>     }
>   }
>   return Tri::Maybe;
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
>   // Every face that may hold the nearest point.
>   double best = kInf;
>   const auto visit = [&](std::uint32_t index, bool prune) {
>     const double reach = box_distance(d.faces[index].box, p);
>     if (prune && reach > best) {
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
>       if (box_distance(node.box, p) > best) {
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
>   s.hits.erase(
>       std::remove_if(s.hits.begin(), s.hits.end(), [&](const Hit& h) { return h.reach > best; }),
>       s.hits.end());
>   std::sort(s.hits.begin(), s.hits.end(),
>             [](const Hit& a, const Hit& b) { return a.face < b.face; });
>
>   double lo = kInf;
>   double won = kInf;
>   const Hit* winner = nullptr;
>   std::uint32_t winning_edge = kNoIndex;
>   for (Hit& h : s.hits) {
>     lo = std::min(lo, finish_hit(d, s, p, best, h));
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
>   const double a = std::nextafter(lo - widen, -kInf);
>   const double b = std::nextafter(best + widen, kInf);
>   const double dark = unevaluated(p);
>   out.clear = std::max(0.0, std::min(a, dark));
>
>   int sign = 0;
>   if (!(a > 0.0)) {
>     out.sign_by = SignBy::Surface;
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
>         if (h.interior && h.foot.distance.lo() <= best) {
>           offer(sign_of(Interval(f.sense) * h.foot.side));
>         }
>         for (std::uint32_t i = 0; i < h.count; ++i) {
>           const TrimUse& use = f.trim[s.uses[h.first + i]];
>           if (s.sign_stamp[use.edge] == s.stamp) {
>             continue;
>           }
>           s.sign_stamp[use.edge] = s.stamp;
>           const Nearest& n = near_of(d, s, use.edge, p);
>           if (n.distance.lo() > best) {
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
>     if (decided) {
>       sign = d.flip > 0.0 ? sign : -sign;
>       out.sign_by = SignBy::Features;
>     } else {
>       const Tri inside = by_rays(d, s, p);
>       sign = inside == Tri::Yes ? -1 : (inside == Tri::No ? 1 : 0);
>       out.sign_by = sign != 0 ? SignBy::Rays : SignBy::None;
>       // Walk along a ray in steps that are shorter than what is clear around each place. No surface
>       // is crossed on the way, so the first place that knows its side answers for all of them.
>       // (This uses the working memory of the thread again: nothing of it is read after this.)
>       if (query.walk && !query.rays_only && d.info.freeform != 0) {
>         for (std::size_t k = 0; k < std::size(kRays) && sign == 0; ++k) {
>           Vec3 q = p;
>           double clear = out.clear;
>           for (int step = 0; step < 48 && sign == 0 && clear > 1e-6; ++step) {
>             q = q + (0.9 * clear) * kRays[k];
>             const FaceSetSample there = eval(q, {query.hierarchy, false, false});
>             if (there.lower_ok && there.upper_ok) {
>               sign = there.value.lo() > 0.0 ? 1 : (there.value.hi() < 0.0 ? -1 : 0);
>             }
>             clear = there.clear;
>           }
>         }
>         out.sign_by = sign != 0 && out.sign_by == SignBy::None ? SignBy::Walk : out.sign_by;
>       }
>     }
>   }
>   out.value = sign > 0 ? Interval(a, b) : (sign < 0 ? Interval(-b, -a) : Interval(-b, b));
>   if (!d.info.closed) {
>     out.value = Interval(std::max(a, 0.0), b);  // no inside: the plain distance to the faces
>   }
>
>   // A face that is not evaluated may be nearer than everything found. Then nothing is promised.
>   const bool shadowed = dark <= b;
>   out.lower_ok = out.upper_ok = d.info.closed && !shadowed;
>   // Without an inside there is no solid whose surface the point could be the nearest of.
>   out.has_closest = d.info.closed && !shadowed;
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
- [[FaceSetin_trim()]] - `contains` [EXTRACTED]
- [[FaceSetinfo()]] - `contains` [EXTRACTED]
- [[FaceSetinside_by_rays()]] - `contains` [EXTRACTED]
- [[FaceSetunevaluated()]] - `contains` [EXTRACTED]
- [[Hit]] - `contains` [EXTRACTED]
- [[Scratch_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[box_distance()]] - `contains` [EXTRACTED]
- [[by_rays()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[edge_sign()]] - `contains` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[finish_hit()]] - `contains` [EXTRACTED]
- [[hit_face()]] - `contains` [EXTRACTED]
- [[near_of()_1]] - `contains` [EXTRACTED]
- [[ray_may_meet()]] - `contains` [EXTRACTED]
- [[scratch_for()]] - `contains` [EXTRACTED]
- [[sign_of()]] - `contains` [EXTRACTED]
- [[try_edges()]] - `contains` [EXTRACTED]
- [[vector_110]] - `imports` [EXTRACTED]
- [[vertex_sign()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17
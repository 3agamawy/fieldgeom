---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 306"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_306
---

# recognise.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/feature/recognise.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp) · 680 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (680 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/feature/recognise.h"
>
> #include <algorithm>
> #include <cmath>
> #include <map>
> #include <numbers>
> #include <utility>
>
> namespace fg::feature {
> namespace {
>
> using brep::Tri;
>
> constexpr double kTurn = 2.0 * std::numbers::pi;
> constexpr int kSectors = 72;  // 5 degrees each
> constexpr int kAround = 8;    // places round a rim
> // Samples are turned off the seams that files like to put at angle 0.
> constexpr double kOffSeam = 0.37;
>
> // One round surface: at the point o + w z of its axis its radius is r0 + k w.
> struct Round {
>   Vec3 o;
>   Vec3 z;
>   Vec3 x;  // square to z: angles are counted from it, towards y
>   Vec3 y;
>   double r0 = 0.0;
>   double k = 0.0;
>   double radius(double w) const { return r0 + k * w; }
>   double along(const Vec3& p) const { return dot(p - o, z); }
>   double off_axis(const Vec3& p) const {
>     const Vec3 d = p - o;
>     return norm(d - dot(d, z) * z);
>   }
>   Vec3 on_axis(double w) const { return o + w * z; }
>   Vec3 at(double w, double rho, double angle) const {
>     return o + w * z + rho * (std::cos(angle) * x + std::sin(angle) * y);
>   }
> };
>
> bool round_of(const brep::Surface& s, Round& out) {
>   if (s.kind != brep::SurfaceKind::Cylinder && s.kind != brep::SurfaceKind::Cone) return false;
>   out.o = s.frame.origin;
>   out.z = s.frame.z;
>   out.x = s.frame.x;
>   out.y = s.frame.y;
>   out.r0 = s.params[0];
>   out.k = s.kind == brep::SurfaceKind::Cone ? std::tan(s.params[1]) : 0.0;
>   return std::isfinite(out.r0) && std::isfinite(out.k) && out.r0 >= 0.0;
> }
>
> // The other's slope, counted along a's axis.
> double slope_along(const Round& a, const Round& b) { return dot(a.z, b.z) < 0.0 ? -b.k : b.k; }
>
> bool same_axis(const Round& a, const Round& b, double tol) {
>   return norm(cross(a.z, b.z)) <= 1e-7 && a.off_axis(b.o) <= tol;
> }
>
> bool same_round(const Round& a, const Round& b, double tol) {
>   if (!same_axis(a, b, tol)) return false;
>   if (std::abs(a.k - slope_along(a, b)) > 1e-9 * (1.0 + std::abs(a.k))) return false;
>   return std::abs(a.radius(a.along(b.o)) - b.r0) <= tol;
> }
>
> struct Rim {
>   double w = 0.0;     // where on the axis
>   double span = 0.0;  // the angle its edges cover together
>   std::vector<std::uint32_t> edges;
>   std::vector<std::uint32_t> beyond;  // the faces on the other side
> };
>
> struct Wall {
>   Round round;
>   bool material = false;
>   bool exact = true;
>   std::vector<std::uint32_t> faces;
>   std::vector<Rim> rims;            // by w
>   std::uint32_t other_borders = 0;  // border edges that are not circles about the axis
>   double lo = 0.0;                  // the reach of its vertices along the axis
>   double hi = 0.0;
>   bool has_reach = false;
>   double covered = 0.0;      // 0 to 1: the least of three heights
>   double covered_mid = 0.0;  // at the middle height
>   bool whole = false;
>   bool to_apex = false;  // a cone with one rim that runs to its apex
>   RoundEnd end_lo = RoundEnd::Other;
>   RoundEnd end_hi = RoundEnd::Other;
>   std::uint32_t joined_lo = kNoFeature;  // the wall at that end, when it is one
>   std::uint32_t joined_hi = kNoFeature;
> };
>
> class Reader {
>  public:
>   Reader(const brep::Model& model, std::uint32_t solid, const brep::FaceSet& set)
>       : model_(model), set_(set) {
>     const Box3& b = set.info().bounds;
>     const double size = norm(b.hi - b.lo);
>     tol_ = std::max(4.0 * set.info().tolerance, 1e-7 * (1.0 + (std::isfinite(size) ? size : 1.0)));
>     if (solid < model.solids.size()) {
>       for (const brep::Shell& shell : model.solids[solid].shells) {
>         faces_.insert(faces_.end(), shell.faces.begin(), shell.faces.end());
>       }
>     }
>     std::sort(faces_.begin(), faces_.end());
>     faces_.erase(std::unique(faces_.begin(), faces_.end()), faces_.end());
>   }
>
>   RoundFeatures read() {
>     group();
>     for (std::uint32_t g = 0; g < walls_.size(); ++g) borders(g);
>     for (std::uint32_t g = 0; g < walls_.size(); ++g) cover(g);
>     for (std::uint32_t g = 0; g < walls_.size(); ++g) ends(g);
>     RoundFeatures out;
>     out.list.resize(walls_.size());
>     for (std::uint32_t g = 0; g < walls_.size(); ++g) out.list[g] = name(g);
>     // A countersink is as good as its hole.
>     for (RoundFeature& f : out.list) {
>       if (f.kind != RoundKind::Countersink || f.of == kNoFeature) continue;
>       if (f.state == Recognition::Recognized && out.list[f.of].state != Recognition::Recognized) {
>         f.state = Recognition::Ambiguous;
>         f.reason = "the hole it belongs to is not recognized";
>       }
>     }
>     for (std::uint32_t g = 0; g < walls_.size(); ++g) side(g, out.list[g]);
>     for (const RoundFeature& f : out.list) {
>       out.recognized += f.state == Recognition::Recognized ? 1 : 0;
>       out.ambiguous += f.state == Recognition::Ambiguous ? 1 : 0;
>       out.unsupported += f.state == Recognition::Unsupported ? 1 : 0;
>     }
>     out.asked = asked_;
>     return out;
>   }
>
>  private:
>   // ---- 1. the faces of one round surface that face the same way are one wall
>   void group() {
>     for (const std::uint32_t f : faces_) {
>       if (f >= model_.faces.size()) continue;
>       const brep::Face& face = model_.faces[f];
>       if (face.surface >= model_.surfaces.size()) continue;
>       Round round;
>       if (!round_of(model_.surfaces[face.surface], round)) continue;
>       const bool material = face.same_sense != set_.info().inside_out;
>       std::uint32_t g = 0;
>       for (; g < walls_.size(); ++g) {
>         if (walls_[g].material == material && same_round(walls_[g].round, round, tol_)) break;
>       }
>       if (g == walls_.size()) {
>         walls_.push_back({});
>         walls_[g].round = round;
>         walls_[g].material = material;
>       }
>       walls_[g].faces.push_back(f);
>       walls_[g].exact = walls_[g].exact && brep::is_exact(model_, face);
>       wall_of_[f] = g;
>     }
>     for (const std::uint32_t f : faces_) {
>       if (f >= model_.faces.size()) continue;
>       for (const brep::Loop& loop : model_.faces[f].loops) {
>         for (const brep::CoEdge& c : loop.coedges) users_[c.edge].push_back(f);
>       }
>     }
>   }
>
>   // ---- 2. the borders of a wall: rims, and whatever else cuts it
>   void borders(std::uint32_t g) {
>     Wall& wall = walls_[g];
>     const Round& round = wall.round;
>     std::map<std::uint32_t, std::uint32_t> uses;  // edge -> uses by the wall's own faces
>     const auto reach = [&](std::uint32_t vertex) {
>       if (vertex >= model_.vertices.size()) return;
>       const double w = round.along(model_.vertices[vertex].point);
>       wall.lo = wall.has_reach ? std::min(wall.lo, w) : w;
>       wall.hi = wall.has_reach ? std::max(wall.hi, w) : w;
>       wall.has_reach = true;
>     };
>     for (const std::uint32_t f : wall.faces) {
>       for (const brep::Loop& loop : model_.faces[f].loops) {
>         if (loop.coedges.empty()) reach(loop.vertex);
>         for (const brep::CoEdge& c : loop.coedges) {
>           ++uses[c.edge];
>           if (c.edge < model_.edges.size()) {
>             reach(model_.edges[c.edge].v0);
>             reach(model_.edges[c.edge].v1);
>           }
>         }
>       }
>     }
>     for (const auto& [e, count] : uses) {
>       if (count != 1) continue;  // a seam, or the line between two faces of the wall
>       double w = 0.0;
>       double span = 0.0;
>       if (!rim(round, e, w, span)) {
>         ++wall.other_borders;
>         continue;
>       }
>       auto at = std::find_if(wall.rims.begin(), wall.rims.end(),
>                              [&](const Rim& r) { return std::abs(r.w - w) <= tol_; });
>       if (at == wall.rims.end()) {
>         wall.rims.push_back({});
>         at = wall.rims.end() - 1;
>         at->w = w;
>       }
>       at->span += span;
>       at->edges.push_back(e);
>       for (const std::uint32_t f : users_[e]) {
>         const auto own = wall_of_.find(f);
>         if (own != wall_of_.end() && own->second == g) continue;
>         if (std::find(at->beyond.begin(), at->beyond.end(), f) == at->beyond.end()) {
>           at->beyond.push_back(f);
>         }
>       }
>     }
>     std::sort(wall.rims.begin(), wall.rims.end(),
>               [](const Rim& a, const Rim& b) { return a.w < b.w; });
>     for (Rim& r : wall.rims) std::sort(r.beyond.begin(), r.beyond.end());
>   }
>
>   // Is the edge a circle about the wall's axis, on the wall? Then where, and how far round.
>   bool rim(const Round& round, std::uint32_t e, double& w, double& span) const {
>     if (e >= model_.edges.size()) return false;
>     const brep::Edge& edge = model_.edges[e];
>     if (edge.curve >= model_.curves.size()) return false;
>     const brep::Curve& c = model_.curves[edge.curve];
>     if (c.kind != brep::CurveKind::Circle) return false;
>     if (norm(cross(c.frame.z, round.z)) > 1e-7) return false;
>     if (round.off_axis(c.frame.origin) > tol_) return false;
>     w = round.along(c.frame.origin);
>     if (std::abs(c.params[0] - round.radius(w)) > tol_) return false;
>     if (edge.v0 == edge.v1) {
>       span = kTurn;
>       return true;
>     }
>     if (edge.v0 >= model_.vertices.size() || edge.v1 >= model_.vertices.size()) return false;
>     const auto angle = [&](std::uint32_t v) {
>       const Vec3 d = model_.vertices[v].point - c.frame.origin;
>       return std::atan2(dot(d, c.frame.y), dot(d, c.frame.x));
>     };
>     span = edge.same_sense ? angle(edge.v1) - angle(edge.v0) : angle(edge.v0) - angle(edge.v1);
>     while (span <= 1e-12) span += kTurn;
>     while (span > kTurn) span -= kTurn;
>     return true;
>   }
>
>   // Is the point, which lies on the surface of these faces, inside one of them?
>   bool on(const std::vector<std::uint32_t>& faces, const Vec3& p) {
>     bool maybe = false;
>     for (const std::uint32_t f : faces) {
>       ++asked_;
>       const Tri t = set_.in_trim(f, p);
>       if (t == Tri::Yes) return true;
>       maybe = maybe || t == Tri::Maybe;
>     }
>     if (!maybe) return false;
>     // Too near to a border of a face to tell from the face alone: the solid's field says whether
>     // the surface is there, and which face it is.
>     ++asked_;
>     const brep::FaceSetSample s = set_.eval(p);
>     if (!s.lower_ok || !s.upper_ok) return false;
>     if (s.value.lo() > tol_ || s.value.hi() < -tol_) return false;
>     return std::find(faces.begin(), faces.end(), s.face) != faces.end();
>   }
>
>   // ---- 3. how much of the way round the wall goes, and whether it is whole
>   void cover(std::uint32_t g) {
>     Wall& wall = walls_[g];
>     const Round& round = wall.round;
>     if (!wall.has_reach || !(wall.hi - wall.lo > tol_)) {
>       // A wall without two heights: a cone written with its base circle alone runs to its apex.
>       if (wall.rims.size() == 1 && round.k != 0.0) {
>         const double apex = -round.r0 / round.k;
>         wall.lo = std::min(wall.rims[0].w, apex);
>         wall.hi = std::max(wall.rims[0].w, apex);
>         wall.has_reach = true;
>       } else {
>         return;
>       }
>     }
>     double least = 1.0;
>     for (const double share : {0.25, 0.5, 0.75}) {
>       const double w = wall.lo + share * (wall.hi - wall.lo);
>       const double rho = round.radius(w);
>       if (!(rho > tol_)) continue;
>       int there = 0;
>       for (int i = 0; i < kSectors; ++i) {
>         there += on(wall.faces, round.at(w, rho, (i + kOffSeam) * kTurn / kSectors)) ? 1 : 0;
>       }
>       least = std::min(least, static_cast<double>(there) / kSectors);
>       if (share == 0.5) wall.covered_mid = static_cast<double>(there) / kSectors;
>     }
>     wall.covered = least;
>     bool full_rims = true;
>     for (const Rim& r : wall.rims) full_rims = full_rims && std::abs(r.span - kTurn) <= 1e-6;
>     wall.whole = wall.exact && wall.other_borders == 0 && full_rims && wall.covered == 1.0;
>     if (wall.whole && wall.rims.size() == 1 && round.k != 0.0) {
>       // One rim: the other end must be the apex.
>       const double apex = -round.r0 / round.k;
>       const double w = wall.rims[0].w + 0.9 * (apex - wall.rims[0].w);
>       wall.to_apex = on(wall.faces, round.at(w, round.radius(w), kOffSeam));
>       wall.whole = wall.to_apex;
>       if (wall.to_apex) {
>         wall.lo = std::min(wall.rims[0].w, apex);
>         wall.hi = std::max(wall.rims[0].w, apex);
>       }
>     } else if (wall.whole && wall.rims.size() != 2) {
>       wall.whole = false;
>     }
>   }
>
>   // ---- 4. what is at each end of a whole wall
>   void ends(std::uint32_t g) {
>     Wall& wall = walls_[g];
>     if (!wall.whole) return;
>     if (wall.to_apex) {
>       const double apex = -wall.round.r0 / wall.round.k;
>       const bool apex_low = apex < wall.rims[0].w;
>       RoundEnd& at_rim = apex_low ? wall.end_hi : wall.end_lo;
>       std::uint32_t& joined = apex_low ? wall.joined_hi : wall.joined_lo;
>       (apex_low ? wall.end_lo : wall.end_hi) = RoundEnd::Apex;
>       at_rim = end(g, wall.rims[0], apex_low, joined);
>       return;
>     }
>     wall.end_lo = end(g, wall.rims[0], false, wall.joined_lo);
>     wall.end_hi = end(g, wall.rims[1], true, wall.joined_hi);
>   }
>
>   RoundEnd end(std::uint32_t g, const Rim& rim, bool upper, std::uint32_t& joined) {
>     const Wall& wall = walls_[g];
>     const Round& round = wall.round;
>     if (rim.beyond.empty()) return RoundEnd::Other;
>     // Another wall on the same axis?
>     bool all_walls = true;
>     std::uint32_t other = kNoFeature;
>     for (const std::uint32_t f : rim.beyond) {
>       const auto found = wall_of_.find(f);
>       if (found == wall_of_.end() || (other != kNoFeature && found->second != other)) {
>         all_walls = false;
>         break;
>       }
>       other = found->second;
>     }
>     if (all_walls && other != kNoFeature) {
>       const Wall& next = walls_[other];
>       if (!same_axis(round, next.round, tol_) || next.material != wall.material) {
>         return RoundEnd::Other;
>       }
>       joined = other;
>       const double slope = slope_along(round, next.round);
>       if (slope == 0.0) return RoundEnd::Wall;
>       return (slope > 0.0) == upper ? RoundEnd::Widens : RoundEnd::Narrows;
>     }
>     // Flat faces square to the axis?
>     for (const std::uint32_t f : rim.beyond) {
>       const brep::Face& face = model_.faces[f];
>       if (face.surface >= model_.surfaces.size()) return RoundEnd::Other;
>       const brep::Surface& s = model_.surfaces[face.surface];
>       if (s.kind != brep::SurfaceKind::Plane) return RoundEnd::Other;
>       if (norm(cross(s.frame.z, round.z)) > 1e-7) return RoundEnd::Other;
>     }
>     const double rho = round.radius(rim.w);
>     const double step = std::min(std::max(0.02 * rho, 64.0 * tol_), 0.5 * rho);
>     int inside = 0;
>     int outside = 0;
>     for (int i = 0; i < kAround; ++i) {
>       const double angle = (i + kOffSeam) * kTurn / kAround;
>       inside += on(rim.beyond, round.at(rim.w, rho - step, angle)) ? 1 : 0;
>       outside += on(rim.beyond, round.at(rim.w, rho + step, angle)) ? 1 : 0;
>     }
>     if (outside > 0 && inside == 0) return RoundEnd::Open;
>     if (inside == 0 || outside > 0) return RoundEnd::Other;
>     if (inside < kAround) return RoundEnd::Step;
>     // The flat face is inside the rim all round. Does it fill it?
>     if (!on(rim.beyond, round.on_axis(rim.w))) return RoundEnd::Step;
>     for (int i = 0; i < kAround; ++i) {
>       if (!on(rim.beyond, round.at(rim.w, 0.5 * rho, (i + kOffSeam) * kTurn / kAround))) {
>         return RoundEnd::Step;
>       }
>     }
>     return RoundEnd::Flat;
>   }
>
>   // ---- 5. what the wall is
>   RoundFeature name(std::uint32_t g) const {
>     const Wall& wall = walls_[g];
>     const Round& round = wall.round;
>     const bool cone = round.k != 0.0;
>     RoundFeature f;
>     f.material = wall.material;
>     f.faces = wall.faces;
>     f.round = wall.covered_mid;
>     f.from = round.on_axis(wall.lo);
>     f.to = round.on_axis(wall.hi);
>     f.radius = round.radius(wall.lo);
>     f.radius_to = round.radius(wall.hi);
>     f.end_from = wall.end_lo;
>     f.end_to = wall.end_hi;
>     if (wall.whole && wall.rims.size() == 2) {
>       f.faces_from = wall.rims[0].beyond;
>       f.faces_to = wall.rims[1].beyond;
>     } else if (wall.whole && wall.to_apex) {
>       const bool apex_low = -round.r0 / round.k < wall.rims[0].w;
>       (apex_low ? f.faces_to : f.faces_from) = wall.rims[0].beyond;
>     }
>     std::uint32_t joined_from = wall.joined_lo;
>     std::uint32_t joined_to = wall.joined_hi;
>     const auto turn = [&] {
>       std::swap(f.from, f.to);
>       std::swap(f.radius, f.radius_to);
>       std::swap(f.end_from, f.end_to);
>       std::swap(f.faces_from, f.faces_to);
>       std::swap(joined_from, joined_to);
>     };
>     const auto no = [&](RoundKind kind, Recognition state, std::string reason) {
>       f.kind = kind;
>       f.state = state;
>       f.reason = std::move(reason);
>       return f;
>     };
>     const RoundKind plain = cone            ? RoundKind::Cone
>                             : wall.material ? RoundKind::Boss
>                                             : RoundKind::Hole;
>     if (!wall.exact) {
>       return no(plain, Recognition::Unsupported, "a face of the wall could not be read exactly");
>     }
>     if (!wall.whole) {
>       // Two whole rims and more borders between them: something crosses the wall. This comes
>       // first, because the openings also take away from the way round.
>       int full = 0;
>       for (const Rim& r : wall.rims) full += std::abs(r.span - kTurn) <= 1e-6 ? 1 : 0;
>       if (full == 2 && wall.rims.size() == 2 && wall.other_borders > 0) {
>         return no(plain, Recognition::Ambiguous,
>                   "another feature crosses the wall: it has openings besides its two ends");
>       }
>       if (wall.covered_mid < 1.0) {
>         const int degrees = static_cast<int>(std::lround(wall.covered_mid * 360.0));
>         return no(RoundKind::RoundWall, Recognition::Unsupported,
>                   "the wall goes about " + std::to_string(degrees) +
>                       " of 360 degrees round: a rounded corner or the end of a slot, not a " +
>                       (wall.material ? "boss" : "hole"));
>       }
>       return no(plain, Recognition::Unsupported,
>                 "an end of the wall is not a circle square to its axis: it meets a face that is "
>                 "not flat, or it runs out at an angle");
>     }
>     if (cone) {
>       if (f.radius > f.radius_to) turn();  // from the narrow end to the wide one
>       if (wall.material) {
>         return no(RoundKind::Cone, Recognition::Unsupported,
>                   "a conical face of the material: a chamfer or a taper");
>       }
>       if (f.end_from == RoundEnd::Wall && f.end_to == RoundEnd::Open) {
>         f.kind = RoundKind::Countersink;
>         f.state = Recognition::Recognized;
>         f.of = joined_from;
>         return f;
>       }
>       if (f.end_from == RoundEnd::Wall && f.end_to == RoundEnd::Wall) {
>         f.kind = RoundKind::Seat;
>         f.state = Recognition::Recognized;
>         f.of = joined_from;
>         return f;
>       }
>       if (f.end_from == RoundEnd::Apex || f.end_from == RoundEnd::Flat) {
>         return no(RoundKind::Cone, Recognition::Unsupported,
>                   "the conical end of a hole: a drilled point");
>       }
>       return no(RoundKind::Cone, Recognition::Unsupported,
>                 "a conical wall that is neither a countersink nor a seat");
>     }
>     const auto open = [](RoundEnd e) { return e == RoundEnd::Open || e == RoundEnd::Widens; };
>     const auto has = [&](RoundEnd e) { return f.end_from == e || f.end_to == e; };
>     if (!wall.material) {
>       f.kind = RoundKind::Hole;
>       if (open(f.end_from) && open(f.end_to)) {
>         f.through = true;
>         f.state = Recognition::Recognized;
>         return f;
>       }
>       if (open(f.end_from) && f.end_to == RoundEnd::Flat) turn();
>       if (f.end_from == RoundEnd::Flat && open(f.end_to)) {
>         f.state = Recognition::Recognized;
>         return f;
>       }
>       if (open(f.end_from) && !open(f.end_to)) turn();  // the open end last, as for a blind hole
>       if (has(RoundEnd::Step)) {
>         return no(RoundKind::Hole, Recognition::Unsupported,
>                   "its floor is not one flat face: a step or a smaller hole lies in it");
>       }
>       if (has(RoundEnd::Narrows)) {
>         return no(RoundKind::Hole, Recognition::Unsupported,
>                   "it ends in a cone, not in a flat floor: a drilled point or a taper");
>       }
>       if (f.end_from == RoundEnd::Flat && f.end_to == RoundEnd::Flat) {
>         return no(RoundKind::Hole, Recognition::Unsupported,
>                   "it is closed at both ends: a cavity, not a hole");
>       }
>       return no(RoundKind::Hole, Recognition::Unsupported,
>                 "an end is not on a flat face square to its axis");
>     }
>     f.kind = RoundKind::Boss;
>     if (f.end_from == RoundEnd::Flat && f.end_to == RoundEnd::Open) turn();
>     if (f.end_from == RoundEnd::Open && f.end_to == RoundEnd::Flat) {
>       f.state = Recognition::Recognized;  // it stands on a face and its top is free
>       return f;
>     }
>     if (f.end_from == RoundEnd::Open && f.end_to == RoundEnd::Open) {
>       return no(RoundKind::Boss, Recognition::Unsupported,
>                 "it joins two faces: a post between them, not a boss with a free end");
>     }
>     if (f.end_from == RoundEnd::Flat && f.end_to == RoundEnd::Flat) {
>       return no(RoundKind::Boss, Recognition::Unsupported,
>                 "both of its ends are free: a round body, not a boss on a face");
>     }
>     if (has(RoundEnd::Step)) {
>       return no(RoundKind::Boss, Recognition::Unsupported,
>                 "an end is not one flat face: a step, or something stands on it or is cut into it");
>     }
>     if (has(RoundEnd::Widens) || has(RoundEnd::Narrows)) {
>       return no(RoundKind::Boss, Recognition::Unsupported,
>                 "it runs into a cone: a chamfered or tapered body");
>     }
>     return no(RoundKind::Boss, Recognition::Unsupported,
>               "an end is not on a flat face square to its axis");
>   }
>
>   // ---- 6. the side of the material, asked of the field
>   void side(std::uint32_t g, RoundFeature& f) {
>     const Wall& wall = walls_[g];
>     const Round& round = wall.round;
>     if (!wall.has_reach || !wall.exact) return;
>     const double w = 0.5 * (wall.lo + wall.hi);
>     const double rho = round.radius(w);
>     if (!(rho > tol_)) return;
>     const double step = std::min(std::max(16.0 * tol_, 1e-4 * rho), 0.25 * rho);
>     for (int i = 0; i < kSectors; ++i) {
>       const double angle = (i + kOffSeam) * kTurn / kSectors;
>       if (!on(wall.faces, round.at(w, rho, angle))) continue;
>       asked_ += 2;
>       const brep::FaceSetSample in = set_.eval(round.at(w, rho - step, angle));
>       const brep::FaceSetSample out = set_.eval(round.at(w, rho + step, angle));
>       const auto solid = [](const brep::FaceSetSample& s) {
>         return s.upper_ok && s.value.hi() < 0.0 ? 1 : s.lower_ok && s.value.lo() > 0.0 ? -1 : 0;
>       };
>       const int inner = solid(in);
>       const int outer = solid(out);
>       if (inner == 0 || outer == 0) return;  // the field cannot tell here: the file stands
>       const bool field_says_material = inner > 0 && outer < 0;
>       const bool field_says_void = inner < 0 && outer > 0;
>       if ((wall.material && field_says_material) || (!wall.material && field_says_void)) return;
>       if (f.state == Recognition::Recognized) f.state = Recognition::Ambiguous;
>       f.reason = "the side of the material in the file and the sign of the field disagree";
>       return;
>     }
>   }
>
>   const brep::Model& model_;
>   const brep::FaceSet& set_;
>   double tol_ = 0.0;
>   std::vector<std::uint32_t> faces_;                           // of the solid, increasing
>   std::vector<Wall> walls_;                                    // in the order of their lowest face
>   std::map<std::uint32_t, std::uint32_t> wall_of_;             // face -> wall
>   std::map<std::uint32_t, std::vector<std::uint32_t>> users_;  // edge -> the faces that use it
>   std::uint64_t asked_ = 0;
> };
>
> void put(JsonWriter& w, const Vec3& p) {
>   w.begin_array(true).number(p.x).number(p.y).number(p.z).end_array();
> }
>
> void put(JsonWriter& w, const std::vector<std::uint32_t>& list) {
>   w.begin_array(true);
>   for (const std::uint32_t v : list) w.count(v);
>   w.end_array();
> }
>
> }  // namespace
>
> std::string_view round_kind_name(RoundKind k) {
>   switch (k) {
>     case RoundKind::Hole:
>       return "hole";
>     case RoundKind::Countersink:
>       return "countersink";
>     case RoundKind::Seat:
>       return "seat";
>     case RoundKind::Boss:
>       return "boss";
>     case RoundKind::Cone:
>       return "cone";
>     case RoundKind::RoundWall:
>       return "round_wall";
>   }
>   return "round_wall";
> }
>
> std::string_view recognition_name(Recognition r) {
>   switch (r) {
>     case Recognition::Recognized:
>       return "recognized";
>     case Recognition::Ambiguous:
>       return "ambiguous";
>     case Recognition::Unsupported:
>       return "unsupported";
>   }
>   return "unsupported";
> }
>
> std::string_view round_end_name(RoundEnd e) {
>   switch (e) {
>     case RoundEnd::Open:
>       return "open";
>     case RoundEnd::Flat:
>       return "flat";
>     case RoundEnd::Step:
>       return "step";
>     case RoundEnd::Widens:
>       return "widens";
>     case RoundEnd::Narrows:
>       return "narrows";
>     case RoundEnd::Wall:
>       return "wall";
>     case RoundEnd::Apex:
>       return "apex";
>     case RoundEnd::Other:
>       return "other";
>   }
>   return "other";
> }
>
> RoundFeatures recognise(const brep::Model& model, std::uint32_t solid, const brep::FaceSet& set) {
>   return Reader(model, solid, set).read();
> }
>
> void write_json(const RoundFeature& f, JsonWriter& w) {
>   w.begin_object();
>   write_members(f, w);
>   w.end_object();
> }
>
> void write_members(const RoundFeature& f, JsonWriter& w) {
>   w.key("kind").text(round_kind_name(f.kind));
>   w.key("state").text(recognition_name(f.state));
>   w.key("reason").text(f.reason);
>   w.key("material").flag(f.material);
>   w.key("through").flag(f.through);
>   w.key("from");
>   put(w, f.from);
>   w.key("to");
>   put(w, f.to);
>   w.key("radius").number(f.radius);
>   w.key("radius_to").number(f.radius_to);
>   w.key("end_from").text(round_end_name(f.end_from));
>   w.key("end_to").text(round_end_name(f.end_to));
>   w.key("round").number(f.round);
>   w.key("faces");
>   put(w, f.faces);
>   w.key("faces_from");
>   put(w, f.faces_from);
>   w.key("faces_to");
>   put(w, f.faces_to);
>   w.key("of");
>   if (f.of == kNoFeature) {
>     w.null();
>   } else {
>     w.count(f.of);
>   }
> }
>
> void write_json(const RoundFeatures& features, JsonWriter& w) {
>   w.begin_object();
>   w.key("recognized").count(features.recognized);
>   w.key("ambiguous").count(features.ambiguous);
>   w.key("unsupported").count(features.unsupported);
>   w.key("features").begin_array();
>   for (const RoundFeature& f : features.list) write_json(f, w);
>   w.end_array();
>   w.end_object();
> }
>
> }  // namespace fg::feature
> ```
<!-- context:end -->

## Connections
- [[Numbers_2]] - `imports` [EXTRACTED]
- [[Reader_1]] - `contains` [EXTRACTED]
- [[Rim]] - `contains` [EXTRACTED]
- [[Round]] - `contains` [EXTRACTED]
- [[Wall_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[map_20]] - `imports` [EXTRACTED]
- [[put()_5]] - `contains` [EXTRACTED]
- [[recognise()]] - `contains` [EXTRACTED]
- [[recognise.h]] - `imports` [EXTRACTED]
- [[recognition_name()]] - `contains` [EXTRACTED]
- [[round_end_name()]] - `contains` [EXTRACTED]
- [[round_kind_name()]] - `contains` [EXTRACTED]
- [[round_of()]] - `contains` [EXTRACTED]
- [[same_axis()]] - `contains` [EXTRACTED]
- [[same_round()]] - `contains` [EXTRACTED]
- [[slope_along()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[write_json()_1]] - `contains` [EXTRACTED]
- [[write_members()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_306
---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 201"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_201
---

# table.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/boundary/table.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp) · 1,022 lines

Recent commits:

- 2026-12-08 · `835fad907` · Reader: solids that touch themselves, corners written twice and loops written the wrong way round
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table
- 2026-12-07 · `eea70728e` · Boundary: the faces, edges and corners of a designed part

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// How the table is made:
//   1. Every piece of the design is taken apart into whole surfaces. One that several pieces share
//      is kept once.
//   2. Two surfaces meet in curves (curves.h), and a curve is cut where a third one passes through.
//   3. Around the middle of every stretch the formula is asked, between each two surfaces that
//      pass there, whether that is material. A stretch where the material has a corner is an edge.
//   4. The edges of one surface are joined to loops, and the loops to faces.
//   5. The solid must be closed, and the formula must agree with it on both sides of every face of
//      every piece.
```

> [!abstract]- Full source (1,022 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // How the table is made:
> //   1. Every piece of the design is taken apart into whole surfaces. One that several pieces share
> //      is kept once.
> //   2. Two surfaces meet in curves (curves.h), and a curve is cut where a third one passes through.
> //   3. Around the middle of every stretch the formula is asked, between each two surfaces that
> //      pass there, whether that is material. A stretch where the material has a corner is an edge.
> //   4. The edges of one surface are joined to loops, and the loops to faces.
> //   5. The solid must be closed, and the formula must agree with it on both sides of every face of
> //      every piece.
> #include "fieldgeom/boundary/table.h"
>
> #include <algorithm>
> #include <array>
> #include <atomic>
> #include <chrono>
> #include <cmath>
> #include <map>
> #include <mutex>
> #include <numeric>
> #include <random>
> #include <thread>
> #include <tuple>
> #include <unordered_map>
> #include <utility>
>
> #include "curves.h"
> #include "fieldgeom/brep/check.h"
>
> namespace fg::boundary {
>
> // The answers of functions that depend on nothing but the numbers in the key. One that the last
> // call did not need is forgotten.
> struct Memory::Impl {
>   template <class T>
>   struct Kept {
>     std::unordered_map<std::string, T> now;
>     std::unordered_map<std::string, T> before;
>
>     void next() {
>       before = std::move(now);
>       now.clear();
>     }
>     // Null: not known.
>     T* find(const std::string& key) {
>       const auto here = now.find(key);
>       if (here != now.end()) return &here->second;
>       const auto old = before.find(key);
>       if (old == before.end()) return nullptr;
>       T* const out = &(now[key] = std::move(old->second));
>       before.erase(old);
>       return out;
>     }
>   };
>   std::mutex mutex;
>   Kept<std::vector<Curve>> meets;                                  // by two surfaces and a box
>   Kept<std::unordered_map<std::string, std::vector<Split>>> cuts;  // by a curve, then a surface
> };
> Memory::Memory() : impl_(std::make_unique<Impl>()) {}
> Memory::~Memory() = default;
>
> namespace {
>
> void add(std::string& key, double v) { key.append(reinterpret_cast<const char*>(&v), sizeof v); }
> void add(std::string& key, const Vec3& v) {
>   add(key, v.x);
>   add(key, v.y);
>   add(key, v.z);
> }
> void add(std::string& key, const Frame3& f) {
>   for (const Vec3& v : {f.origin, f.x, f.y, f.z}) add(key, v);
> }
> void add(std::string& key, const Carrier& c) {
>   add(key, static_cast<double>(c.kind));
>   add(key, c.f);
>   for (const double v : {c.r, c.big, c.k}) add(key, v);
> }
> std::string key_of(const Curve& k) {
>   std::string key;
>   key.reserve(160 + 24 * k.bezier.size());
>   add(key, static_cast<double>(k.kind));
>   add(key, k.f);
>   for (const double v : {k.a, k.b, k.lo, k.hi, k.closed ? 1.0 : 0.0}) add(key, v);
>   for (const Vec3& p : k.bezier) add(key, p);
>   return key;
> }
>
> using brep::CurveKind;
> using brep::SurfaceKind;
> using compile::LeafKind;
> using compile::Op;
>
> // Places on curves that come this close are one corner.
> constexpr double kCorner = 2e-6;
>
> Box3 grown(const Box3& b, double by) { return {b.lo - Vec3{by, by, by}, b.hi + Vec3{by, by, by}}; }
> bool holds(const Box3& b, const Vec3& p) {
>   return p.x >= b.lo.x && p.x <= b.hi.x && p.y >= b.lo.y && p.y <= b.hi.y && p.z >= b.lo.z &&
>          p.z <= b.hi.z;
> }
> bool overlap(const Box3& a, const Box3& b, Box3& out) {
>   out = {{std::max(a.lo.x, b.lo.x), std::max(a.lo.y, b.lo.y), std::max(a.lo.z, b.lo.z)},
>          {std::min(a.hi.x, b.hi.x), std::min(a.hi.y, b.hi.y), std::min(a.hi.z, b.hi.z)}};
>   return out.lo.x <= out.hi.x && out.lo.y <= out.hi.y && out.lo.z <= out.hi.z;
> }
>
> // A piece of the design is inside where, for one of its groups, every surface has the point on
> // its inner side: sign * value < 0.
> struct Side {
>   std::uint32_t carrier = 0;
>   double sign = 1.0;
>   std::uint32_t face = 0;  // the face of the piece that lies on the surface
>   bool shows = true;       // false: the cut between the parts of a capsule, which is no face
> };
> struct Piece {
>   std::vector<std::vector<Side>> any;
>   Box3 box;
> };
>
> struct Corner {
>   Vec3 p;
>   double slope = -2.0;
> };
>
> // One of the two faces at an edge.
> struct Use {
>   std::uint32_t carrier = 0;
>   bool out = true;      // the surface's normal points out of the material
>   bool forward = true;  // the loop runs along the curve
>   Vec3 probe;           // a point of the face beside the edge
> };
> struct Edge {
>   std::uint32_t curve = 0;
>   double t0 = 0.0, t1 = 0.0;
>   std::uint32_t c0 = 0, c1 = 0;
>   std::array<Use, 2> use;
> };
> struct Half {
>   std::uint32_t edge = 0;
>   std::uint32_t side = 0;
> };
>
> class Builder {
>  public:
>   Builder(const compile::Program& design, unsigned threads, Memory::Impl* memory)
>       : design_(design), threads_(std::max(1U, threads)), memory_(memory) {}
>
>   void run(Table& out) {
>     if (design_.tape.empty()) throw Refused{"the design is empty"};
>     for (std::uint32_t i = 0; i < design_.leaves.size(); ++i) take_apart(design_.leaves[i]);
>     for (const compile::Instr& i : design_.tape) {
>       if (i.op == Op::Offset) throw Refused{"the design has an offset"};
>       if (i.op != Op::Leaf && i.op != Op::Min && i.op != Op::Max && i.op != Op::Neg) {
>         throw Refused{"the design has an operation that is not known here"};
>       }
>     }
>     if (!design_.bounds.is_finite()) throw Refused{"the shape has no end"};
>     users();
>     curves();
>     stretches();
>     merge();
>     faces();
>     finish(out);
>   }
>
>  private:
>   // ---------------------------------------------------------------------- 1. the surfaces
>   Side side(Carrier c, double sign, std::uint32_t face, bool shows = true) {
>     double turned = 1.0;
>     for (std::uint32_t i = 0; i < carriers_.size(); ++i) {
>       if (same(carriers_[i], c, turned)) return {i, sign * turned, face, shows};
>     }
>     carriers_.push_back(c);
>     return {static_cast<std::uint32_t>(carriers_.size() - 1), sign, face, shows};
>   }
>
>   void take_apart(const compile::Leaf& leaf) {
>     const IAffine& m = leaf.place.to_local;
>     const auto row = [&](int i) { return Vec3{m.m[i][0].mid(), m.m[i][1].mid(), m.m[i][2].mid()}; };
>     const double s = 1.0 / norm(row(0));  // one mm of the piece is this long in the world
>     const Frame3 f{-(s * s) * (m.c.x.mid() * row(0) + m.c.y.mid() * row(1) + m.c.z.mid() * row(2)),
>                    s * row(0), s * row(1), s * row(2)};
>     const prim::Params& v = leaf.params;
>     const auto flat = [&](const Vec3& direction, double at, std::uint32_t face, bool shows = true) {
>       Carrier c;
>       c.f = frame_about(f.origin + (s * at) * direction, direction);
>       return side(c, 1.0, face, shows);
>     };
>     const auto round = [&](SurfaceKind kind, double up, double r, double big = 0.0) {
>       Carrier c;
>       c.kind = kind;
>       c.f = f;
>       c.f.origin = f.origin + (s * up) * f.z;
>       c.r = s * r;
>       c.big = s * big;
>       return c;
>     };
>     Piece piece;
>     piece.box = grown(leaf.bounds, 1e-6);
>     switch (leaf.kind) {
>       case LeafKind::Plane: {
>         const double len = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
>         piece.any = {{flat(unit(rotate(f, Vec3{v[0], v[1], v[2]})), v[3] / len, 0)}};
>         break;
>       }
>       case LeafKind::Box:
>         piece.any = {{flat(-f.x, v[0], 0), flat(f.x, v[0], 1), flat(-f.y, v[1], 2),
>                       flat(f.y, v[1], 3), flat(-f.z, v[2], 4), flat(f.z, v[2], 5)}};
>         break;
>       case LeafKind::Cylinder:
>         piece.any = {{side(round(SurfaceKind::Cylinder, 0.0, v[0]), 1.0, 0), flat(-f.z, v[1], 1),
>                       flat(f.z, v[1], 2)}};
>         break;
>       case LeafKind::Capsule:
>         piece.any = {{side(round(SurfaceKind::Cylinder, 0.0, v[0]), 1.0, 0),
>                       flat(-f.z, v[1], 1, false), flat(f.z, v[1], 2, false)},
>                      {side(round(SurfaceKind::Sphere, -v[1], v[0]), 1.0, 1)},
>                      {side(round(SurfaceKind::Sphere, v[1], v[0]), 1.0, 2)}};
>         break;
>       case LeafKind::Cone: {
>         // From the smaller end, with z towards the larger one.
>         const bool up = v[1] > v[0];
>         Carrier c = round(SurfaceKind::Cone, up ? -v[2] : v[2], std::min(v[0], v[1]));
>         c.k = std::fabs(v[1] - v[0]) / (2.0 * v[2]);
>         if (!up) {
>           c.f.y = -c.f.y;
>           c.f.z = -c.f.z;
>         }
>         if (c.k < kSame) {
>           c.kind = SurfaceKind::Cylinder;
>           c.k = 0.0;
>         }
>         piece.any = {{side(c, 1.0, 0), flat(-f.z, v[2], 1), flat(f.z, v[2], 2)}};
>         break;
>       }
>       case LeafKind::Sphere:
>         piece.any = {{side(round(SurfaceKind::Sphere, 0.0, v[0]), 1.0, 0)}};
>         break;
>       case LeafKind::Torus:
>         piece.any = {{side(round(SurfaceKind::Torus, 0.0, v[1], v[0]), 1.0, 0)}};
>         break;
>       default:
>         throw Refused{"the design holds an imported solid"};
>     }
>     pieces_.push_back(std::move(piece));
>   }
>
>   void users() {
>     users_.resize(carriers_.size());
>     for (std::uint32_t i = 0; i < pieces_.size(); ++i) {
>       for (const std::vector<Side>& group : pieces_[i].any) {
>         for (const Side& s : group) {
>           if (users_[s.carrier].empty() || users_[s.carrier].back() != i) {
>             users_[s.carrier].push_back(i);
>           }
>         }
>       }
>     }
>   }
>   // Can the surface matter at p? Only where one of its pieces is.
>   bool matters(std::uint32_t carrier, const Vec3& p, double near) const {
>     return std::any_of(users_[carrier].begin(), users_[carrier].end(),
>                        [&](std::uint32_t i) { return holds(grown(pieces_[i].box, near), p); });
>   }
>
>   bool in_piece(const Piece& piece, const Vec3& p) const {
>     if (!holds(piece.box, p)) return false;
>     return std::any_of(piece.any.begin(), piece.any.end(), [&](const std::vector<Side>& group) {
>       return std::all_of(group.begin(), group.end(), [&](const Side& s) {
>         return s.sign * value(carriers_[s.carrier], p) < 0.0;
>       });
>     });
>   }
>
>   // What the formula says: is p material?
>   bool inside(const Vec3& p) { return inside(p, truth_); }
>   bool inside(const Vec3& p, std::vector<char>& truth) const {
>     truth.resize(design_.tape.size());
>     for (std::size_t i = 0; i < design_.tape.size(); ++i) {
>       const compile::Instr& in = design_.tape[i];
>       switch (in.op) {
>         case Op::Leaf:
>           truth[i] = in_piece(pieces_[in.a], p) ? 1 : 0;
>           break;
>         case Op::Min:
>           truth[i] = truth[in.a] | truth[in.b];
>           break;
>         case Op::Max:
>           truth[i] = truth[in.a] & truth[in.b];
>           break;
>         default:
>           truth[i] = 1 - truth[in.a];
>           break;
>       }
>     }
>     return truth.back() != 0;
>   }
>
>   // ------------------------------------------------------------------------ 2. the curves
>   std::uint32_t corner(const Vec3& p, double slope) {
>     const auto cell = [](double v) { return static_cast<std::int64_t>(std::floor(v / 1e-3)); };
>     for (int i = 0; i < 8; ++i) {
>       const Vec3 q = p + Vec3{(i & 1) != 0 ? kCorner : -kCorner, (i & 2) != 0 ? kCorner : -kCorner,
>                               (i & 4) != 0 ? kCorner : -kCorner};
>       const auto found = cells_.find({cell(q.x), cell(q.y), cell(q.z)});
>       if (found == cells_.end()) continue;
>       for (const std::uint32_t c : found->second) {
>         if (norm(corners_[c].p - p) > kCorner) continue;
>         // Where a curve passes steeply through a surface, the place is known best.
>         if (slope > corners_[c].slope) corners_[c] = {p, slope};
>         return c;
>       }
>     }
>     corners_.push_back({p, slope});
>     const auto id = static_cast<std::uint32_t>(corners_.size() - 1);
>     cells_[{cell(p.x), cell(p.y), cell(p.z)}].push_back(id);
>     return id;
>   }
>
>   void curves() {
>     std::map<std::vector<std::uint32_t>, std::vector<std::uint32_t>> known;
>     std::vector<Curve> found;
>     for (std::uint32_t a = 0; a < carriers_.size(); ++a) {
>       for (std::uint32_t b = a + 1; b < carriers_.size(); ++b) {
>         // Only where a piece with the one surface and a piece with the other come together.
>         bool any = false;
>         Box3 where{};
>         for (const std::uint32_t i : users_[a]) {
>           for (const std::uint32_t j : users_[b]) {
>             Box3 both;
>             if (!overlap(pieces_[i].box, pieces_[j].box, both)) continue;
>             if (!overlap(both, grown(design_.bounds, 1.0), both)) continue;
>             where = any ? hull(where, both) : both;
>             any = true;
>           }
>         }
>         if (!any) continue;
>         found.clear();
>         meeting(carriers_[a], carriers_[b], where, found);
>         for (Curve& k : found) keep(std::move(k), a, b, known);
>       }
>     }
>   }
>
>   void meeting(const Carrier& a, const Carrier& b, const Box3& where, std::vector<Curve>& found) {
>     if (memory_ == nullptr) {
>       meet(a, b, where, found);
>       return;
>     }
>     std::string key;
>     add(key, a);
>     add(key, b);
>     add(key, where.lo);
>     add(key, where.hi);
>     if (const std::vector<Curve>* const known = memory_->meets.find(key)) {
>       found = *known;
>       return;
>     }
>     meet(a, b, where, found);
>     memory_->meets.now.emplace(std::move(key), found);
>   }
>
>   void keep(Curve k, std::uint32_t a, std::uint32_t b,
>             std::map<std::vector<std::uint32_t>, std::vector<std::uint32_t>>& known) {
>     const bool fitted = k.kind == CurveKind::BSpline;
>     std::array<Vec3, 5> at;
>     for (std::size_t i = 0; i < at.size(); ++i) {
>       at[i] = k.at(k.lo + (k.hi - k.lo) * (0.0913 + 0.2 * static_cast<double>(i)));
>     }
>     for (std::uint32_t c = 0; c < carriers_.size(); ++c) {
>       double off = 0.0;
>       for (const Vec3& p : at) off = std::max(off, std::fabs(value(carriers_[c], p)));
>       if (c == a || c == b || off < (fitted ? 3.0 * kFit : 1e-7)) k.on.push_back(c);
>     }
>     std::vector<std::uint32_t>& others = known[k.on];
>     for (const std::uint32_t o : others) {
>       Curve& old = curves_[o];
>       if (old.kind != k.kind) continue;
>       if (k.kind == CurveKind::Line) {
>         const double t0 = dot(k.at(k.lo) - old.f.origin, old.f.x);
>         const double t1 = dot(k.at(k.hi) - old.f.origin, old.f.x);
>         if (norm(old.at(t0) - k.at(k.lo)) > 1e-6 || norm(old.at(t1) - k.at(k.hi)) > 1e-6) continue;
>         old.lo = std::min({old.lo, t0, t1});
>         old.hi = std::max({old.hi, t0, t1});
>         return;
>       }
>       if (!fitted && norm(old.f.origin - k.f.origin) < 1e-6 && std::fabs(old.a - k.a) < 1e-6 &&
>           std::fabs(old.b - k.b) < 1e-6 && norm(cross(old.f.z, k.f.z)) < 1e-6 &&
>           (k.kind == CurveKind::Circle || norm(cross(old.f.x, k.f.x)) < 1e-6)) {
>         return;
>       }
>     }
>     others.push_back(static_cast<std::uint32_t>(curves_.size()));
>     curves_.push_back(std::move(k));
>   }
>
>   // --------------------------------------------------------------------- 3. the stretches
>   void stretches() {
>     std::vector<Split> splits;
>     std::vector<Vec3> places;
>     for (std::uint32_t n = 0; n < curves_.size(); ++n) {
>       const Curve& k = curves_[n];
>       Box3 box{k.at(k.lo), k.at(k.lo)};
>       const double step = (k.hi - k.lo) / 32.0;
>       for (int i = 1; i <= 32; ++i)
>         box = hull(box, Box3{k.at(k.lo + i * step), k.at(k.lo + i * step)});
>       if (k.kind != CurveKind::Line) box = grown(box, 0.5 * step * k.speed());
>       splits.clear();
>       places.clear();
>       std::unordered_map<std::string, std::vector<Split>>* known = nullptr;
>       if (memory_ != nullptr) {
>         const std::string key = key_of(k);
>         known = memory_->cuts.find(key);
>         if (known == nullptr) known = &memory_->cuts.now[key];
>       }
>       for (std::uint32_t c = 0; c < carriers_.size(); ++c) {
>         if (std::binary_search(k.on.begin(), k.on.end(), c)) continue;
>         Box3 unused;
>         const bool near = std::any_of(users_[c].begin(), users_[c].end(), [&](std::uint32_t i) {
>           return overlap(pieces_[i].box, box, unused);
>         });
>         if (!near) continue;
>         const std::size_t before = splits.size();
>         if (known == nullptr) {
>           crossings(k, k.lo, k.hi, carriers_[c], splits);
>         } else {
>           std::string key;
>           add(key, carriers_[c]);
>           const auto [at, fresh] = known->try_emplace(std::move(key));
>           if (fresh) crossings(k, k.lo, k.hi, carriers_[c], at->second);
>           splits.insert(splits.end(), at->second.begin(), at->second.end());
>         }
>         for (std::size_t i = before; i < splits.size(); ++i) {
>           // Seen from a fitted curve, or along a shallow crossing, a corner is a little off. The
>           // three surfaces themselves have it exactly, and every curve that ends there agrees.
>           Vec3 p = k.at(splits[i].t);
>           if (k.kind == CurveKind::BSpline || splits[i].slope < 0.1) {
>             common_point(carriers_[k.on[0]], carriers_[k.on[1]], carriers_[c], p);
>           }
>           places.push_back(p);
>         }
>       }
>       std::vector<std::pair<double, std::uint32_t>> stops;
>       if (!k.closed || k.kind == CurveKind::BSpline) {
>         stops.emplace_back(k.lo, corner(k.at(k.lo), -1.0));
>         stops.emplace_back(k.hi, corner(k.at(k.hi), -1.0));
>       }
>       for (std::size_t i = 0; i < splits.size(); ++i) {
>         stops.emplace_back(splits[i].t, corner(places[i], splits[i].slope));
>       }
>       std::sort(stops.begin(), stops.end());
>       // One corner can be found several times, a little apart.
>       std::vector<std::pair<double, std::uint32_t>> own;
>       for (const auto& s : stops) {
>         if (own.empty() || own.back().second != s.second ||
>             (s.first - own.back().first) * k.speed() > 0.01) {
>           own.push_back(s);
>         }
>       }
>       if (k.closed && k.kind != CurveKind::BSpline) {
>         if (own.size() > 1 && own.front().second == own.back().second) own.pop_back();
>         if (own.empty()) own.emplace_back(k.lo, corner(k.at(k.lo), -1.0));
>         own.emplace_back(own.front().first + kTurn, own.front().second);
>       }
>       for (std::size_t i = 1; i < own.size(); ++i) {
>         stretch(n, own[i - 1].first, own[i].first, own[i - 1].second, own[i].second);
>       }
>     }
>   }
>
>   void stretch(std::uint32_t n, double t0, double t1, std::uint32_t c0, std::uint32_t c1) {
>     const Curve& k = curves_[n];
>     // The place on the stretch that is farthest from every other surface.
>     double clear = -1.0;
>     double at = t0;
>     for (const double u : {0.5, 0.31, 0.69, 0.17, 0.83, 0.07, 0.93}) {
>       const double t = t0 + u * (t1 - t0);
>       const Vec3 p = k.at(t);
>       double least = 10.0;
>       for (std::uint32_t c = 0; c < carriers_.size(); ++c) {
>         if (std::binary_search(k.on.begin(), k.on.end(), c)) continue;
>         const double v = std::fabs(value(carriers_[c], p));
>         if (v < least && matters(c, p, v)) least = v;
>       }
>       if (least > clear) {
>         clear = least;
>         at = t;
>       }
>     }
>     Vec3 q = k.at(at);
>     const Vec3 along = unit(k.along(at));
>     std::vector<std::uint32_t> here;
>     double s = std::min({0.2 * clear, 0.02 * k.radius(), 0.2, 0.2 * (t1 - t0) * k.speed()});
>     for (const std::uint32_t c : k.on) {
>       if (!matters(c, q, s)) continue;
>       here.push_back(c);
>       s = std::min(s, 0.02 * roundness(carriers_[c], q));
>     }
>     if (here.size() < 2) return;
>     if (k.kind == CurveKind::BSpline) {  // from the fitted curve onto the surfaces themselves
>       for (int i = 0; i < 4; ++i) {
>         for (const std::uint32_t c : here) {
>           q = q - value(carriers_[c], q) * normal(carriers_[c], q);
>         }
>       }
>     }
>     if (s < 1e-7) {
>       // Too small to look around in. It matters only if there is material on one side of it.
>       throw Refused{"surfaces come too close to each other near " + place(q)};
>     }
>     const Frame3 f = frame_about(q, along);
>     const auto dir = [&](double a) { return std::cos(a) * f.x + std::sin(a) * f.y; };
>     struct Sheet {
>       double angle;
>       std::uint32_t carrier;
>     };
>     // Each surface leaves the curve to two sides. The angles are taken at the distance s, not at
>     // the curve itself, so that a surface and another that only touches it come apart.
>     std::vector<Sheet> sheets;
>     for (const std::uint32_t c : here) {
>       const Vec3 normal_here = normal(carriers_[c], q);
>       const Vec3 d = cross(along, normal_here);
>       for (const double way : {1.0, -1.0}) {
>         const double middle = std::atan2(way * dot(d, f.y), way * dot(d, f.x));
>         double lo = middle - 0.5;
>         double hi = middle + 0.5;
>         const bool up = value(carriers_[c], q + s * dir(lo)) > 0.0;
>         if (up == (value(carriers_[c], q + s * dir(hi)) > 0.0)) {
>           throw Refused{"a surface bends too sharply near " + place(q)};
>         }
>         for (int i = 0; i < 60; ++i) {
>           const double m = 0.5 * (lo + hi);
>           ((value(carriers_[c], q + s * dir(m)) > 0.0) == up ? lo : hi) = m;
>         }
>         double angle = 0.5 * (lo + hi);
>         if (angle < 0.0) angle += kTurn;
>         if (angle >= kTurn) angle -= kTurn;
>         sheets.push_back({angle, c});
>       }
>     }
>     std::sort(sheets.begin(), sheets.end(), [](const Sheet& a, const Sheet& b) {
>       return std::tie(a.angle, a.carrier) < std::tie(b.angle, b.carrier);
>     });
>     const std::size_t count = sheets.size();
>     std::vector<char> solid(count);  // between sheet i and the next one
>     for (std::size_t i = 0; i < count; ++i) {
>       const double next = i + 1 < count ? sheets[i + 1].angle : sheets[0].angle + kTurn;
>       solid[i] = inside(q + s * dir(0.5 * (sheets[i].angle + next))) ? 1 : 0;
>     }
>     // Each stretch of material around the curve ends at two sheets. When they are the two halves
>     // of one surface, the face runs on and there is no edge.
>     for (std::size_t i = 0; i < count; ++i) {
>       if (solid[i] == 0 || solid[(i + count - 1) % count] != 0) continue;
>       std::size_t j = i;
>       while (solid[j] != 0) j = (j + 1) % count;
>       if (sheets[i].carrier == sheets[j].carrier) continue;
>       Edge e;
>       e.curve = n;
>       e.t0 = t0;
>       e.t1 = t1;
>       e.c0 = c0;
>       e.c1 = c1;
>       for (const int end : {0, 1}) {
>         const Sheet& sheet = end == 0 ? sheets[i] : sheets[j];
>         const Vec3 away = dir(sheet.angle);
>         const Vec3 air = (end == 0 ? -1.0 : 1.0) * dir(sheet.angle + 0.25 * kTurn);
>         Use& use = e.use[static_cast<std::size_t>(end)];
>         use.carrier = sheet.carrier;
>         use.probe = q + s * away;
>         use.out = dot(air, normal(carriers_[sheet.carrier], use.probe)) > 0.0;
>         use.forward = dot(cross(away, air), along) > 0.0;
>       }
>       edges_.push_back(e);
>     }
>   }
>
>   // A surface that is no face there still cuts a curve. Two stretches that lie between the same
>   // faces, with nothing else at the corner between them, are one edge.
>   void merge() {
>     std::vector<std::uint32_t> ends(corners_.size(), 0);
>     for (const Edge& e : edges_) {
>       ++ends[e.c0];
>       ++ends[e.c1];
>     }
>     const auto follows = [&](const Edge& a, const Edge& b, double turn) {
>       bool same = a.curve == b.curve && a.c1 == b.c0 && ends[a.c1] == 2 && a.t1 == b.t0 + turn;
>       for (std::size_t i = 0; i < 2; ++i) {
>         same = same && a.use[i].carrier == b.use[i].carrier && a.use[i].out == b.use[i].out &&
>                a.use[i].forward == b.use[i].forward;
>       }
>       return same;
>     };
>     std::vector<Edge> out;
>     std::size_t first = 0;  // of the curve at hand
>     const auto close = [&] {
>       if (out.size() < first + 2 || curves_[out.back().curve].kind == CurveKind::BSpline) return;
>       if (!follows(out.back(), out[first], kTurn)) return;
>       out[first].t0 = out.back().t0 - kTurn;
>       out[first].c0 = out.back().c0;
>       out.pop_back();
>     };
>     for (const Edge& e : edges_) {
>       if (!out.empty() && out.back().curve != e.curve) {
>         close();
>         first = out.size();
>       }
>       if (out.size() > first && follows(out.back(), e, 0.0)) {
>         out.back().t1 = e.t1;
>         out.back().c1 = e.c1;
>       } else {
>         out.push_back(e);
>       }
>     }
>     close();
>     edges_ = std::move(out);
>   }
>
>   // ------------------------------------------------------------------------- 4. the faces
>   struct Loop {
>     std::vector<Half> halves;
>   };
>   struct Face {
>     std::uint32_t carrier = 0;
>     bool out = true;
>     std::vector<Loop> loops;
>     Vec3 probe;
>   };
>   const Use& use_of(const Half& h) const { return edges_[h.edge].use[h.side]; }
>   std::uint32_t from(const Half& h) const {
>     return use_of(h).forward ? edges_[h.edge].c0 : edges_[h.edge].c1;
>   }
>   std::uint32_t to(const Half& h) const {
>     return use_of(h).forward ? edges_[h.edge].c1 : edges_[h.edge].c0;
>   }
>   // The way an edge leaves a corner: at its start when the loop runs along it.
>   Vec3 leaving(const Half& h, bool at_start) const {
>     const Edge& e = edges_[h.edge];
>     const Curve& k = curves_[e.curve];
>     const double part = std::min(0.1 * (e.t1 - e.t0), 1e-2 / k.speed());
>     const bool low = use_of(h).forward == at_start;
>     return unit(k.at(low ? e.t0 + part : e.t1 - part) - k.at(low ? e.t0 : e.t1));
>   }
>
>   void faces() {
>     std::map<std::pair<std::uint32_t, bool>, std::vector<Half>> groups;
>     for (std::uint32_t e = 0; e < edges_.size(); ++e) {
>       for (std::uint32_t s = 0; s < 2; ++s) {
>         groups[{edges_[e].use[s].carrier, edges_[e].use[s].out}].push_back({e, s});
>       }
>     }
>     std::vector<char> has_edges(carriers_.size(), 0);
>     for (const auto& [key, halves] : groups) {
>       has_edges[key.first] = 1;
>       split(key.first, key.second, join(key.first, key.second, halves));
>     }
>     // A ball or a ring that nothing cuts.
>     for (std::uint32_t c = 0; c < carriers_.size(); ++c) {
>       const Carrier& k = carriers_[c];
>       if (has_edges[c] != 0 || (k.kind != SurfaceKind::Sphere && k.kind != SurfaceKind::Torus)) {
>         continue;
>       }
>       double clear = 0.0;
>       Vec3 at;
>       for (int i = 0; i < 24; ++i) {
>         const double t = 2.399963 * i;
>         const double z = (i + 0.5) / 12.0 - 1.0;
>         const double flat = std::sqrt(1.0 - z * z);
>         const Vec3 d = flat * std::cos(t) * k.f.x + flat * std::sin(t) * k.f.y;
>         const Vec3 p = k.kind == SurfaceKind::Sphere
>                            ? k.f.origin + k.r * (d + z * k.f.z)
>                            : k.f.origin + k.big * unit(d) + k.r * (flat * unit(d) + z * k.f.z);
>         double least = k.r;
>         for (std::uint32_t o = 0; o < carriers_.size(); ++o) {
>           const double v = o == c ? least : std::fabs(value(carriers_[o], p));
>           if (v < least && matters(o, p, v)) least = v;
>         }
>         if (least > clear) {
>           clear = least;
>           at = p;
>         }
>       }
>       const Vec3 step = 0.1 * clear * normal(k, at);
>       const bool below = inside(at - step);
>       if (below != inside(at + step)) faces_.push_back({c, below, {}, at});
>     }
>     if (faces_.empty()) throw Refused{"nothing is left of the part"};
>   }
>
>   // The loops of one surface, with the face on their left.
>   std::vector<Loop> join(std::uint32_t carrier, bool out, const std::vector<Half>& halves) const {
>     std::map<std::uint32_t, std::vector<std::size_t>> starts;
>     std::map<std::uint32_t, std::vector<std::size_t>> ends;
>     for (std::size_t i = 0; i < halves.size(); ++i) {
>       starts[from(halves[i])].push_back(i);
>       ends[to(halves[i])].push_back(i);
>     }
>     std::vector<std::size_t> next(halves.size(), halves.size());
>     for (const auto& [at, in] : ends) {
>       std::vector<std::size_t> leave = starts[at];
>       if (leave.size() != in.size()) {
>         throw Refused{"the faces do not close at " + place(corners_[at].p)};
>       }
>       const Vec3 n = (out ? 1.0 : -1.0) * normal(carriers_[carrier], corners_[at].p);
>       for (const std::size_t i : in) {
>         // Between the edge that leaves and the one that arrives lies the face, so the right one
>         // is the first that is met turning clockwise.
>         std::size_t best = 0;
>         if (leave.size() > 1) {
>           const Vec3 back = leaving(halves[i], false);
>           double least = 2.0 * kTurn;
>           for (std::size_t j = 0; j < leave.size(); ++j) {
>             const Vec3 d = leaving(halves[leave[j]], true);
>             double turn = std::atan2(dot(n, cross(d, back)), dot(d, back));
>             if (turn <= 1e-9) turn += kTurn;
>             if (turn < least) {
>               least = turn;
>               best = j;
>             }
>           }
>         }
>         next[i] = leave[best];
>         leave.erase(leave.begin() + static_cast<std::ptrdiff_t>(best));
>       }
>     }
>     std::vector<Loop> loops;
>     std::vector<char> done(halves.size(), 0);
>     for (std::size_t i = 0; i < halves.size(); ++i) {
>       if (done[i] != 0) continue;
>       Loop loop;
>       for (std::size_t j = i; done[j] == 0; j = next[j]) {
>         done[j] = 1;
>         loop.halves.push_back(halves[j]);
>       }
>       loops.push_back(std::move(loop));
>     }
>     return loops;
>   }
>
>   // Loops that bound one connected face go together. From a low point of each loop a straight
>   // line of the surface is followed down to the next loop: what lies between is the same face.
>   // On a ball or a ring the loops stay together, which changes no distance.
>   void split(std::uint32_t carrier, bool out, std::vector<Loop> loops) {
>     const Carrier& c = carriers_[carrier];
>     std::vector<std::size_t> group(loops.size());
>     std::iota(group.begin(), group.end(), std::size_t{0});
>     const auto root = [&](std::size_t i) {
>       while (group[i] != i) i = group[i];
>       return i;
>     };
>     const bool flat = c.kind == SurfaceKind::Plane;
>     if (loops.size() > 1 && (c.kind == SurfaceKind::Sphere || c.kind == SurfaceKind::Torus)) {
>       std::fill(group.begin(), group.end(), std::size_t{0});
>     } else if (loops.size() > 1) {
>       const Vec3 down = flat ? 0.6234898 * c.f.x + 0.7818315 * c.f.y : c.f.z;
>       for (std::size_t i = 0; i < loops.size(); ++i) {
>         std::vector<std::pair<double, Vec3>> lows;
>         for (const Half& h : loops[i].halves) {
>           const Edge& e = edges_[h.edge];
>           for (const double u : {0.0837, 0.2719, 0.4634, 0.6173, 0.8191, 0.9377}) {
>             const Vec3 p = curves_[e.curve].at(e.t0 + u * (e.t1 - e.t0));
>             lows.emplace_back(dot(p - c.f.origin, down), p);
>           }
>         }
>         std::sort(lows.begin(), lows.end(),
>                   [](const auto& a, const auto& b) { return a.first < b.first; });
>         for (std::size_t tries = 0; tries < std::min<std::size_t>(lows.size(), 6); ++tries) {
>           const Vec3 p = lows[tries].second;
>           Vec3 side = p - c.f.origin;
>           side = side - dot(side, c.f.z) * c.f.z;
>           Carrier cut;
>           cut.f = frame_about(p, flat ? cross(c.f.z, down) : cross(c.f.z, side));
>           std::vector<std::pair<double, std::size_t>> hits;
>           std::vector<Split> splits;
>           for (std::size_t j = 0; j < loops.size(); ++j) {
>             for (const Half& h : loops[j].halves) {
>               const Edge& e = edges_[h.edge];
>               splits.clear();
>               crossings(curves_[e.curve], e.t0, e.t1, cut, splits);
>               for (const Split& s : splits) {
>                 const Vec3 x = curves_[e.curve].at(s.t);
>                 if (s.slope < 1e-6 || (!flat && dot(x - c.f.origin, side) < 0.0)) continue;
>                 hits.emplace_back(dot(x - c.f.origin, down), j);
>               }
>             }
>           }
>           if (hits.size() % 2 != 0) continue;  // through a corner: try another line
>           std::sort(hits.begin(), hits.end());
>           for (std::size_t h = 0; h + 1 < hits.size(); h += 2) {
>             group[root(hits[h].second)] = root(hits[h + 1].second);
>           }
>           break;
>         }
>       }
>     }
>     std::map<std::size_t, std::size_t> made;
>     for (std::size_t i = 0; i < loops.size(); ++i) {
>       const auto [at, fresh] = made.emplace(root(i), faces_.size());
>       if (fresh) faces_.push_back({carrier, out, {}, use_of(loops[i].halves[0]).probe});
>       faces_[at->second].loops.push_back(std::move(loops[i]));
>     }
>   }
>
>   // The piece that a face comes from: the first one with a face there, as a tie in the formula
>   // goes to the first.
>   compile::FaceFrom origin(const Face& face) const {
>     for (std::uint32_t i = 0; i < pieces_.size(); ++i) {
>       for (const std::vector<Side>& group : pieces_[i].any) {
>         for (const Side& s : group) {
>           if (s.carrier != face.carrier || !s.shows || !on_face(group, s, face.probe)) continue;
>           return {design_.leaves[i].source, s.face, design_.leaves[i].instance};
>         }
>       }
>     }
>     return {};
>   }
>   bool on_face(const std::vector<Side>& group, const Side& s, const Vec3& p) const {
>     return std::all_of(group.begin(), group.end(), [&](const Side& o) {
>       return o.carrier == s.carrier || o.sign * value(carriers_[o.carrier], p) < 1e-9;
>     });
>   }
>
>   // ------------------------------------------------------------------------- 5. the solid
>   void finish(Table& out) {
>     auto model = std::make_shared<brep::Model>();
>     std::map<std::uint32_t, std::uint32_t> surfaces;
>     std::map<std::uint32_t, std::uint32_t> curves;
>     std::map<std::uint32_t, std::uint32_t> vertices;
>     const auto vertex = [&](std::uint32_t c) {
>       const auto [at, fresh] =
>           vertices.emplace(c, static_cast<std::uint32_t>(model->vertices.size()));
>       if (fresh) model->vertices.push_back({corners_[c].p, {}});
>       return at->second;
>     };
>     for (const Edge& e : edges_) {
>       const Curve& k = curves_[e.curve];
>       const auto [at, fresh] =
>           curves.emplace(e.curve, static_cast<std::uint32_t>(model->curves.size()));
>       if (fresh) {
>         brep::Curve c;
>         c.kind = k.kind;
>         c.frame = k.f;
>         c.params = {k.a, k.b};
>         if (k.kind == CurveKind::Circle) c.params[1] = 0.0;
>         if (k.kind == CurveKind::BSpline) {
>           c.params = {};
>           c.spline = static_cast<std::uint32_t>(model->splines.size());
>           brep::BSplineCurve b;
>           b.degree = 3;
>           b.points = k.bezier;
>           const auto pieces = k.bezier.size() / 3;
>           for (std::size_t i = 0; i <= pieces; ++i) {
>             b.knots.insert(b.knots.end(), i == 0 || i == pieces ? 4 : 3, static_cast<double>(i));
>           }
>           model->splines.push_back(std::move(b));
>         }
>         model->curves.push_back(std::move(c));
>       }
>       model->edges.push_back({at->second, vertex(e.c0), vertex(e.c1), e.t0, e.t1, true, {}});
>     }
>     brep::Shell shell;
>     auto from = std::make_shared<std::vector<compile::FaceFrom>>();
>     for (const Face& f : faces_) {
>       const Carrier& c = carriers_[f.carrier];
>       const auto [at, fresh] =
>           surfaces.emplace(f.carrier, static_cast<std::uint32_t>(model->surfaces.size()));
>       if (fresh) {
>         brep::Surface s;
>         s.kind = c.kind;
>         s.frame = c.f;
>         if (c.kind == SurfaceKind::Torus) {
>           s.params = {c.big, c.r};
>         } else if (c.kind == SurfaceKind::Cone) {
>           s.params = {c.r, std::atan(c.k)};
>         } else if (c.kind != SurfaceKind::Plane) {
>           s.params = {c.r};
>         }
>         model->surfaces.push_back(s);
>       }
>       brep::Face face;
>       face.surface = at->second;
>       face.same_sense = f.out;
>       for (const Loop& l : f.loops) {
>         brep::Loop loop;
>         for (const Half& h : l.halves) loop.coedges.push_back({h.edge, !use_of(h).forward});
>         face.loops.push_back(std::move(loop));
>       }
>       shell.faces.push_back(static_cast<std::uint32_t>(model->faces.size()));
>       model->faces.push_back(std::move(face));
>       from->push_back(origin(f));
>     }
>     brep::Solid solid;
>     solid.shells.push_back(std::move(shell));
>     model->solids.push_back(std::move(solid));
>
>     Diagnostics said;
>     const brep::ModelCheck check = brep::check(*model, -1.0, said);
>     const double gaps = check.solids.at(0).measured_tolerance;
>     // What a file is allowed, a table of ours is not: no edge with four faces, no loop turned.
>     const brep::ShellCheck& made = check.solids.at(0).shells.at(0);
>     if (!made.closed || made.shared_edges != 0 || made.turned_loops != 0)
>       throw Refused{"the faces do not close"};
>     if (!(gaps <= 2.0 * kCorner))
>       throw Refused{"the edges miss the faces by " + std::to_string(gaps)};
>     out.solid = brep::FaceSet::build(*model, 0, gaps, said);
>     const brep::FaceSetInfo& info = out.solid->info();
>     // A few faces that cannot be evaluated leave only their own surroundings without an answer.
>     if (!info.closed || info.unbounded != 0 || 4 * info.bound_only > info.faces ||
>         info.inside_out) {
>       throw Refused{"the solid cannot be evaluated"};
>     }
>     hold_against_the_formula(*out.solid);
>
>     auto program = std::make_shared<compile::Program>();
>     compile::Leaf leaf;
>     leaf.kind = LeafKind::FaceSet;
>     leaf.source = design_.leaves[0].source;
>     leaf.bounds = info.bounds;
>     leaf.from = std::move(from);
>     program->leaves.push_back(std::move(leaf));
>     program->tape.push_back({Op::Leaf, 0, 0, Interval(0.0)});
>     program->face_sets.push_back(out.solid);
>     program->instances = design_.instances;
>     program->bounds = info.bounds;
>     out.model = std::move(model);
>     out.program = std::move(program);
>   }
>
>   // A part of the shape that the table missed has faces of some piece, so every face of every
>   // piece is looked at from both sides.
>   void hold_against_the_formula(const brep::FaceSet& solid) {
>     std::mt19937_64 rng(0x5eed'7ab1e);
>     const auto share = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>     std::vector<Vec3> points;
>     for (const Piece& piece : pieces_) {
>       Box3 box;
>       if (!overlap(piece.box, grown(design_.bounds, 1.0), box)) continue;
>       for (const std::vector<Side>& group : piece.any) {
>         for (const Side& s : group) {
>           const Carrier& c = carriers_[s.carrier];
>           int looked = 0;
>           for (int tries = 0; tries < 400 && looked < 24 && s.shows; ++tries) {
>             Vec3 p = box.lo + Vec3{share() * (box.hi.x - box.lo.x), share() * (box.hi.y - box.lo.y),
>                                    share() * (box.hi.z - box.lo.z)};
>             p = p - value(c, p) * normal(c, p);
>             if (!on_face(group, s, p)) continue;
>             ++looked;
>             const double h = 1e-3 * std::min(roundness(c, p), 1.0);
>             points.push_back(p + h * normal(c, p));
>             points.push_back(p - h * normal(c, p));
>           }
>         }
>       }
>     }
>     // The first point that is wrong is the one to name, however many threads look.
>     std::atomic<std::size_t> next{0};
>     std::atomic<std::size_t> wrong{points.size()};
>     const auto work = [&] {
>       constexpr std::size_t kSome = 64;
>       std::vector<char> truth;
>       for (std::size_t from = next.fetch_add(kSome); from < wrong; from = next.fetch_add(kSome)) {
>         for (std::size_t i = from; i < std::min(from + kSome, points.size()); ++i) {
>           const brep::FaceSetSample said = solid.eval(points[i]);
>           if (!said.lower_ok || !said.upper_ok) continue;
>           const Interval d = said.value;
>           if (d.lo() > 0.0 ? !inside(points[i], truth)
>                            : (d.hi() >= 0.0 || inside(points[i], truth))) {
>             continue;
>           }
>           std::size_t first = wrong;
>           while (i < first && !wrong.compare_exchange_weak(first, i)) {
>           }
>           break;
>         }
>       }
>     };
>     std::vector<std::thread> pool;
>     for (unsigned t = 1; t < threads_; ++t) pool.emplace_back(work);
>     work();
>     for (std::thread& t : pool) t.join();
>     if (wrong < points.size()) {
>       throw Refused{"the faces and the formula disagree at " + place(points[wrong])};
>     }
>   }
>
>   const compile::Program& design_;
>   unsigned threads_;
>   Memory::Impl* memory_;  // may be null
>   std::vector<Carrier> carriers_;
>   std::vector<Piece> pieces_;                      // one for each leaf of the design
>   std::vector<std::vector<std::uint32_t>> users_;  // the pieces that each surface belongs to
>   std::vector<char> truth_;
>   std::vector<Curve> curves_;
>   std::vector<Corner> corners_;
>   std::map<std::tuple<std::int64_t, std::int64_t, std::int64_t>, std::vector<std::uint32_t>> cells_;
>   std::vector<Edge> edges_;
>   std::vector<Face> faces_;
> };
>
> }  // namespace
>
> Table build(const compile::Program& design, unsigned threads, Memory* memory) {
>   const auto start = std::chrono::steady_clock::now();
>   Memory::Impl* const kept = memory != nullptr ? &memory->impl() : nullptr;
>   std::unique_lock<std::mutex> turn;
>   if (kept != nullptr) {
>     turn = std::unique_lock<std::mutex>(kept->mutex);
>     kept->meets.next();
>     kept->cuts.next();
>   }
>   Table out;
>   try {
>     Builder(design, threads, kept).run(out);
>   } catch (const Refused& r) {
>     out = Table{};
>     out.why = r.why;
>   }
>   out.seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
>   return out;
> }
>
> }  // namespace fg::boundary
> ```
<!-- context:end -->

## Connections
- [[Array_12]] - `imports` [EXTRACTED]
- [[Builder_1]] - `contains` [EXTRACTED]
- [[Corner]] - `contains` [EXTRACTED]
- [[Edge_3]] - `contains` [EXTRACTED]
- [[Half]] - `contains` [EXTRACTED]
- [[MemoryImpl]] - `contains` [EXTRACTED]
- [[MemoryMemory()]] - `contains` [EXTRACTED]
- [[Piece_3]] - `contains` [EXTRACTED]
- [[Side_2]] - `contains` [EXTRACTED]
- [[Use]] - `contains` [EXTRACTED]
- [[add()_2]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[build()_1]] - `contains` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[curves.h]] - `imports` [EXTRACTED]
- [[grown()_2]] - `contains` [EXTRACTED]
- [[holds()_1]] - `contains` [EXTRACTED]
- [[key_of()]] - `contains` [EXTRACTED]
- [[map_14]] - `imports` [EXTRACTED]
- [[mutex_16]] - `imports` [EXTRACTED]
- [[numeric]] - `imports` [EXTRACTED]
- [[overlap()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[table.h]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[tuple_2]] - `imports` [EXTRACTED]
- [[unordered_map_5]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_201
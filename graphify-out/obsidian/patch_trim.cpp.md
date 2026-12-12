---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# patch_trim.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/patch_trim.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp) · 912 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Preparing a freeform face, and the question whether a place of its surface is inside the face.
//
// The edges of the face are followed on the surface, which gives its boundary as straight pieces
// in the plane of the surface's parameters (u, v), the face on their left. How far the true
// boundary strays from a piece is measured half-way between the places followed, doubled, and kept
// with the piece: closer to it than that, a place is neither inside nor outside for certain.
//
// Whether a place is inside is told by the piece nearest to it. The straight way there meets no
// other piece, and it stays on the surface because the surface's parameters fill a rectangle. So
// the place is on the same side of that piece as the end of the way. This asks nothing of the
// loops as a whole: a surface that closes on itself, or one that runs together in a point, needs
// no special case, and an edge that the face uses twice can be left out.
```

> [!abstract]- Full source (912 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Preparing a freeform face, and the question whether a place of its surface is inside the face.
> //
> // The edges of the face are followed on the surface, which gives its boundary as straight pieces
> // in the plane of the surface's parameters (u, v), the face on their left. How far the true
> // boundary strays from a piece is measured half-way between the places followed, doubled, and kept
> // with the piece: closer to it than that, a place is neither inside nor outside for certain.
> //
> // Whether a place is inside is told by the piece nearest to it. The straight way there meets no
> // other piece, and it stays on the surface because the surface's parameters fill a rectangle. So
> // the place is on the same side of that piece as the end of the way. This asks nothing of the
> // loops as a whole: a surface that closes on itself, or one that runs together in a point, needs
> // no special case, and an edge that the face uses twice can be left out.
> #include <algorithm>
> #include <cmath>
> #include <numeric>
>
> #include "fieldgeom/brep/patch.h"
> #include "patch_math.h"
>
> namespace fg::brep {
> namespace {
>
> constexpr double kInf = std::numeric_limits<double>::infinity();
> constexpr double kStray = 4e-5;  // how far a piece of the boundary may be off, in millimetres
> constexpr std::size_t kMostLeaves = 60000;
> constexpr std::size_t kMostSamples = 400000;
>
> double cross2(const double* a, const double* b, const double* p) {
>   return (b[0] - a[0]) * (p[1] - a[1]) - (b[1] - a[1]) * (p[0] - a[0]);
> }
>
> Box3 box_of(const Control* c, std::size_t size, double grow) {
>   Box3 b{{kInf, kInf, kInf}, {-kInf, -kInf, -kInf}};
>   for (std::size_t i = 0; i < size; ++i) {
>     const Vec3 q = patch::place(c[i]);
>     b.lo = {std::min(b.lo.x, q.x), std::min(b.lo.y, q.y), std::min(b.lo.z, q.z)};
>     b.hi = {std::max(b.hi.x, q.x), std::max(b.hi.y, q.y), std::max(b.hi.z, q.z)};
>   }
>   const Vec3 by{grow, grow, grow};
>   return {b.lo - by, b.hi + by};
> }
>
> // How uneven a patch is: the turn and stretch of its tangents over it, along u and along v, as a
> // share of their length. Returns the larger one, and which it is.
> double uneven(const Control* c, int du, int dv, int& by) {
>   const SurfacePoint q = patch::divided(patch::evaluate(c, du, dv, 0.5, 0.5));
>   const double lu = norm(q.u);
>   const double lv = norm(q.v);
>   double uu = 0.0;
>   double uv = 0.0;
>   double vv = 0.0;
>   for (int i = 0; i <= 2; ++i) {
>     for (int j = 0; j <= 2; ++j) {
>       const SurfacePoint k = patch::divided(patch::evaluate(c, du, dv, 0.5 * i, 0.5 * j));
>       uu = std::max(uu, norm(k.uu));
>       uv = std::max(uv, norm(k.uv));
>       vv = std::max(vv, norm(k.vv));
>     }
>   }
>   const double tiny = 1e-9 * (lu + lv) + 1e-300;
>   const double along_u = uu / (lu + tiny) + uv / (lv + tiny);
>   const double along_v = vv / (lv + tiny) + uv / (lu + tiny);
>   by = along_u >= along_v ? 0 : 1;
>   return std::max(along_u, along_v);
> }
>
> }  // namespace
>
> // ------------------------------------------------------------------------ following the edges
>
> class PatchTracer {
>  public:
>   PatchTracer(PatchFace& f, double sense, double tolerance) : f_(f), s_(f.surface_), sense_(sense) {
>     const Vec3 size = f.box_.hi - f.box_.lo;
>     near_ = 4.0 * tolerance + 1e-7 * (1.0 + norm(size)) + s_.error;
>     lo_[0] = s_.ku.front();
>     hi_[0] = s_.ku.back();
>     lo_[1] = s_.kv.front();
>     hi_[1] = s_.kv.back();
>     for (const int k : {0, 1}) {
>       closed_[k] = true;
>       for (int i = 0; i <= 16 && closed_[k]; ++i) {
>         closed_[k] = norm(at_side(k, lo_[k], i / 16.0) - at_side(k, hi_[k], i / 16.0)) <= near_;
>       }
>       for (const int side : {0, 1}) {
>         const double at = side == 0 ? lo_[k] : hi_[k];
>         double wide = 0.0;
>         for (int i = 1; i <= 16; ++i) {
>           wide = std::max(wide, norm(at_side(k, at, i / 16.0) - at_side(k, at, 0.0)));
>         }
>         point_[k][side] = wide <= 1e-6 * (1.0 + norm(size));
>         if (!closed_[k] && !point_[k][side]) {
>           f_.ends_ |= static_cast<std::uint8_t>(1 << (2 * k + side));
>         }
>       }
>     }
>   }
>
>   const char* run(std::span<const BoundaryRun> runs) {
>     for (const BoundaryRun& r : runs) {
>       pieces_.clear();
>       if (const char* why = follow(r)) {
>         return why;
>       }
>       for (std::vector<Sample>& piece : pieces_) {
>         if (piece.size() >= 2) {
>           add(piece);
>         }
>       }
>     }
>     return join();
>   }
>
>  private:
>   struct Sample {
>     double t = 0.0;
>     double at[2] = {0.0, 0.0};
>     double e = 0.0, f = 0.0, g = 0.0;  // how long steps in u and v are on the surface here
>     double off = 0.0;  // how far the boundary strays up to the next sample, in scaled parameters
>   };
>
>   Vec3 at_side(int k, double side, double part) const {
>     const double other = lo_[1 - k] + part * (hi_[1 - k] - lo_[1 - k]);
>     return k == 0 ? point_at(s_, side, other).at : point_at(s_, other, side).at;
>   }
>   double scaled(const double* a, const double* b) const {
>     return hypot2(f_.scale_[0] * (a[0] - b[0]), f_.scale_[1] * (a[1] - b[1]));
>   }
>
>   // Moves a sample to the place of the surface near it that is nearest to x, and returns how far
>   // that is from x.
>   double settle(const Vec3& x, Sample& q) const {
>     SurfacePoint p = point_at(s_, q.at[0], q.at[1]);
>     double far = dot(p.at - x, p.at - x);
>     for (int round = 0; round < 40; ++round) {
>       const Vec3 d = p.at - x;
>       const double gu = dot(d, p.u);
>       const double gv = dot(d, p.v);
>       const double e = dot(p.u, p.u);
>       const double f = dot(p.u, p.v);
>       const double g = dot(p.v, p.v);
>       const bool stay_u = (q.at[0] <= lo_[0] && gu >= 0.0) || (q.at[0] >= hi_[0] && gu <= 0.0);
>       const bool stay_v = (q.at[1] <= lo_[1] && gv >= 0.0) || (q.at[1] >= hi_[1] && gv <= 0.0);
>       const double det = e * g - f * f;
>       double step[2] = {0.0, 0.0};
>       if (!stay_u && !stay_v && det > 1e-14 * e * g) {
>         step[0] = (f * gv - g * gu) / det;
>         step[1] = (f * gu - e * gv) / det;
>       } else {
>         step[0] = !stay_u && e > 0.0 ? -gu / e : 0.0;
>         step[1] = !stay_v && g > 0.0 ? -gv / g : 0.0;
>       }
>       bool better = false;
>       double moved = 0.0;
>       for (int half = 0; half < 10 && !better; ++half) {
>         const double to[2] = {std::clamp(q.at[0] + step[0], lo_[0], hi_[0]),
>                               std::clamp(q.at[1] + step[1], lo_[1], hi_[1])};
>         moved = scaled(to, q.at);
>         const SurfacePoint n = point_at(s_, to[0], to[1]);
>         const double there = dot(n.at - x, n.at - x);
>         if (there < far) {
>           better = true;
>           q.at[0] = to[0];
>           q.at[1] = to[1];
>           p = n;
>           far = there;
>         }
>         step[0] *= 0.25;
>         step[1] *= 0.25;
>       }
>       if (!better || moved < 1e-13) {
>         break;
>       }
>     }
>     q.e = dot(p.u, p.u);
>     q.f = dot(p.u, p.v);
>     q.g = dot(p.v, p.v);
>     return std::sqrt(far);
>   }
>
>   // How far m is from the straight line between a and b: on the surface, and in scaled parameters.
>   void stray(const Sample& a, const Sample& b, const Sample& m, double& on, double& flat) const {
>     const double e[2] = {b.at[0] - a.at[0], b.at[1] - a.at[1]};
>     const double d[2] = {m.at[0] - a.at[0], m.at[1] - a.at[1]};
>     const auto rest = [&](double ee, double f, double g) {
>       const double len = ee * e[0] * e[0] + 2.0 * f * e[0] * e[1] + g * e[1] * e[1];
>       const double dot = ee * e[0] * d[0] + f * (e[0] * d[1] + e[1] * d[0]) + g * e[1] * d[1];
>       const double part = len > 0.0 ? std::clamp(dot / len, 0.0, 1.0) : 0.0;
>       const double r[2] = {d[0] - part * e[0], d[1] - part * e[1]};
>       return std::sqrt(std::max(0.0, ee * r[0] * r[0] + 2.0 * f * r[0] * r[1] + g * r[1] * r[1]));
>     };
>     on = rest(m.e, m.f, m.g);
>     flat = rest(f_.scale_[0] * f_.scale_[0], 0.0, f_.scale_[1] * f_.scale_[1]);
>   }
>   static bool straight(double on, double flat) { return on <= kStray && flat <= 20.0 * kStray; }
>
>   // Follows an edge from its middle to both ends. The middle is the place that is least likely to
>   // lie where the surface closes on itself or runs together in a point.
>   const char* follow(const BoundaryRun& r) {
>     // Unless the middle is such a point: then it starts beside it.
>     Sample middle;
>     Vec3 x;
>     for (const double t : {0.5, 0.39, 0.64}) {
>       middle.t = t;
>       if (!r.at(t, x)) {
>         return "has an edge that cannot be followed";
>       }
>       bool clear = true;
>       for (int end = 0; end < 4; ++end) {
>         const int k = end / 2;
>         const double side = end % 2 == 0 ? lo_[k] : hi_[k];
>         clear = clear && (!point_[k][end % 2] || norm(at_side(k, side, 0.5) - x) > 100.0 * near_);
>       }
>       if (clear) {
>         break;
>       }
>     }
>     const PatchFoot foot = f_.nearest_untrimmed(x);
>     middle.at[0] = foot.u;
>     middle.at[1] = foot.v;
>     if (!(settle(x, middle) <= near_)) {
>       return "has an edge that does not lie on its surface";
>     }
>     std::vector<std::vector<Sample>> back;
>     if (const char* why = walk(r, middle, 0.0, back)) {
>       return why;
>     }
>     std::vector<std::vector<Sample>> ahead;
>     if (const char* why = walk(r, middle, 1.0, ahead)) {
>       return why;
>     }
>     for (std::size_t i = back.size(); i-- > 0;) {
>       pieces_.emplace_back(back[i].rbegin(), back[i].rend());
>     }
>     pieces_.back().back().off = ahead[0].front().off;
>     pieces_.back().insert(pieces_.back().end(), ahead[0].begin() + 1, ahead[0].end());
>     for (std::size_t i = 1; i < ahead.size(); ++i) {
>       pieces_.push_back(std::move(ahead[i]));
>     }
>     return nullptr;
>   }
>
>   // Follows an edge from a sample to the end t = `to`. A new piece starts where the edge passes
>   // the place where the surface closes on itself.
>   const char* walk(const BoundaryRun& r, const Sample& from, double to,
>                    std::vector<std::vector<Sample>>& out) {
>     out.assign(1, {from});
>     const double way = to > from.t ? 1.0 : -1.0;
>     const double full = 1.0 / std::max(r.steps, 4);
>     double step = full;
>     while (way * (to - out.back().back().t) > 0.0) {
>       if (++samples_ > kMostSamples) {
>         return "is too long to be followed on its surface";
>       }
>       Sample& last = out.back().back();
>       Sample next = last;
>       next.t = last.t + way * step;
>       if (way * (to - next.t) < 0.25 * step) {
>         next.t = to;
>       }
>       Vec3 x;
>       if (!r.at(next.t, x)) {
>         return "has an edge that cannot be followed";
>       }
>       Sample half = last;
>       half.t = 0.5 * (last.t + next.t);
>       Vec3 m;
>       if (!r.at(half.t, m)) {
>         return "has an edge that cannot be followed";
>       }
>       double on = 0.0;
>       double flat = 0.0;
>       const bool there = settle(m, half) <= near_;
>       if (there) {
>         next.at[0] = half.at[0];
>         next.at[1] = half.at[1];
>       }
>       const bool here = there && settle(x, next) <= near_;
>       if (here) {
>         stray(last, next, half, on, flat);
>       }
>       if (here && (straight(on, flat) || step < 1e-7)) {
>         const double off = 2.0 * flat;
>         last.off = way > 0.0 ? off : last.off;
>         next.off = way > 0.0 ? 0.0 : off;
>         out.back().push_back(next);
>         step = std::min(full, 2.0 * step);
>         continue;
>       }
>       if (step > 1e-7) {
>         step *= 0.5;
>         continue;
>       }
>       // The surface ends here. Where it closes on itself the edge goes on at the other side.
>       bool over = false;
>       for (const int k : {0, 1}) {
>         const double width = hi_[k] - lo_[k];
>         const bool low = last.at[k] - lo_[k] < 1e-3 * width;
>         const bool high = hi_[k] - last.at[k] < 1e-3 * width;
>         if (over || !closed_[k] || (!low && !high)) {
>           continue;
>         }
>         Sample other = last;
>         other.at[k] = low ? hi_[k] : lo_[k];
>         other.off = 0.0;
>         const double entered = other.at[k];
>         if (settle(x, other) <= near_ && std::fabs(other.at[k] - entered) < 0.1 * width) {
>           last.at[k] = low ? lo_[k] : hi_[k];
>           Sample start = other;
>           start.at[k] = entered;
>           start.t = other.t = next.t;
>           out.push_back({start});
>           over = true;
>         }
>       }
>       // Where it runs together in a point, the edge goes on from that point in another direction.
>       for (int k = 0; k < 2 && !over; ++k) {
>         for (int side = 0; side < 2 && !over; ++side) {
>           const double end = side == 0 ? lo_[k] : hi_[k];
>           if (!point_[k][side] ||
>               norm(at_side(k, end, 0.5) - point_at(s_, last.at[0], last.at[1]).at) > 10.0 * near_) {
>             continue;
>           }
>           const PatchFoot foot = f_.nearest_untrimmed(x);
>           Sample other = last;
>           other.at[0] = foot.u;
>           other.at[1] = foot.v;
>           other.off = 0.0;
>           if (!(settle(x, other) <= near_)) {
>             continue;
>           }
>           last.at[k] = end;
>           Sample start = other;
>           // Both ends may be the same point.
>           const bool far = std::fabs(other.at[k] - end) > 0.5 * (hi_[k] - lo_[k]);
>           start.at[k] = far ? (side == 0 ? hi_[k] : lo_[k]) : end;
>           start.t = other.t = next.t;
>           out.push_back({start});
>           over = true;
>         }
>       }
>       if (!over) {
>         return "has an edge that leaves its surface";
>       }
>       step = full;
>     }
>     return nullptr;
>   }
>
>   // Turns the samples of a piece into straight sides, as few as stay within kStray of them.
>   void add(std::vector<Sample>& piece) {
>     if (sense_ < 0.0) {
>       std::reverse(piece.begin(), piece.end());
>       for (std::size_t k = 0; k + 1 < piece.size(); ++k) {
>         piece[k].off = piece[k + 1].off;
>       }
>     }
>     to_its_side(piece);
>     const auto first = static_cast<std::uint32_t>(f_.sides_.size());
>     simplify(piece, 0, piece.size() - 1);
>     const auto last = static_cast<std::uint32_t>(f_.sides_.size());
>     for (std::uint32_t i = first; i + 1 < last; ++i) {
>       f_.sides_[i].after = i + 1;
>       f_.sides_[i + 1].before = i;
>     }
>   }
>
>   // An edge along the place where the surface closes on itself is at both ends of the parameter.
>   // It belongs to the end that puts the face on its left.
>   void to_its_side(std::vector<Sample>& piece) const {
>     for (const int k : {0, 1}) {
>       if (!closed_[k]) {
>         continue;
>       }
>       const double width = hi_[k] - lo_[k];
>       const double slop = std::max(1e-9 * width, 2.0 * near_ / f_.scale_[k]);
>       bool low = true;
>       bool high = true;
>       for (const Sample& q : piece) {
>         low = low && q.at[k] - lo_[k] <= slop;
>         high = high && hi_[k] - q.at[k] <= slop;
>       }
>       const double run = piece.back().at[1 - k] - piece.front().at[1 - k];
>       if ((!low && !high) || std::fabs(run) < 1e-9 * (hi_[1 - k] - lo_[1 - k])) {
>         continue;
>       }
>       const double side = (k == 0) == (run > 0.0) ? hi_[k] : lo_[k];
>       for (Sample& q : piece) {
>         q.at[k] = side;
>       }
>     }
>   }
>
>   void simplify(const std::vector<Sample>& piece, std::size_t first, std::size_t last) {
>     double worst = -1.0;
>     std::size_t at = first;
>     double band = 0.0;
>     bool fine = true;
>     for (std::size_t i = first; i < last; ++i) {
>       double on = 0.0;
>       double flat = 0.0;
>       if (i > first) {
>         stray(piece[first], piece[last], piece[i], on, flat);
>         fine = fine && straight(on, flat);
>         if (on + 0.05 * flat > worst) {
>           worst = on + 0.05 * flat;
>           at = i;
>         }
>       }
>       band = std::max(band, flat + piece[i].off);
>     }
>     if (!fine) {
>       simplify(piece, first, at);
>       simplify(piece, at, last);
>       return;
>     }
>     PatchFace::Side side;
>     for (const int k : {0, 1}) {
>       side.a[k] = piece[first].at[k];
>       side.b[k] = piece[last].at[k];
>     }
>     const double span = f_.scale_[0] * (hi_[0] - lo_[0]) + f_.scale_[1] * (hi_[1] - lo_[1]);
>     side.band = 2.0 * band + 1e-9 + 1e-10 * span + s_.error;
>     if (scaled(side.a, side.b) > 0.0) {
>       f_.sides_.push_back(side);
>     }
>   }
>
>   // Joins the end of every chain of sides to the start of another. An end without one must lie at
>   // a side of the surface.
>   const char* join() {
>     std::vector<PatchFace::Side>& sides = f_.sides_;
>     std::vector<std::uint32_t> starts;
>     for (std::uint32_t i = 0; i < sides.size(); ++i) {
>       if (sides[i].before == kNoIndex) {
>         starts.push_back(i);
>       }
>     }
>     const double wide[2] = {f_.scale_[0] * (hi_[0] - lo_[0]), f_.scale_[1] * (hi_[1] - lo_[1])};
>     const double most = 0.05 * hypot2(wide[0], wide[1]);
>     const auto at_end = [&](const double* a) {
>       for (const int k : {0, 1}) {
>         const double off = std::min(a[k] - lo_[k], hi_[k] - a[k]);
>         if (off <= 1e-3 * (hi_[k] - lo_[k]) || f_.scale_[k] * off <= 4.0 * near_) {
>           return true;
>         }
>       }
>       return false;
>     };
>     for (std::uint32_t i = 0; i < sides.size(); ++i) {
>       if (sides[i].after != kNoIndex) {
>         continue;
>       }
>       const Vec3 x = point_at(s_, sides[i].b[0], sides[i].b[1]).at;
>       double best = most;
>       std::size_t with = starts.size();
>       for (std::size_t k = 0; k < starts.size(); ++k) {
>         const double* a = sides[starts[k]].a;
>         const double off = scaled(sides[i].b, a);
>         // The same point of space can also be at the other end of a surface that closes on itself.
>         // So the surface has to stay at that point all the way from the one end to the other.
>         bool same = off < best;
>         for (int quarter = 4; quarter > 0 && same; --quarter) {
>           const double part = 0.25 * quarter;
>           const Vec3 y = point_at(s_, sides[i].b[0] + part * (a[0] - sides[i].b[0]),
>                                   sides[i].b[1] + part * (a[1] - sides[i].b[1]))
>                              .at;
>           same = norm(y - x) <= 2.0 * near_ + 2.0 * kStray;
>         }
>         if (same) {
>           best = off;
>           with = k;
>         }
>       }
>       if (with == starts.size()) {
>         if (!at_end(sides[i].b)) {
>           return "does not close on its surface";
>         }
>         continue;
>       }
>       PatchFace::Side& next = sides[starts[with]];
>       sides[i].after = starts[with];
>       next.before = i;
>       sides[i].band += best;
>       next.band += best;
>       // The two ends are put together, without making a side that has no length.
>       const bool whole = next.b[0] != sides[i].b[0] || next.b[1] != sides[i].b[1];
>       for (const int k : {0, 1}) {
>         (whole ? next.a : sides[i].b)[k] = (whole ? sides[i].b : next.a)[k];
>       }
>       starts.erase(starts.begin() + static_cast<std::ptrdiff_t>(with));
>     }
>     for (const std::uint32_t i : starts) {
>       if (!at_end(sides[i].a)) {
>         return "does not close on its surface";
>       }
>     }
>     return nullptr;
>   }
>
>   PatchFace& f_;
>   const PatchSurface& s_;
>   double sense_;
>   double near_ = 0.0;  // an edge is on the surface when it is within this of it
>   double lo_[2] = {0.0, 0.0};
>   double hi_[2] = {1.0, 1.0};
>   bool closed_[2] = {false, false};
>   bool point_[2][2] = {{false, false}, {false, false}};  // this side runs together in a point
>   std::size_t samples_ = 0;
>   std::vector<std::vector<Sample>> pieces_;
> };
>
> // -------------------------------------------------------------------------------- preparing a face
>
> // Cuts every patch into leaves on which the surface is even enough for the proof of patch.cpp to
> // hold for points that are not far from it.
> void PatchFace::cut_into_leaves() {
>   const PatchSurface& s = surface_;
>   const auto size = static_cast<std::size_t>(s.size());
>   const std::size_t nu = s.ku.size() - 1;
>   const std::size_t nv = s.kv.size() - 1;
>   struct Open {
>     Leaf leaf;
>     std::vector<Control> c;
>     int depth;
>   };
>   std::vector<Open> open;
>   std::vector<Control> low(size);
>   std::vector<Control> high(size);
>   for (std::size_t i = 0; i < nu; ++i) {
>     for (std::size_t j = 0; j < nv; ++j) {
>       const auto from = s.points.begin() + static_cast<std::ptrdiff_t>((i * nv + j) * size);
>       Leaf whole;
>       whole.u0 = s.ku[i];
>       whole.u1 = s.ku[i + 1];
>       whole.v0 = s.kv[j];
>       whole.v1 = s.kv[j + 1];
>       open.push_back({whole, {from, from + static_cast<std::ptrdiff_t>(size)}, 0});
>       while (!open.empty()) {
>         Open one = std::move(open.back());
>         open.pop_back();
>         int by = 0;
>         if (one.depth >= 12 || leaves_.size() + open.size() > kMostLeaves ||
>             uneven(one.c.data(), s.du, s.dv, by) < 0.5) {
>           one.leaf.first = static_cast<std::uint32_t>(points_.size());
>           points_.insert(points_.end(), one.c.begin(), one.c.end());
>           leaves_.push_back(one.leaf);
>           continue;
>         }
>         patch::halve(one.c.data(), s.du, s.dv, by, low.data(), high.data());
>         Leaf a = one.leaf;
>         Leaf b = one.leaf;
>         if (by == 0) {
>           a.u1 = b.u0 = 0.5 * (a.u0 + a.u1);
>         } else {
>           a.v1 = b.v0 = 0.5 * (a.v0 + a.v1);
>         }
>         open.push_back({b, high, one.depth + 1});
>         open.push_back({a, low, one.depth + 1});
>       }
>     }
>   }
> }
>
> const char* PatchFace::build(PatchSurface surface, double sense, std::span<const BoundaryRun> runs,
>                              double tolerance) {
>   surface_ = std::move(surface);
>   const PatchSurface& s = surface_;
>   box_ = box_of(s.points.data(), s.points.size(), 0.0);
>   reach_ = 0.0;
>   for (const Vec3& q : {box_.lo, box_.hi}) {
>     reach_ = std::max({reach_, std::fabs(q.x), std::fabs(q.y), std::fabs(q.z)});
>   }
>   // How long a step in u and in v is on the surface, on the whole.
>   double sum[2] = {0.0, 0.0};
>   for (int i = 0; i < 64; ++i) {
>     const double a = (i % 8 + 0.5) / 8.0;
>     const double b = (i / 8 + 0.5) / 8.0;
>     const SurfacePoint q = point_at(s, s.ku.front() + a * (s.ku.back() - s.ku.front()),
>                                     s.kv.front() + b * (s.kv.back() - s.kv.front()));
>     sum[0] += dot(q.u, q.u) / 64.0;
>     sum[1] += dot(q.v, q.v) / 64.0;
>   }
>   scale_[0] = std::sqrt(sum[0]);
>   scale_[1] = std::sqrt(sum[1]);
>   if (!(scale_[0] > 0.0) || !(scale_[1] > 0.0) || !std::isfinite(scale_[0] + scale_[1])) {
>     return "is on a surface without an extent";
>   }
>   cut_into_leaves();
>   grow(0, static_cast<std::uint32_t>(leaves_.size()));
>   if (const char* why = PatchTracer(*this, sense, tolerance).run(runs)) {
>     return why;
>   }
>   side_order_.resize(sides_.size());
>   std::iota(side_order_.begin(), side_order_.end(), 0U);
>   if (!sides_.empty()) {
>     grow_sides(0, static_cast<std::uint32_t>(sides_.size()));
>   }
>   for (int end = 0; end < 4; ++end) {
>     for (int i = 0; i < 33 && (s.open >> end & 1) != 0; ++i) {
>       const std::vector<double>& cuts = end < 2 ? s.ku : s.kv;
>       const std::vector<double>& other = end < 2 ? s.kv : s.ku;
>       const double at = end % 2 == 0 ? cuts.front() : cuts.back();
>       const double along = other.front() + (i + 0.5) / 33.0 * (other.back() - other.front());
>       if (inside(end < 2 ? at : along, end < 2 ? along : at) == Tri::Yes) {
>         return "does not bound it on its surface";
>       }
>     }
>   }
>   finish();
>   return leaves_.empty() ? "encloses nothing of its surface" : nullptr;
> }
>
> // Leaves out what is outside the face, and cuts off what the rest has beyond it.
> void PatchFace::finish() {
>   const auto size = static_cast<std::size_t>(surface_.size());
>   // Beyond the sides, on each of their four sides, the surface is all inside the face or all
>   // outside. What is outside is cut off, a little beyond the sides: so far that float32 can tell
>   // the end from the sides (the bricks, patch_pieces.cpp).
>   const double ends_lo[2] = {surface_.ku.front(), surface_.kv.front()};
>   const double ends_hi[2] = {surface_.ku.back(), surface_.kv.back()};
>   double lo[2] = {-kInf, -kInf};
>   double hi[2] = {kInf, kInf};
>   const double span = scale_[0] * (ends_hi[0] - ends_lo[0]) + scale_[1] * (ends_hi[1] - ends_lo[1]);
>   for (int k = 0; k < 2 && !sides_.empty(); ++k) {
>     const double more = (4.0 * side_nodes_[0].band + 2.5e-7 * span) / scale_[k];
>     const double from = side_nodes_[0].lo[k] - more;
>     const double to = side_nodes_[0].hi[k] + more;
>     const double other = 0.5 * (ends_lo[1 - k] + ends_hi[1 - k]);
>     const auto outside = [&](double at) {
>       return inside(k == 0 ? at : other, k == 0 ? other : at) != Tri::Yes;
>     };
>     if (from > ends_lo[k] && outside(0.5 * (ends_lo[k] + from))) {
>       lo[k] = from;
>     }
>     if (to < ends_hi[k] && outside(0.5 * (to + ends_hi[k]))) {
>       hi[k] = to;
>     }
>   }
>   std::vector<Leaf> kept;
>   std::vector<Control> points;
>   for (Leaf l : leaves_) {
>     l.cut = meets(l.u0, l.u1, l.v0, l.v1);
>     if (!l.cut && inside(0.5 * (l.u0 + l.u1), 0.5 * (l.v0 + l.v1)) != Tri::Yes) {
>       continue;
>     }
>     Control* c = &points_[l.first];
>     if (l.cut) {
>       const double u = l.u1 - l.u0;
>       const double v = l.v1 - l.v0;
>       const double part[2][2] = {
>           {std::clamp((lo[0] - l.u0) / u, 0.0, 1.0), std::clamp((hi[0] - l.u0) / u, 0.0, 1.0)},
>           {std::clamp((lo[1] - l.v0) / v, 0.0, 1.0), std::clamp((hi[1] - l.v0) / v, 0.0, 1.0)}};
>       for (const int k : {0, 1}) {
>         if (part[k][1] - part[k][0] > 1e-9 && part[k][1] - part[k][0] < 1.0) {
>           patch::keep(c, surface_.du, surface_.dv, k, part[k][0], part[k][1]);
>           double& from = k == 0 ? l.u0 : l.v0;
>           double& to = k == 0 ? l.u1 : l.v1;
>           const double start = from;
>           const double width = to - from;
>           if (part[k][0] > 0.0) {
>             from = start + part[k][0] * width;
>           }
>           if (part[k][1] < 1.0) {
>             to = start + part[k][1] * width;
>           }
>         }
>       }
>     }
>     const auto first = static_cast<std::uint32_t>(points.size());
>     points.insert(points.end(), c, c + size);
>     l.first = first;
>     kept.push_back(l);
>   }
>   leaves_ = std::move(kept);
>   points_ = std::move(points);
>   nodes_.clear();
>   if (!leaves_.empty()) {
>     grow(0, static_cast<std::uint32_t>(leaves_.size()));
>     box_ = nodes_[0].box;
>   }
> }
>
> // The hierarchy over the leaves, halving at the longest side of each box. The leaves are put in
> // its order.
> void PatchFace::grow(std::uint32_t first, std::uint32_t count) {
>   if (nodes_.empty()) {
>     const auto size = static_cast<std::size_t>(surface_.size());
>     for (Leaf& l : leaves_) {
>       l.box = box_of(&points_[l.first], size, 2.0 * surface_.error);
>     }
>   }
>   Node node;
>   node.box = leaves_[first].box;
>   for (std::uint32_t i = 1; i < count; ++i) {
>     node.box = hull(node.box, leaves_[first + i].box);
>   }
>   const std::size_t index = nodes_.size();
>   node.first = first;
>   node.count = count;
>   nodes_.push_back(node);
>   if (count <= 2) {
>     return;
>   }
>   const Vec3 size = node.box.hi - node.box.lo;
>   const int axis = size.x >= size.y && size.x >= size.z ? 0 : (size.y >= size.z ? 1 : 2);
>   const auto middle = [&](const Leaf& l) {
>     return axis == 0 ? l.box.lo.x + l.box.hi.x
>                      : (axis == 1 ? l.box.lo.y + l.box.hi.y : l.box.lo.z + l.box.hi.z);
>   };
>   const auto from = leaves_.begin() + first;
>   std::sort(from, from + count, [&](const Leaf& a, const Leaf& b) {
>     const double ma = middle(a);
>     const double mb = middle(b);
>     return ma != mb ? ma < mb : a.first < b.first;
>   });
>   const std::uint32_t half = count / 2;
>   nodes_[index].child[0] = static_cast<std::uint32_t>(nodes_.size());
>   grow(first, half);
>   nodes_[index].child[1] = static_cast<std::uint32_t>(nodes_.size());
>   grow(first + half, count - half);
> }
>
> // The same over the sides, in scaled parameters left as they are: the boxes are in (u, v).
> void PatchFace::grow_sides(std::uint32_t first, std::uint32_t count) {
>   Node2 node;
>   for (const int k : {0, 1}) {
>     node.lo[k] = kInf;
>     node.hi[k] = -kInf;
>     for (std::uint32_t i = 0; i < count; ++i) {
>       const Side& e = sides_[side_order_[first + i]];
>       node.lo[k] = std::min({node.lo[k], e.a[k], e.b[k]});
>       node.hi[k] = std::max({node.hi[k], e.a[k], e.b[k]});
>       node.band = std::max(node.band, e.band);
>     }
>   }
>   const std::size_t index = side_nodes_.size();
>   node.first = first;
>   node.count = count;
>   side_nodes_.push_back(node);
>   if (count <= 4) {
>     return;
>   }
>   const int axis =
>       scale_[0] * (node.hi[0] - node.lo[0]) >= scale_[1] * (node.hi[1] - node.lo[1]) ? 0 : 1;
>   const auto from = side_order_.begin() + first;
>   std::sort(from, from + count, [&](std::uint32_t a, std::uint32_t b) {
>     const double ma = sides_[a].a[axis] + sides_[a].b[axis];
>     const double mb = sides_[b].a[axis] + sides_[b].b[axis];
>     return ma != mb ? ma < mb : a < b;
>   });
>   const std::uint32_t half = count / 2;
>   side_nodes_[index].child[0] = static_cast<std::uint32_t>(side_nodes_.size());
>   grow_sides(first, half);
>   side_nodes_[index].child[1] = static_cast<std::uint32_t>(side_nodes_.size());
>   grow_sides(first + half, count - half);
> }
>
> // ------------------------------------------------------------------------------ inside or outside
>
> Tri PatchFace::inside(double u, double v) const {
>   if (sides_.empty()) {
>     return Tri::Yes;
>   }
>   const double p[2] = {scale_[0] * u, scale_[1] * v};
>   const auto away = [&](const Node2& n) {
>     double sum = 0.0;
>     for (const int k : {0, 1}) {
>       const double d = std::max({scale_[k] * n.lo[k] - p[k], p[k] - scale_[k] * n.hi[k], 0.0});
>       sum += d * d;
>     }
>     return std::sqrt(sum);
>   };
>   double best = kInf;
>   std::uint32_t which = kNoIndex;
>   double part = 0.0;
>   std::uint32_t stack[64];
>   int depth = 0;
>   stack[depth++] = 0;
>   while (depth > 0) {
>     const Node2& node = side_nodes_[stack[--depth]];
>     if (away(node) > std::max(best, node.band)) {
>       continue;
>     }
>     if (node.child[0] != kNoIndex) {
>       const bool left = away(side_nodes_[node.child[0]]) <= away(side_nodes_[node.child[1]]);
>       stack[depth++] = node.child[left ? 1 : 0];
>       stack[depth++] = node.child[left ? 0 : 1];
>       continue;
>     }
>     for (std::uint32_t i = 0; i < node.count; ++i) {
>       const std::uint32_t index = side_order_[node.first + i];
>       const Side& e = sides_[index];
>       const double a[2] = {scale_[0] * e.a[0], scale_[1] * e.a[1]};
>       const double d[2] = {scale_[0] * e.b[0] - a[0], scale_[1] * e.b[1] - a[1]};
>       const double len2 = d[0] * d[0] + d[1] * d[1];
>       const double along = (p[0] - a[0]) * d[0] + (p[1] - a[1]) * d[1];
>       const double at = len2 > 0.0 ? std::clamp(along / len2, 0.0, 1.0) : 0.0;
>       const double off = hypot2(p[0] - a[0] - at * d[0], p[1] - a[1] - at * d[1]);
>       if (off <= e.band) {
>         return Tri::Maybe;
>       }
>       if (off < best) {
>         best = off;
>         which = index;
>         part = at;
>       }
>     }
>   }
>   if (which == kNoIndex) {
>     return Tri::Maybe;  // not a place
>   }
>   const double here[2] = {u, v};
>   const Side& e = sides_[which];
>   const bool left = cross2(e.a, e.b, here) > 0.0;
>   const std::uint32_t other = part <= 0.0 ? e.before : (part >= 1.0 ? e.after : kNoIndex);
>   if (other == kNoIndex) {
>     return left ? Tri::Yes : Tri::No;
>   }
>   // The nearest place is a corner. Where the boundary turns left there, the face is what lies to
>   // the left of both sides. Where it turns right, what lies to the left of either.
>   const Side& o = sides_[other];
>   const bool also = cross2(o.a, o.b, here) > 0.0;
>   const Side& in = part <= 0.0 ? o : e;
>   const Side& out = part <= 0.0 ? e : o;
>   const double turn =
>       (in.b[0] - in.a[0]) * (out.b[1] - out.a[1]) - (in.b[1] - in.a[1]) * (out.b[0] - out.a[0]);
>   return (turn > 0.0 ? left && also : left || also) ? Tri::Yes : Tri::No;
> }
>
> bool PatchFace::meets(double u0, double u1, double v0, double v1) const {
>   if (sides_.empty()) {
>     return false;
>   }
>   const double lo[2] = {u0, v0};
>   const double hi[2] = {u1, v1};
>   std::uint32_t stack[64];
>   int depth = 0;
>   stack[depth++] = 0;
>   while (depth > 0) {
>     const Node2& node = side_nodes_[stack[--depth]];
>     bool apart = false;
>     for (const int k : {0, 1}) {
>       const double grow = node.band / scale_[k];
>       apart = apart || node.lo[k] - grow > hi[k] || node.hi[k] + grow < lo[k];
>     }
>     if (apart) {
>       continue;
>     }
>     if (node.child[0] != kNoIndex) {
>       stack[depth++] = node.child[0];
>       stack[depth++] = node.child[1];
>       continue;
>     }
>     for (std::uint32_t i = 0; i < node.count; ++i) {
>       const Side& e = sides_[side_order_[node.first + i]];
>       double t0 = 0.0;
>       double t1 = 1.0;
>       for (const int k : {0, 1}) {
>         const double grow = e.band / scale_[k];
>         const double a = lo[k] - grow - e.a[k];
>         const double b = hi[k] + grow - e.a[k];
>         const double d = e.b[k] - e.a[k];
>         if (d == 0.0) {
>           if (a > 0.0 || b < 0.0) {
>             t0 = 2.0;
>           }
>           continue;
>         }
>         t0 = std::max(t0, std::min(a / d, b / d));
>         t1 = std::min(t1, std::max(a / d, b / d));
>       }
>       if (t0 <= t1 + 1e-12) {
>         return true;
>       }
>     }
>   }
>   return false;
> }
>
> std::vector<Box3> PatchFace::boxes(std::size_t most) const {
>   std::vector<std::uint32_t> now;
>   if (!nodes_.empty()) {
>     now.push_back(0);
>   }
>   for (bool more = true; more;) {
>     more = false;
>     std::vector<std::uint32_t> next;
>     for (const std::uint32_t i : now) {
>       if (nodes_[i].child[0] == kNoIndex) {
>         next.push_back(i);
>       } else {
>         next.push_back(nodes_[i].child[0]);
>         next.push_back(nodes_[i].child[1]);
>         more = true;
>       }
>     }
>     if (next.size() > most) {
>       break;
>     }
>     now = std::move(next);
>   }
>   std::vector<Box3> out;
>   for (const std::uint32_t i : now) {
>     out.push_back(nodes_[i].box);
>   }
>   return out;
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[PatchFaceboxes()]] - `contains` [EXTRACTED]
- [[PatchFacebuild()]] - `contains` [EXTRACTED]
- [[PatchFacecut_into_leaves()]] - `contains` [EXTRACTED]
- [[PatchFacefinish()]] - `contains` [EXTRACTED]
- [[PatchFacegrow()]] - `contains` [EXTRACTED]
- [[PatchFacegrow_sides()]] - `contains` [EXTRACTED]
- [[PatchFaceinside()]] - `contains` [EXTRACTED]
- [[PatchFacemeets()]] - `contains` [EXTRACTED]
- [[PatchTracer]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[box_of()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cross2()_1]] - `contains` [EXTRACTED]
- [[numeric]] - `imports` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[patch_math.h]] - `imports` [EXTRACTED]
- [[uneven()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
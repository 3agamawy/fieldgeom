---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 301"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_301
---

# freeform_trial.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/freeform_trial.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp) · 598 lines

Recent commits:

- 2026-12-08 · `2e9e35cc4` · bench: the freeform trial as it passed, and its result

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The trial of docs/specs/FREEFORM_GPU.md: the distance to a part's freeform faces, on the
// processor with 8 threads and on the GPU, at the same points.
//
//   fg_freeform_trial [--points n] [--check n] <file.stp> ...
//
// `points` go through the GPU. The first `check` of them go through the processor too, and the two
// are compared there.
```

> [!abstract]- Full source (598 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The trial of docs/specs/FREEFORM_GPU.md: the distance to a part's freeform faces, on the
> // processor with 8 threads and on the GPU, at the same points.
> //
> //   fg_freeform_trial [--points n] [--check n] <file.stp> ...
> //
> // `points` go through the GPU. The first `check` of them go through the processor too, and the two
> // are compared there.
> #include "freeform_trial.h"
>
> #include <algorithm>
> #include <chrono>
> #include <cmath>
> #include <cstdio>
> #include <cstdlib>
> #include <limits>
> #include <memory>
> #include <numeric>
> #include <random>
> #include <span>
> #include <string>
> #include <thread>
> #include <vector>
>
> #include "../src/brep/face_set_data.h"
> #include "../src/brep/patch_math.h"
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/brep/patch.h"
>
> namespace fg::brep {
>
> // Cuts the freeform faces of a solid into the pieces of the trial.
> class PatchExport {
>  public:
>   static trial::Part part(const std::vector<const PatchFace*>& faces, const Vec3& centre) {
>     trial::Part out;
>     out.centre[0] = centre.x;
>     out.centre[1] = centre.y;
>     out.centre[2] = centre.z;
>     std::vector<Box> boxes;
>     for (const PatchFace* f : faces) {
>       add(*f, centre, out, boxes);
>     }
>     std::vector<std::uint32_t> order(out.pieces.size());
>     std::iota(order.begin(), order.end(), 0U);
>     if (!order.empty()) {
>       grow(out, boxes, order);
>     }
>     return out;
>   }
>   // A place of a face, and the surface's normal there.
>   template <class Random>
>   static bool place(const PatchFace& f, Random& unit, Vec3& at, Vec3& normal) {
>     const auto n = static_cast<double>(f.leaves_.size());
>     const PatchFace::Leaf& l = f.leaves_[static_cast<std::size_t>(unit() * n)];
>     const double u = l.u0 + unit() * (l.u1 - l.u0);
>     const double v = l.v0 + unit() * (l.v1 - l.v0);
>     if (f.inside(u, v) != Tri::Yes) {
>       return false;
>     }
>     const SurfacePoint q = point_at(f.surface_, u, v);
>     const Vec3 c = cross(q.u, q.v);
>     at = q.at;
>     normal = norm(c) > 0.0 ? c / norm(c) : Vec3{};
>     return true;
>   }
>
>  private:
>   struct Box {
>     float lo[3], hi[3];
>   };
>   // A polynomial of degree 3 in s and in t, both from -0.5 to 0.5.
>   struct Cubic {
>     Vec3 c[4][4];
>   };
>   // A product of two derivatives: its value in the middle, the most it can differ from that, and
>   // how much of that goes with s and with t.
>   struct Range {
>     double middle = 0.0;
>     double off = 0.0;
>     double with[2] = {0.0, 0.0};
>   };
>   static constexpr int kDeepest = 14;
>   static constexpr std::size_t kMost = 400000;  // pieces: beyond that they are not cut any more
>   static constexpr double kFit = 1e-5;
>   static constexpr double kUneven = 0.1;
>
>   static float down(double x) {
>     return std::nextafter(static_cast<float>(x), -std::numeric_limits<float>::infinity());
>   }
>   static float up(double x) {
>     return std::nextafter(static_cast<float>(x), std::numeric_limits<float>::infinity());
>   }
>
>   // Derivative number a in s and b in t.
>   static Cubic derived(const Cubic& f, int a, int b) {
>     Cubic out;
>     for (int i = a; i < 4; ++i) {
>       for (int j = b; j < 4; ++j) {
>         double by = 1.0;
>         for (int k = 0; k < a; ++k) by *= i - k;
>         for (int k = 0; k < b; ++k) by *= j - k;
>         out.c[i - a][j - b] = by * f.c[i][j];
>       }
>     }
>     return out;
>   }
>   // How far a place is from the one in the middle at most.
>   static double spread(const Cubic& f) {
>     double sum = 0.0;
>     for (int i = 0; i < 4; ++i) {
>       for (int j = 0; j < 4; ++j) {
>         sum += i + j > 0 ? std::ldexp(norm(f.c[i][j]), -i - j) : 0.0;
>       }
>     }
>     return sum;
>   }
>   // The most that the product of a place of f, from the middle, and any of g can be.
>   static double across(const Cubic& f, const Cubic& g) {
>     double sum = 0.0;
>     for (int k = 16; k < 256; ++k) {
>       sum += std::ldexp(std::fabs(dot(f.c[k / 64][k / 16 % 4], g.c[k / 4 % 4][k % 4])),
>                         -(k / 64) - k / 16 % 4 - k / 4 % 4 - k % 4);
>     }
>     return sum;
>   }
>   static Range product(const Cubic& f, const Cubic& g) {
>     double sum[7][7] = {};
>     for (int k = 0; k < 256; ++k) {
>       sum[k / 64 + k / 4 % 4][k / 16 % 4 + k % 4] +=
>           dot(f.c[k / 64][k / 16 % 4], g.c[k / 4 % 4][k % 4]);
>     }
>     Range out{sum[0][0], 0.0, {}};
>     for (int k = 1; k < 49; ++k) {
>       const double one = std::ldexp(std::fabs(sum[k / 7][k % 7]), -(k / 7) - k % 7);
>       out.off += one;
>       out.with[0] += k / 7 > 0 ? one : 0.0;
>       out.with[1] += k % 7 > 0 ? one : 0.0;
>     }
>     return out;
>   }
>
>   // The polynomial through 16 places of a leaf's stretch, and how far it is off at 81 others.
>   static Cubic fit(const Control* c, const PatchSurface& s, const double (&r)[4], double& off) {
>     static constexpr double kAt[4] = {-0.5, -0.25, 0.25, 0.5};
>     // Row k: the coefficients of the polynomial that is 1 at kAt[k] and 0 at the other three.
>     double basis[4][4];
>     for (int k = 0; k < 4; ++k) {
>       double poly[4] = {1.0, 0.0, 0.0, 0.0};
>       int degree = 0;
>       for (int m = 0; m < 4; ++m) {
>         if (m == k) continue;
>         const double by = 1.0 / (kAt[k] - kAt[m]);
>         ++degree;
>         for (int i = degree; i >= 0; --i) {
>           poly[i] = by * ((i > 0 ? poly[i - 1] : 0.0) - kAt[m] * poly[i]);
>         }
>       }
>       std::copy(poly, poly + 4, basis[k]);
>     }
>     const auto place = [&](double a, double b) {
>       return patch::divided(patch::evaluate(c, s.du, s.dv, r[0] + (a + 0.5) * (r[1] - r[0]),
>                                             r[2] + (b + 0.5) * (r[3] - r[2])))
>           .at;
>     };
>     Cubic out;
>     for (int k = 0; k < 16; ++k) {
>       const Vec3 at = place(kAt[k / 4], kAt[k % 4]);
>       for (int m = 0; m < 16; ++m) {
>         Vec3& to = out.c[m / 4][m % 4];
>         to = to + (basis[k / 4][m / 4] * basis[k % 4][m % 4]) * at;
>       }
>     }
>     off = 0.0;
>     for (int k = 0; k < 81 && (s.rational || s.du > 3 || s.dv > 3); ++k) {
>       const double a = (k / 9) / 8.0 - 0.5;
>       const double b = (k % 9) / 8.0 - 0.5;
>       Vec3 at;
>       for (int i = 3; i >= 0; --i) {
>         const Vec3* q = out.c[i];
>         at = a * at + (q[0] + b * (q[1] + b * (q[2] + b * q[3])));
>       }
>       off = std::max(off, 1.5 * norm(at - place(a, b)));
>     }
>     return out;
>   }
>
>   static void add(const PatchFace& f, const Vec3& centre, trial::Part& out,
>                   std::vector<Box>& boxes) {
>     const PatchSurface& s = f.surface_;
>     const auto first_node = static_cast<std::uint32_t>(out.side_nodes.size());
>     const auto first_side = static_cast<std::uint32_t>(out.sides.size());
>     const double mid[2] = {0.5 * (s.ku.front() + s.ku.back()), 0.5 * (s.kv.front() + s.kv.back())};
>     const auto flat = [&](double x, int k) { return (x - mid[k]) * f.scale_[k]; };
>     for (const PatchFace::Leaf& l : f.leaves_) {
>       cut(f, l, {0.0, 1.0, 0.0, 1.0}, 0, l.cut, first_node, flat, centre, out, boxes);
>     }
>     // What float32 does to a place in the plane of the parameters, and to the place found.
>     const double loss =
>         1e-6 * (std::fabs(flat(s.ku.back(), 0)) + std::fabs(flat(s.kv.back(), 1))) + 2e-5;
>     std::vector<std::uint32_t> now(f.sides_.size());
>     for (std::size_t i = 0; i < f.side_order_.size(); ++i) {
>       now[f.side_order_[i]] = first_side + static_cast<std::uint32_t>(i);
>     }
>     for (const std::uint32_t i : f.side_order_) {
>       const PatchFace::Side& e = f.sides_[i];
>       trial::Side to{};
>       for (int k = 0; k < 2; ++k) {
>         to.a[k] = static_cast<float>(flat(e.a[k], k));
>         to.b[k] = static_cast<float>(flat(e.b[k], k));
>       }
>       to.band = up(e.band + loss);
>       to.before = e.before == kNoIndex ? trial::kNone : now[e.before];
>       to.after = e.after == kNoIndex ? trial::kNone : now[e.after];
>       out.sides.push_back(to);
>     }
>     for (const PatchFace::Node2& n : f.side_nodes_) {
>       trial::SideNode to{};
>       for (int k = 0; k < 2; ++k) {
>         to.lo[k] = down(flat(n.lo[k], k));
>         to.hi[k] = up(flat(n.hi[k], k));
>         to.child[k] = n.child[k] == kNoIndex ? trial::kNone : first_node + n.child[k];
>       }
>       to.band = up(n.band + loss);
>       to.first = first_side + n.first;
>       to.count = n.count;
>       out.side_nodes.push_back(to);
>     }
>   }
>
>   // The stretch `r` of a leaf: one piece, or its two halves.
>   template <class Flat>
>   static void cut(const PatchFace& f, const PatchFace::Leaf& l, const double (&r)[4], int depth,
>                   bool trimmed, std::uint32_t root, const Flat& flat, const Vec3& centre,
>                   trial::Part& out, std::vector<Box>& boxes) {
>     const PatchSurface& s = f.surface_;
>     const double u[2] = {l.u0 + r[0] * (l.u1 - l.u0), l.u0 + r[1] * (l.u1 - l.u0)};
>     const double v[2] = {l.v0 + r[2] * (l.v1 - l.v0), l.v0 + r[3] * (l.v1 - l.v0)};
>     if (trimmed && !f.meets(u[0], u[1], v[0], v[1])) {
>       if (f.inside(0.5 * (u[0] + u[1]), 0.5 * (v[0] + v[1])) != Tri::Yes) {
>         return;
>       }
>       trimmed = false;
>     }
>     double off = 0.0;
>     Cubic at = fit(&f.points_[l.first], s, r, off);
>     const Vec3 c = at.c[0][0];
>     at.c[0][0] = Vec3{};
>     const Cubic du = derived(at, 1, 0);
>     const Cubic dv = derived(at, 0, 1);
>     const Cubic second[3] = {derived(at, 2, 0), derived(at, 1, 1), derived(at, 0, 2)};
>     const Range metric[3] = {product(du, du), product(du, dv), product(dv, dv)};
>     const double wide = 2.0 * spread(at);
>     double vary[3];
>     double loss[3];
>     const double e = std::max(metric[0].middle, 1e-300);
>     const double g = std::max(metric[2].middle, 1e-300);
>     const double size[3] = {e, std::sqrt(e * g), g};
>     double score[2] = {0.0, 0.0};  // what would get better by cutting across s, and across t
>     for (int k = 0; k < 3; ++k) {
>       const double most = norm(second[k].c[0][0]) + spread(second[k]);
>       const Range own = product(at, second[k]);
>       vary[k] = 2.0 * metric[k].off + own.off + across(at, second[k]) +
>                 1e-5 * (metric[k].middle + wide * most);
>       loss[k] = 2e-6 * most;
>       for (int i = 0; i < 2; ++i) {
>         score[i] += (2.0 * metric[k].with[i] + 2.0 * own.with[i]) / size[k];
>       }
>     }
>     const double uneven[3] = {vary[0] / size[0], vary[1] / size[1], vary[2] / size[2]};
>     const bool smooth = std::max({uneven[0], uneven[1], uneven[2]}) < kUneven;
>     if (depth < kDeepest && out.pieces.size() < kMost && (off > kFit || !smooth)) {
>       if (smooth) {
>         score[0] = norm(at.c[3][0]) + norm(at.c[3][1]) + norm(at.c[2][0]);
>         score[1] = norm(at.c[0][3]) + norm(at.c[1][3]) + norm(at.c[0][2]);
>       }
>       const double mid_u = 0.5 * (r[0] + r[1]);
>       const double mid_v = 0.5 * (r[2] + r[3]);
>       const bool in_u = score[0] >= score[1];
>       const double one[4] = {r[0], in_u ? mid_u : r[1], r[2], in_u ? r[3] : mid_v};
>       const double two[4] = {in_u ? mid_u : r[0], r[1], in_u ? r[2] : mid_v, r[3]};
>       cut(f, l, one, depth + 1, trimmed, root, flat, centre, out, boxes);
>       cut(f, l, two, depth + 1, trimmed, root, flat, centre, out, boxes);
>       return;
>     }
>     trial::Piece p{};
>     p.centre[0] = c.x;
>     p.centre[1] = c.y;
>     p.centre[2] = c.z;
>     for (int k = 0; k < 16; ++k) {
>       const Vec3 q = at.c[k / 4][k % 4];
>       p.c[k / 4][k % 4][0] = static_cast<float>(q.x);
>       p.c[k / 4][k % 4][1] = static_cast<float>(q.y);
>       p.c[k / 4][k % 4][2] = static_cast<float>(q.z);
>     }
>     p.uv[0] = static_cast<float>(flat(0.5 * (u[0] + u[1]), 0));
>     p.uv[1] = static_cast<float>(flat(u[1], 0) - flat(u[0], 0));
>     p.uv[2] = static_cast<float>(flat(0.5 * (v[0] + v[1]), 1));
>     p.uv[3] = static_cast<float>(flat(v[1], 1) - flat(v[0], 1));
>     for (int k = 0; k < 3; ++k) {
>       p.vary[k] = up(vary[k]);
>       p.loss[k] = up(loss[k]);
>     }
>     const double err = off + s.error + 1e-6 * wide;
>     p.err = up(err);
>     p.root = trimmed ? root : trial::kNone;
>     p.ends = ((f.ends_ & 1) != 0 && u[0] <= s.ku.front() ? 1U : 0U) |
>              ((f.ends_ & 2) != 0 && u[1] >= s.ku.back() ? 2U : 0U) |
>              ((f.ends_ & 4) != 0 && v[0] <= s.kv.front() ? 4U : 0U) |
>              ((f.ends_ & 8) != 0 && v[1] >= s.kv.back() ? 8U : 0U);
>     out.pieces.push_back(p);
>     Vec3 reach{err, err, err};
>     for (int k = 1; k < 16; ++k) {
>       const Vec3 q = std::ldexp(1.0, -(k / 4) - k % 4) * at.c[k / 4][k % 4];
>       reach = reach + Vec3{std::fabs(q.x), std::fabs(q.y), std::fabs(q.z)};
>     }
>     const Vec3 lo = c - reach - centre;
>     const Vec3 hi = c + reach - centre;
>     boxes.push_back({{down(lo.x), down(lo.y), down(lo.z)}, {up(hi.x), up(hi.y), up(hi.z)}});
>   }
>
>   static Box around(const std::vector<Box>& boxes, std::span<const std::uint32_t> some) {
>     Box out = boxes[some[0]];
>     for (const std::uint32_t i : some) {
>       for (int k = 0; k < 3; ++k) {
>         out.lo[k] = std::min(out.lo[k], boxes[i].lo[k]);
>         out.hi[k] = std::max(out.hi[k], boxes[i].hi[k]);
>       }
>     }
>     return out;
>   }
>   static std::uint32_t grow(trial::Part& p, const std::vector<Box>& boxes,
>                             std::span<std::uint32_t> some) {
>     const auto at = static_cast<std::uint32_t>(p.nodes.size());
>     p.nodes.emplace_back();
>     const Box all = around(boxes, some);
>     int axis = 0;
>     for (int k = 1; k < 3; ++k) {
>       axis = all.hi[k] - all.lo[k] > all.hi[axis] - all.lo[axis] ? k : axis;
>     }
>     const std::size_t half = some.size() / 2;
>     std::nth_element(some.begin(), some.begin() + static_cast<std::ptrdiff_t>(half), some.end(),
>                      [&](std::uint32_t a, std::uint32_t b) {
>                        return boxes[a].lo[axis] + boxes[a].hi[axis] <
>                               boxes[b].lo[axis] + boxes[b].hi[axis];
>                      });
>     // A single piece stands on both sides.
>     const std::span<std::uint32_t> parts[2] = {some.first(std::max<std::size_t>(half, 1)),
>                                                some.subspan(half)};
>     for (int k = 0; k < 2; ++k) {
>       const Box box = around(boxes, parts[k]);
>       const std::uint32_t child =
>           parts[k].size() == 1 ? parts[k][0] | trial::kIsPiece : grow(p, boxes, parts[k]);
>       std::copy(box.lo, box.lo + 3, p.nodes[at].lo[k]);
>       std::copy(box.hi, box.hi + 3, p.nodes[at].hi[k]);
>       p.nodes[at].child[k] = child;
>     }
>     return at;
>   }
> };
>
> }  // namespace fg::brep
>
> namespace {
>
> using Clock = std::chrono::steady_clock;
> using fg::Vec3;
> using fg::brep::PatchFace;
> constexpr double kInf = std::numeric_limits<double>::infinity();
> constexpr unsigned kThreads = 8;
>
> template <class Work>
> double timed(std::size_t n, const Work& work) {
>   const Clock::time_point start = Clock::now();
>   std::vector<std::thread> pool;
>   for (unsigned k = 0; k < kThreads; ++k) {
>     pool.emplace_back([&work, k, n] {
>       for (std::size_t i = k; i < n; i += kThreads) {
>         work(i);
>       }
>     });
>   }
>   for (std::thread& t : pool) {
>     t.join();
>   }
>   return std::chrono::duration<double>(Clock::now() - start).count();
> }
>
> // The distance to the nearest edge of a freeform face.
> double edge(const fg::brep::FaceSet::Data& d, const Vec3& p) {
>   double best = kInf;
>   for (const fg::brep::PFace& f : d.faces) {
>     if (f.free != nullptr) {
>       for_edges(
>           d.edges, f, [&](const fg::Box3& b) { return fg::brep::box_distance(b, p) > best; },
>           [&](std::uint32_t i) {
>             best = std::min(best, nearest_on(d, d.edges[f.trim[i].edge], p).distance.hi());
>             return true;
>           });
>     }
>   }
>   return best;
> }
>
> struct Foot {
>   double lo = kInf;
>   double hi = kInf;
>   int side = 0;
> };
>
> // The processor's answer: the nearest of the faces, the one with the nearest box first.
> Foot nearest(const std::vector<const PatchFace*>& faces, const fg::trial::Query& query) {
>   const Vec3& p = query.at;
>   thread_local std::vector<std::pair<double, const PatchFace*>> order;
>   order.clear();
>   for (const PatchFace* f : faces) {
>     order.emplace_back(fg::brep::box_distance(f->box(), p), f);
>   }
>   std::sort(order.begin(), order.end());
>   Foot out{query.edge, query.edge, 0};
>   thread_local std::vector<fg::brep::PatchFoot> feet;
>   feet.clear();
>   for (const auto& [away, f] : order) {
>     if (away > out.hi) {
>       break;
>     }
>     feet.push_back(f->nearest(p, out.hi));
>     out.hi = std::min(out.hi, feet.back().hi);
>   }
>   bool first = query.edge > out.hi;
>   out.lo = first ? kInf : query.edge;
>   for (const fg::brep::PatchFoot& foot : feet) {
>     if (foot.lo < kInf && !(foot.lo > out.hi)) {
>       out.lo = std::min(out.lo, foot.lo);
>       out.side = first || out.side == foot.side ? foot.side : 0;
>       first = false;
>     }
>   }
>   return out;
> }
>
> struct Settings {
>   std::size_t points = 200000;
>   std::size_t check = 20000;
> };
>
> bool measure(const fg::brep::FaceSet& set, const fg::trial::Part& part,
>              const std::vector<const PatchFace*>& faces,
>              const std::vector<fg::trial::Query>& points, const Settings& settings,
>              const char* where) {
>   std::vector<fg::trial::Answer> card;
>   double kernel = 0.0;
>   double total = 0.0;
>   std::string why;
>   if (!fg::trial::search(part, points, card, kernel, total, why)) {
>     std::printf("  the GPU failed: %s\n", why.c_str());
>     return false;
>   }
>   const std::size_t n = std::min(points.size(), settings.check);
>   std::vector<Foot> feet(n);
>   const double search = timed(n, [&](std::size_t i) { feet[i] = nearest(faces, points[i]); });
>   std::vector<double> whole_of(n);
>   const double whole = timed(n, [&](std::size_t i) { whole_of[i] = set.eval(points[i].at).clear; });
>
>   std::vector<std::size_t> back;
>   std::size_t open = 0;
>   double looks = 0.0;
>   for (std::size_t i = 0; i < card.size(); ++i) {
>     looks += card[i].looks;
>     open += card[i].open;
>     if (card[i].open != 0 && back.size() < n) {
>       back.push_back(i);
>     }
>   }
>   // The same few over and over when there are few, so that starting the threads does not count.
>   std::vector<double> redone(back.empty() ? 0 : std::max<std::size_t>(back.size(), 2000));
>   const double again = timed(redone.size(), [&](std::size_t i) {
>     redone[i] = nearest(faces, points[back[i % back.size()]]).lo;
>   });
>   const double one = back.empty() ? 0.0 : again / static_cast<double>(redone.size());
>   std::size_t apart = 0;
>   std::size_t sides = 0;
>   double worst = 0.0;
>   double widest = 0.0;
>   for (std::size_t i = 0; i < n; ++i) {
>     const fg::trial::Answer& a = card[i];
>     const Foot& f = feet[i];
>     if (a.open != 0) {
>       continue;
>     }
>     const double lo = a.lo;
>     const double hi = a.hi;
>     const double off = std::max(lo - f.hi, f.lo - hi);
>     apart += off > 0.0 ? 1 : 0;
>     worst = std::max(worst, off);
>     widest = std::max(widest, hi - lo);
>     sides += a.side * f.side < 0 ? 1 : 0;
>   }
>   const double per = 1.0 / static_cast<double>(n);
>   const double all = static_cast<double>(points.size());
>   const double gpu = total / all + one * static_cast<double>(open) / all;
>   std::printf(
>       "  %-6s GPU %.2f M/s (kernel %.2f), with those handed back %.3f M/s | 8 threads %.3f M/s, "
>       "whole answer %.3f M/s | %.1fx\n",
>       where, 1e-6 * all / total, 1e-6 * all / kernel, 1e-6 / gpu, 1e-6 / (search * per),
>       1e-6 / (whole * per), search * per / gpu);
>   std::printf(
>       "         apart %zu (%.1e), sides %zu, widest %.1e, handed back %.3f%%, %.1f "
>       "looks\n",
>       apart, worst, sides, widest, 100.0 * static_cast<double>(open) / all, looks / all);
>   std::fflush(stdout);
>   return apart == 0;
> }
>
> bool run(const std::string& file, const Settings& settings) {
>   const auto engine = fg::api::Engine::create();
>   const auto load = engine->load_file(file);
>   const auto name = file.substr(file.find_last_of("/\\") + 1);
>   if (load->wait() != fg::api::JobState::Succeeded || load->scene() == nullptr ||
>       load->scene()->solids.empty()) {
>     std::printf("%s: no solid (%s)\n", name.c_str(), load->failure().c_str());
>     return false;
>   }
>   const std::shared_ptr<const fg::brep::FaceSet> set = load->scene()->solids[0].set;
>   std::vector<const PatchFace*> faces;
>   std::size_t leaves = 0;
>   int most = 0;
>   for (const fg::brep::PFace& f : set->data().faces) {
>     if (f.free != nullptr) {
>       faces.push_back(f.free.get());
>       leaves += f.free->leaves();
>       most = std::max(most, f.free->surface().size());
>     }
>   }
>   if (faces.empty()) {
>     std::printf("%s: no freeform face\n", name.c_str());
>     return true;
>   }
>   const fg::Box3 box = set->info().bounds;
>   const Vec3 size = box.hi - box.lo;
>   std::printf("\n%s: %u faces, %zu freeform, %zu leaves, up to %d control points, %.0f mm\n",
>               name.c_str(), set->info().faces, faces.size(), leaves, most, norm(size));
>   const Clock::time_point start = Clock::now();
>   const fg::trial::Part part = fg::brep::PatchExport::part(faces, 0.5 * (box.lo + box.hi));
>   std::printf("  %zu pieces, %.1f MB, made in %.2f s on one thread\n", part.pieces.size(),
>               static_cast<double>(part.pieces.size() * sizeof(fg::trial::Piece) +
>                                   part.nodes.size() * sizeof(fg::trial::Node)) /
>                   1048576.0,
>               std::chrono::duration<double>(Clock::now() - start).count());
>   std::fflush(stdout);
>   std::mt19937_64 rng(0x5eed'0008);
>   const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>   bool good = true;
>   for (const bool near : {false, true}) {
>     std::vector<Vec3> points;
>     while (points.size() < settings.points) {
>       if (near) {
>         Vec3 at;
>         Vec3 normal;
>         const auto which = static_cast<std::size_t>(unit() * static_cast<double>(faces.size()));
>         if (fg::brep::PatchExport::place(*faces[which], unit, at, normal)) {
>           points.push_back(at + (2.0 * unit() - 1.0) * normal);
>         }
>       } else {
>         points.push_back({box.lo.x + (1.2 * unit() - 0.1) * size.x,
>                           box.lo.y + (1.2 * unit() - 0.1) * size.y,
>                           box.lo.z + (1.2 * unit() - 0.1) * size.z});
>       }
>     }
>     std::vector<fg::trial::Query> queries(points.size());
>     timed(points.size(), [&](std::size_t i) {
>       queries[i] = {points[i], edge(set->data(), points[i])};
>     });
>     good = measure(*set, part, faces, queries, settings, near ? "near" : "around") && good;
>   }
>   return good;
> }
>
> }  // namespace
>
> int main(int argc, char** argv) {
>   Settings settings;
>   bool good = true;
>   for (int i = 1; i < argc; ++i) {
>     const std::string arg = argv[i];
>     if (arg == "--points" && i + 1 < argc) {
>       settings.points = std::strtoull(argv[++i], nullptr, 10);
>     } else if (arg == "--check" && i + 1 < argc) {
>       settings.check = std::strtoull(argv[++i], nullptr, 10);
>     } else {
>       good = run(arg, settings) && good;
>     }
>   }
>   return good ? 0 : 1;
> }
> ```
<!-- context:end -->

## Connections
- [[Clock_9]] - `contains` [EXTRACTED]
- [[Foot_3]] - `contains` [EXTRACTED]
- [[Memory_6]] - `imports` [EXTRACTED]
- [[PatchExport_1]] - `contains` [EXTRACTED]
- [[Settings_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[edge()]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[freeform_trial.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[main()_14]] - `contains` [EXTRACTED]
- [[measure()_1]] - `contains` [EXTRACTED]
- [[nearest()_2]] - `contains` [EXTRACTED]
- [[numeric]] - `imports` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[patch_math.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[run()_8]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[span_35]] - `imports` [EXTRACTED]
- [[string_115]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[timed()_1]] - `contains` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_301
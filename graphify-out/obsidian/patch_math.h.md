---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 153"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# patch_math.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/patch_math.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h) · 414 lines

Recent commits:

- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The arithmetic on one Bezier patch. Internal to src/brep. patch.cpp explains the proof that
// one_low_point() makes.
```

> [!abstract]- Full source (414 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The arithmetic on one Bezier patch. Internal to src/brep. patch.cpp explains the proof that
> // one_low_point() makes.
> #pragma once
>
> #include <algorithm>
> #include <cmath>
> #include <cstddef>
> #include <vector>
>
> #include "fieldgeom/brep/patch.h"
>
> namespace fg::brep::patch {
>
> inline Vec3 place(const Control& c) { return {c.x / c.w, c.y / c.w, c.z / c.w}; }
>
> inline Control minus(const Control& a, const Control& b) {
>   return {a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w};
> }
> inline Control times(double s, const Control& a) { return {s * a.x, s * a.y, s * a.z, s * a.w}; }
> inline void add(Control& to, double s, const Control& a) {
>   to.x += s * a.x;
>   to.y += s * a.y;
>   to.z += s * a.z;
>   to.w += s * a.w;
> }
>
> // The stretch between two cuts that holds t, and where in it t is, from 0 to 1.
> inline std::size_t cell(const std::vector<double>& cuts, double t, double& in) {
>   const auto at = std::upper_bound(cuts.begin() + 1, cuts.end() - 1, t);
>   const auto i = static_cast<std::size_t>(at - cuts.begin()) - 1;
>   in = std::clamp((t - cuts[i]) / (cuts[i + 1] - cuts[i]), 0.0, 1.0);
>   return i;
> }
>
> // The numerator and weight at a place of a patch, with their derivatives.
> struct Jet {
>   Control at, u, v, uu, uv, vv;
> };
>
> // The weights of the control points of a polynomial of degree n at t: for its value and its first
> // two derivatives.
> struct Basis {
>   double b[3][kMaxSurfaceDegree + 1];
>
>   Basis(int n, double t) {
>     const double s = 1.0 - t;
>     double low[kMaxSurfaceDegree + 2] = {1.0};  // of degree n - 2, n - 1, n, one after the other
>     double two[kMaxSurfaceDegree + 2] = {};
>     double one[kMaxSurfaceDegree + 2] = {};
>     if (n >= 2) {
>       two[0] = 1.0;
>     }
>     if (n >= 1) {
>       one[0] = 1.0;
>     }
>     for (int k = 1; k <= n; ++k) {
>       low[k] = t * low[k - 1];
>       for (int i = k - 1; i > 0; --i) {
>         low[i] = s * low[i] + t * low[i - 1];
>       }
>       low[0] *= s;
>       if (k == n - 2) {
>         std::copy(low, low + k + 1, two);
>       }
>       if (k == n - 1) {
>         std::copy(low, low + k + 1, one);
>       }
>     }
>     for (int i = 0; i <= n; ++i) {
>       b[0][i] = low[i];
>       b[1][i] = n * ((i > 0 ? one[i - 1] : 0.0) - (i < n ? one[i] : 0.0));
>       b[2][i] = n < 2
>                     ? 0.0
>                     : n * (n - 1.0) *
>                           ((i > 1 ? two[i - 2] : 0.0) - 2.0 * (i > 0 && i < n ? two[i - 1] : 0.0) +
>                            (i < n - 1 ? two[i] : 0.0));
>     }
>   }
> };
>
> inline Jet evaluate(const Control* c, int du, int dv, double s, double t) {
>   const Basis bu(du, s);
>   const Basis bv(dv, t);
>   constexpr Control kZero{0.0, 0.0, 0.0, 0.0};
>   Jet out{kZero, kZero, kZero, kZero, kZero, kZero};
>   for (int i = 0; i <= du; ++i) {
>     Control row[3] = {kZero, kZero, kZero};
>     for (int j = 0; j <= dv; ++j, ++c) {
>       add(row[0], bv.b[0][j], *c);
>       add(row[1], bv.b[1][j], *c);
>       add(row[2], bv.b[2][j], *c);
>     }
>     add(out.at, bu.b[0][i], row[0]);
>     add(out.u, bu.b[1][i], row[0]);
>     add(out.uu, bu.b[2][i], row[0]);
>     add(out.v, bu.b[0][i], row[1]);
>     add(out.uv, bu.b[1][i], row[1]);
>     add(out.vv, bu.b[0][i], row[2]);
>   }
>   return out;
> }
>
> // The surface's point and derivatives: the numerator divided by the weight.
> inline SurfacePoint divided(const Jet& j) {
>   const double by = 1.0 / j.at.w;
>   const auto xyz = [](const Control& c) { return Vec3{c.x, c.y, c.z}; };
>   SurfacePoint o;
>   o.at = by * xyz(j.at);
>   o.u = by * (xyz(j.u) - j.u.w * o.at);
>   o.v = by * (xyz(j.v) - j.v.w * o.at);
>   o.uu = by * (xyz(j.uu) - j.uu.w * o.at - (2.0 * j.u.w) * o.u);
>   o.uv = by * (xyz(j.uv) - j.uv.w * o.at - j.u.w * o.v - j.v.w * o.u);
>   o.vv = by * (xyz(j.vv) - j.vv.w * o.at - (2.0 * j.v.w) * o.v);
>   return o;
> }
>
> // The two halves of a patch: cut in u (by = 0) or in v (by = 1).
> inline void halve(const Control* c, int du, int dv, int by, Control* low, Control* high) {
>   const int n = by == 0 ? du : dv;
>   const int lines = by == 0 ? dv + 1 : du + 1;
>   const int step = by == 0 ? dv + 1 : 1;
>   const int next = by == 0 ? 1 : dv + 1;
>   Control b[kMaxSurfaceDegree + 1];
>   for (int k = 0; k < lines; ++k) {
>     const int first = k * next;
>     for (int i = 0; i <= n; ++i) {
>       b[i] = c[first + i * step];
>     }
>     low[first] = b[0];
>     high[first + n * step] = b[n];
>     for (int r = 1; r <= n; ++r) {
>       for (int i = 0; i + r <= n; ++i) {
>         b[i] = {0.5 * (b[i].x + b[i + 1].x), 0.5 * (b[i].y + b[i + 1].y),
>                 0.5 * (b[i].z + b[i + 1].z), 0.5 * (b[i].w + b[i + 1].w)};
>       }
>       low[first + r * step] = b[0];
>       high[first + (n - r) * step] = b[n - r];
>     }
>   }
> }
>
> // The part of a patch between t0 and t1 in u (by = 0) or in v (by = 1), in place.
> inline void keep(Control* c, int du, int dv, int by, double t0, double t1) {
>   const int n = by == 0 ? du : dv;
>   const int lines = by == 0 ? dv + 1 : du + 1;
>   const int step = by == 0 ? dv + 1 : 1;
>   const int next = by == 0 ? 1 : dv + 1;
>   Control b[kMaxSurfaceDegree + 1];
>   for (int k = 0; k < lines; ++k) {
>     Control* line = c + k * next;
>     Control out[kMaxSurfaceDegree + 1];
>     // Control point number j: the scheme fed t1 in j of its steps and t0 in the others.
>     for (int j = 0; j <= n; ++j) {
>       for (int i = 0; i <= n; ++i) {
>         b[i] = line[i * step];
>       }
>       for (int r = 1; r <= n; ++r) {
>         const double t = r <= j ? t1 : t0;
>         for (int i = 0; i + r <= n; ++i) {
>           b[i] = {(1.0 - t) * b[i].x + t * b[i + 1].x, (1.0 - t) * b[i].y + t * b[i + 1].y,
>                   (1.0 - t) * b[i].z + t * b[i + 1].z, (1.0 - t) * b[i].w + t * b[i + 1].w};
>         }
>       }
>       out[j] = b[0];
>     }
>     for (int i = 0; i <= n; ++i) {
>       line[i * step] = out[i];
>     }
>   }
> }
>
> // Is the patch longer in u (0) or in v (1)?
> inline int longer(const Control* c, int du, int dv) {
>   double long_u = 0.0;
>   double long_v = 0.0;
>   const int row = dv + 1;
>   for (int j = 0; j <= dv; j += dv) {
>     double sum = 0.0;
>     for (int i = 0; i < du; ++i) {
>       sum += norm(place(c[(i + 1) * row + j]) - place(c[i * row + j]));
>     }
>     long_u = std::max(long_u, sum);
>   }
>   for (int i = 0; i <= du; i += du) {
>     double sum = 0.0;
>     for (int j = 0; j < dv; ++j) {
>       sum += norm(place(c[i * row + j + 1]) - place(c[i * row + j]));
>     }
>     long_v = std::max(long_v, sum);
>   }
>   return long_u >= long_v ? 0 : 1;
> }
>
> // Walks from (s, t) to a low point of the distance to p on the patch, sides included, and returns
> // what the patch is there.
> inline Jet low_point(const Control* c, int du, int dv, const Vec3& p, double& s, double& t) {
>   Jet jet = evaluate(c, du, dv, s, t);
>   SurfacePoint q = divided(jet);
>   double far = dot(q.at - p, q.at - p);
>   for (int round = 0; round < 24; ++round) {
>     const Vec3 d = q.at - p;
>     const double gu = dot(d, q.u);
>     const double gv = dot(d, q.v);
>     const double e = dot(q.u, q.u);
>     const double f = dot(q.u, q.v);
>     const double g = dot(q.v, q.v);
>     // A parameter that stands at a side and wants to leave through it stays there.
>     const bool stay_u = (s <= 0.0 && gu >= 0.0) || (s >= 1.0 && gu <= 0.0);
>     const bool stay_v = (t <= 0.0 && gv >= 0.0) || (t >= 1.0 && gv <= 0.0);
>     double ds = 0.0;
>     double dt = 0.0;
>     double a = e + dot(d, q.uu);
>     double m = f + dot(d, q.uv);
>     double b = g + dot(d, q.vv);
>     if (!stay_u && !stay_v) {
>       if (!(a > 0.0 && b > 0.0 && a * b - m * m > 1e-12 * a * b)) {
>         a = e;  // not a bowl here: go down along the tangent plane instead
>         m = f;
>         b = g;
>       }
>       const double det = a * b - m * m;
>       if (det > 1e-14 * a * b) {
>         ds = (m * gv - b * gu) / det;
>         dt = (m * gu - a * gv) / det;
>       } else if (e > 0.0 || g > 0.0) {
>         ds = e > 0.0 ? -gu / (2.0 * e) : 0.0;
>         dt = g > 0.0 ? -gv / (2.0 * g) : 0.0;
>       }
>     } else if (!stay_u) {
>       ds = -gu / (a > 1e-3 * e ? a : e);
>     } else if (!stay_v) {
>       dt = -gv / (b > 1e-3 * g ? b : g);
>     }
>     if (!std::isfinite(ds) || !std::isfinite(dt)) {
>       break;
>     }
>     bool better = false;
>     for (int half = 0; half < 8 && !better; ++half) {
>       const double s1 = std::clamp(s + ds, 0.0, 1.0);
>       const double t1 = std::clamp(t + dt, 0.0, 1.0);
>       if (std::fabs(s1 - s) + std::fabs(t1 - t) < 1e-15) {
>         break;
>       }
>       const Jet next = evaluate(c, du, dv, s1, t1);
>       const SurfacePoint n = divided(next);
>       const double there = dot(n.at - p, n.at - p);
>       if (there < far) {
>         better = true;
>         const double moved = std::fabs(s1 - s) + std::fabs(t1 - t);
>         s = s1;
>         t = t1;
>         jet = next;
>         q = n;
>         far = there;
>         if (moved < 1e-12) {
>           return jet;
>         }
>       }
>       ds *= 0.25;
>       dt *= 0.25;
>     }
>     if (!better) {
>       break;
>     }
>   }
>   return jet;
> }
>
> // Is it proven that the distance to p has one low point on the patch, sides included? `jet` is
> // the patch at (s, t), where the surface is r from p. `lower` receives a lower bound of the
> // distance anywhere on the patch, proven or not. `err`: how far places of the patch may be off.
> // patch.cpp explains the proof.
> inline bool one_low_point(const Control* c, int du, int dv, const Vec3& p, const Jet& jet, double r,
>                           double s, double t, double err, double& lower) {
>   constexpr int kWide = 2 * kMaxSurfaceDegree + 1;
>   const int size = (du + 1) * (dv + 1);
>   const int row = 2 * dv + 1;
>   const int all = (2 * du + 1) * row;
>   // The proof holds in whatever way the patch is run through. Multiplying row i by a power i of
>   // some factor runs through it at another pace, and the factors are chosen so that the weights at
>   // the two ends are about the same. On an arc the weight then changes with the square of its
>   // length and no longer with the length, which keeps it out of the second derivatives.
>   const int last = size - 1;
>   const double pace_u = 1.0 + ((c[0].w + c[dv].w) / (c[last - dv].w + c[last].w) - 1.0) / du;
>   const double pace_v = 1.0 + ((c[0].w + c[last - dv].w) / (c[dv].w + c[last].w) - 1.0) / dv;
>   // The control points of X - p w and w, each times how often it counts in a product of two.
>   Control a[(kMaxSurfaceDegree + 1) * (kMaxSurfaceDegree + 1)];
>   double most = 0.0;  // the farthest control point, squared
>   double least_w = 1e300;
>   double most_w = 0.0;
>   double step_u = 0.0;  // the largest steps of the weight
>   double step_v = 0.0;
>   double of_u = 1.0;
>   double turn_u = 1.0;
>   Control even[(kMaxSurfaceDegree + 1) * (kMaxSurfaceDegree + 1)];
>   for (int i = 0; i <= du; ++i) {
>     double of_v = 1.0;
>     double turn_v = turn_u;
>     for (int j = 0; j <= dv; ++j) {
>       const int at = i * (dv + 1) + j;
>       even[at] = times(turn_v, c[at]);
>       turn_v *= pace_v;
>       const Control& k = even[at];
>       const Control q{k.x - p.x * k.w, k.y - p.y * k.w, k.z - p.z * k.w, k.w};
>       most = std::max(most, (q.x * q.x + q.y * q.y + q.z * q.z) / (q.w * q.w));
>       least_w = std::min(least_w, k.w);
>       most_w = std::max(most_w, k.w);
>       step_u = i > 0 ? std::max(step_u, std::fabs(k.w - even[at - dv - 1].w)) : step_u;
>       step_v = j > 0 ? std::max(step_v, std::fabs(k.w - even[at - 1].w)) : step_v;
>       a[at] = times(of_u * of_v, q);
>       of_v = of_v * (dv - j) / (j + 1);
>     }
>     of_u = of_u * (du - i) / (i + 1);
>     turn_u *= pace_u;
>   }
>   // The control values of |X - p w|^2 and w^2, polynomials of twice the degrees, still times how
>   // often they count.
>   double far[kWide * kWide];
>   double weight[kWide * kWide];
>   std::fill(far, far + all, 0.0);
>   std::fill(weight, weight + all, 0.0);
>   for (int m = 0; m < size; ++m) {
>     const int first = m / (dv + 1) * row + m % (dv + 1);
>     far[2 * first] += a[m].x * a[m].x + a[m].y * a[m].y + a[m].z * a[m].z;
>     weight[2 * first] += a[m].w * a[m].w;
>     const Control twice = times(2.0, a[m]);
>     for (int i = m / (dv + 1), n = m + 1; n < size; ++i) {
>       const int end = (i + 1) * (dv + 1);
>       for (int at = first + i * row + n % (dv + 1); n < end; ++n, ++at) {
>         far[at] += twice.x * a[n].x + twice.y * a[n].y + twice.z * a[n].z;
>         weight[at] += twice.w * a[n].w;
>       }
>     }
>   }
>   // Every sum above is off by less than this share of `most` times its weight.
>   const double share = 4.5e-16 * (size + 10);
>   double least = 1e300;
>   for (int k = 0; k < all; ++k) {
>     least = std::min(least, far[k] / weight[k]);
>   }
>   lower = std::sqrt(std::max(0.0, least - share * most));
>   if (!(du * step_u + dv * step_v < 0.49 * least_w)) {
>     return false;
>   }
>   // h = |X - p w|^2 - (r w)^2, and the differences of its control values.
>   double* h = far;
>   of_u = 1.0;
>   for (int i = 0, at = 0; i <= 2 * du; ++i) {
>     double of_v = 1.0;
>     for (int j = 0; j < row; ++j, ++at) {
>       h[at] = (far[at] - r * r * weight[at]) / (of_u * of_v);
>       of_v = of_v * (2 * dv - j) / (j + 1);
>     }
>     of_u = of_u * (2 * du - i) / (i + 1);
>   }
>   double uu = 1e300;
>   double vv = 1e300;
>   double uv = 0.0;
>   for (int i = 0, at = 0; i <= 2 * du; ++i) {
>     for (int j = 0; j < row; ++j, ++at) {
>       if (i + 2 <= 2 * du) {
>         uu = std::min(uu, h[at + 2 * row] - 2.0 * h[at + row] + h[at]);
>       }
>       if (j + 2 < row) {
>         vv = std::min(vv, h[at + 2] - 2.0 * h[at + 1] + h[at]);
>       }
>       if (i < 2 * du && j + 1 < row) {
>         uv = std::max(uv, std::fabs(h[at + row + 1] - h[at + row] - h[at + 1] + h[at]));
>       }
>     }
>   }
>   const double off = 4.0 * share * (most + r * r) * most_w * most_w;
>   uu = 2.0 * du * (2.0 * du - 1.0) * (uu - off);
>   vv = 2.0 * dv * (2.0 * dv - 1.0) * (vv - off);
>   uv = 4.0 * du * dv * (uv + off);
>   if (!(uu > 0.0) || !(vv > 0.0) || !(uu * vv > 1.000001 * uv * uv)) {
>     return false;
>   }
>   // The tangent plane of h at (s, t) is lowest at a corner of the patch. At the other pace the
>   // place is (s1, t1), and h there has the slopes of the patch as given times a few factors.
>   const double s1 = s / (s + pace_u * (1.0 - s));
>   const double t1 = t / (t + pace_v * (1.0 - t));
>   const double ku = 1.0 - s1 + pace_u * s1;
>   const double kv = 1.0 - t1 + pace_v * t1;
>   double grown = 1.0;
>   for (int i = 0; i < 2 * du; ++i) {
>     grown *= ku;
>   }
>   for (int j = 0; j < 2 * dv; ++j) {
>     grown *= kv;
>   }
>   const double by_u = grown * pace_u / (ku * ku);
>   const double by_v = grown * pace_v / (kv * kv);
>   const auto slope = [&](const Control& by) {
>     const Control& q = jet.at;
>     return (q.x - p.x * q.w) * (by.x - p.x * by.w) + (q.y - p.y * q.w) * (by.y - p.y * by.w) +
>            (q.z - p.z * q.w) * (by.z - p.z * by.w) - r * r * q.w * by.w;
>   };
>   const auto length = [&](const Control& by) {
>     return norm(Vec3{by.x - p.x * by.w, by.y - p.y * by.w, by.z - p.z * by.w}) +
>            r * std::fabs(by.w);
>   };
>   const double gu = by_u * slope(jet.u);
>   const double gv = by_v * slope(jet.v);
>   const double drop = std::min({-s1 * gu, (1.0 - s1) * gu, 0.0}) +
>                       std::min({-t1 * gv, (1.0 - t1) * gv, 0.0}) -
>                       err * jet.at.w * (by_u * length(jet.u) + by_v * length(jet.v));
>   lower = std::max(lower, std::sqrt(std::max(0.0, r * r + 2.0 * drop / (least_w * least_w))));
>   return true;
> }
>
> }  // namespace fg::brep::patch
> ```
<!-- context:end -->

## Connections
- [[Basis]] - `contains` [EXTRACTED]
- [[Jet]] - `contains` [EXTRACTED]
- [[add()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cell()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[divided()]] - `contains` [EXTRACTED]
- [[evaluate()]] - `contains` [EXTRACTED]
- [[freeform_trial.cpp]] - `imports` [EXTRACTED]
- [[freeform_trial.cpp_1]] - `imports` [EXTRACTED]
- [[halve()]] - `contains` [EXTRACTED]
- [[keep()]] - `contains` [EXTRACTED]
- [[longer()]] - `contains` [EXTRACTED]
- [[low_point()]] - `contains` [EXTRACTED]
- [[minus()]] - `contains` [EXTRACTED]
- [[one_low_point()]] - `contains` [EXTRACTED]
- [[patch.cpp]] - `imports` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[patch_pieces.cpp]] - `imports` [EXTRACTED]
- [[patch_ray.cpp]] - `imports` [EXTRACTED]
- [[patch_trim.cpp]] - `imports` [EXTRACTED]
- [[place()]] - `contains` [EXTRACTED]
- [[times()_2]] - `contains` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153
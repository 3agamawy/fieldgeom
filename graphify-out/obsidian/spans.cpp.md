---
source_file: "src/view/spans.cpp"
type: "code"
community: "Community 249"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# spans.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/view/spans.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.cpp) · 287 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (287 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "spans.h"
>
> #include <algorithm>
> #include <cmath>
> #include <limits>
>
> namespace fg::view::spans {
>
> namespace {
>
> constexpr double kInf = std::numeric_limits<double>::infinity();
> constexpr int kMost = 24;
> constexpr double kClose = 1e-9;  // a root this near to being none, relative, is a close call
>
> // Stretches of the ray's parameter, in increasing order, that do not touch each other.
> struct Set {
>   int n = 0;
>   double a[kMost];
>   double b[kMost];
>   bool sure = true;
>
>   void add(double from, double to) {
>     if (!(from < to)) return;
>     if (n > 0 && from <= b[n - 1]) {
>       b[n - 1] = std::max(b[n - 1], to);
>       return;
>     }
>     if (n == kMost) {
>       sure = false;
>       return;
>     }
>     a[n] = from;
>     b[n] = to;
>     ++n;
>   }
> };
>
> Set all() {
>   Set s;
>   s.add(-kInf, kInf);
>   return s;
> }
>
> Set unite(const Set& x, const Set& y) {
>   Set s;
>   s.sure = x.sure && y.sure;
>   int i = 0;
>   int j = 0;
>   while (i < x.n || j < y.n) {
>     if (j == y.n || (i < x.n && x.a[i] <= y.a[j])) {
>       s.add(x.a[i], x.b[i]);
>       ++i;
>     } else {
>       s.add(y.a[j], y.b[j]);
>       ++j;
>     }
>   }
>   return s;
> }
>
> Set intersect(const Set& x, const Set& y) {
>   Set s;
>   s.sure = x.sure && y.sure;
>   int i = 0;
>   int j = 0;
>   while (i < x.n && j < y.n) {
>     s.add(std::max(x.a[i], y.a[j]), std::min(x.b[i], y.b[j]));
>     (x.b[i] < y.b[j] ? i : j) += 1;
>   }
>   return s;
> }
>
> Set complement(const Set& x) {
>   Set s;
>   s.sure = x.sure;
>   double from = -kInf;
>   for (int i = 0; i < x.n; ++i) {
>     s.add(from, x.a[i]);
>     from = x.b[i];
>   }
>   s.add(from, kInf);
>   return s;
> }
>
> // Where A t^2 + 2 B t + C <= 0. `size`: what the coefficients are compared with.
> Set quadratic(double A, double B, double C, double size) {
>   Set s;
>   if (std::abs(A) <= 1e-12 * size) {
>     // A line: 2 B t + C <= 0.
>     if (std::abs(B) <= 1e-12 * size) {
>       s = C <= 0.0 ? all() : Set{};
>       s.sure = std::abs(C) > kClose * size;
>       return s;
>     }
>     const double root = -C / (2.0 * B);
>     B > 0.0 ? s.add(-kInf, root) : s.add(root, kInf);
>     s.sure = std::abs(A) == 0.0;
>     return s;
>   }
>   const double disc = B * B - A * C;
>   const bool close = std::abs(disc) <= kClose * (B * B + std::abs(A * C));
>   if (disc < 0.0) {
>     s = A > 0.0 ? Set{} : all();
>     s.sure = !close;
>     return s;
>   }
>   const double r = std::sqrt(disc);
>   const double t0 = std::min((-B - r) / A, (-B + r) / A);
>   const double t1 = std::max((-B - r) / A, (-B + r) / A);
>   if (A > 0.0) {
>     s.add(t0, t1);
>   } else {
>     s.add(-kInf, t0);
>     s.add(t1, kInf);
>   }
>   s.sure = !close;
>   return s;
> }
>
> // Where abs(o + t d) <= h.
> Set slab(double o, double d, double h) {
>   Set s;
>   if (d == 0.0) {
>     s = std::abs(o) <= h ? all() : Set{};
>     s.sure = std::abs(std::abs(o) - h) > kClose * (1.0 + h);
>     return s;
>   }
>   const double t0 = (-h - o) / d;
>   const double t1 = (h - o) / d;
>   s.add(std::min(t0, t1), std::max(t0, t1));
>   return s;
> }
>
> Set piece_spans(const Piece& p, const Ray& ray) {
>   const double w[3] = {ray.origin.x, ray.origin.y, ray.origin.z};
>   const double v[3] = {ray.way.x, ray.way.y, ray.way.z};
>   double o[3];
>   double d[3];
>   for (int i = 0; i < 3; ++i) {
>     o[i] = p.m[i][0] * w[0] + p.m[i][1] * w[1] + p.m[i][2] * w[2] + p.c[i];
>     d[i] = p.m[i][0] * v[0] + p.m[i][1] * v[1] + p.m[i][2] * v[2];
>   }
>   const double dd = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
>   const prim::Params& q = p.params;
>   const auto ball = [&](double r, double dz) {
>     const double z = o[2] - dz;
>     return quadratic(dd, o[0] * d[0] + o[1] * d[1] + z * d[2],
>                      o[0] * o[0] + o[1] * o[1] + z * z - r * r, dd);
>   };
>   const auto tube = [&](double r) {
>     return quadratic(d[0] * d[0] + d[1] * d[1], o[0] * d[0] + o[1] * d[1],
>                      o[0] * o[0] + o[1] * o[1] - r * r, dd);
>   };
>   switch (p.kind) {
>     case compile::LeafKind::Plane: {
>       // Inside where dot(n, p) <= dist.
>       const double nd = q[0] * d[0] + q[1] * d[1] + q[2] * d[2];
>       const double no = q[0] * o[0] + q[1] * o[1] + q[2] * o[2] - q[3];
>       const double nn = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2]);
>       Set s;
>       if (std::abs(nd) <= 1e-12 * nn * std::sqrt(dd)) {
>         s = no <= 0.0 ? all() : Set{};
>         s.sure = false;  // the ray runs along the plane
>         return s;
>       }
>       nd > 0.0 ? s.add(-kInf, -no / nd) : s.add(-no / nd, kInf);
>       return s;
>     }
>     case compile::LeafKind::Sphere:
>       return ball(q[0], 0.0);
>     case compile::LeafKind::Box:
>       return intersect(intersect(slab(o[0], d[0], q[0]), slab(o[1], d[1], q[1])),
>                        slab(o[2], d[2], q[2]));
>     case compile::LeafKind::Cylinder:
>       return intersect(tube(q[0]), slab(o[2], d[2], q[1]));
>     case compile::LeafKind::Capsule:
>       return unite(intersect(tube(q[0]), slab(o[2], d[2], q[1])),
>                    unite(ball(q[0], -q[1]), ball(q[0], q[1])));
>     case compile::LeafKind::Cone: {
>       // Radius r1 at z = -h and r2 at z = +h: x^2 + y^2 <= (a z + b)^2 between the two ends.
>       const double a = q[2] > 0.0 ? (q[1] - q[0]) / (2.0 * q[2]) : 0.0;
>       const double b = 0.5 * (q[0] + q[1]);
>       const double rz = a * o[2] + b;
>       Set side = quadratic(d[0] * d[0] + d[1] * d[1] - a * a * d[2] * d[2],
>                            o[0] * d[0] + o[1] * d[1] - a * d[2] * rz,
>                            o[0] * o[0] + o[1] * o[1] - rz * rz, dd);
>       return intersect(side, slab(o[2], d[2], q[2]));
>     }
>     default: {
>       Set s;
>       s.sure = false;
>       return s;
>     }
>   }
> }
>
> }  // namespace
>
> bool possible(const compile::Program& program) {
>   if (!program.bounds.is_finite() || program.tape.empty()) return false;
>   for (const compile::Leaf& leaf : program.leaves) {
>     switch (leaf.kind) {
>       case compile::LeafKind::Plane:
>       case compile::LeafKind::Sphere:
>       case compile::LeafKind::Box:
>       case compile::LeafKind::Cylinder:
>       case compile::LeafKind::Capsule:
>       case compile::LeafKind::Cone:
>         break;
>       default:
>         return false;
>     }
>   }
>   for (const compile::Instr& in : program.tape) {
>     switch (in.op) {
>       case compile::Op::Leaf:
>       case compile::Op::Min:
>       case compile::Op::Max:
>       case compile::Op::Neg:
>         break;
>       default:
>         return false;
>     }
>   }
>   return true;
> }
>
> Tape prepare(const compile::Program& program) {
>   Tape out;
>   out.tape = program.tape;
>   out.pieces.reserve(program.leaves.size());
>   for (const compile::Leaf& leaf : program.leaves) {
>     Piece p;
>     p.kind = leaf.kind;
>     p.params = leaf.params;
>     if (!leaf.place.identity) {
>       for (int i = 0; i < 3; ++i) {
>         for (int j = 0; j < 3; ++j) p.m[i][j] = leaf.place.to_local.m[i][j].mid();
>       }
>       p.c[0] = leaf.place.to_local.c.x.mid();
>       p.c[1] = leaf.place.to_local.c.y.mid();
>       p.c[2] = leaf.place.to_local.c.z.mid();
>     }
>     out.pieces.push_back(p);
>   }
>   return out;
> }
>
> Answer follow(const Tape& tape, const Ray& ray, double from, double guard) {
>   Answer out;
>   std::vector<Set> slots(tape.tape.size());
>   for (std::size_t i = 0; i < tape.tape.size(); ++i) {
>     const compile::Instr& in = tape.tape[i];
>     switch (in.op) {
>       case compile::Op::Leaf:
>         slots[i] = piece_spans(tape.pieces[in.a], ray);
>         break;
>       case compile::Op::Min:
>         slots[i] = unite(slots[in.a], slots[in.b]);
>         break;
>       case compile::Op::Max:
>         slots[i] = intersect(slots[in.a], slots[in.b]);
>         break;
>       case compile::Op::Neg:
>         slots[i] = complement(slots[in.a]);
>         break;
>       default:
>         return out;
>     }
>   }
>   const Set& s = slots.back();
>   if (!s.sure) return out;
>   for (int i = 0; i < s.n; ++i) {
>     if (s.b[i] <= from) continue;
>     if (s.a[i] <= from) return out;           // the ray starts in the material
>     if (s.b[i] - s.a[i] < guard) return out;  // a sliver
>     if (i > 0 && s.a[i] - s.b[i - 1] < guard && s.b[i - 1] > from - guard) return out;
>     out.kind = Kind::Entry;
>     out.t = s.a[i];
>     return out;
>   }
>   out.kind = Kind::Miss;
>   return out;
> }
>
> }  // namespace fg::view::spans
> ```
<!-- context:end -->

## Connections
- [[Set]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[all()_1]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[complement()]] - `contains` [EXTRACTED]
- [[follow()_3]] - `contains` [EXTRACTED]
- [[intersect()]] - `contains` [EXTRACTED]
- [[limits_2]] - `imports` [EXTRACTED]
- [[piece_spans()]] - `contains` [EXTRACTED]
- [[possible()]] - `contains` [EXTRACTED]
- [[prepare()]] - `contains` [EXTRACTED]
- [[quadratic()]] - `contains` [EXTRACTED]
- [[slab()]] - `contains` [EXTRACTED]
- [[spans.h]] - `imports` [EXTRACTED]
- [[unite()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249
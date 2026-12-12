---
source_file: "src/mesh/elements.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# elements.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/mesh/elements.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/elements.cpp) · 247 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-06 · `fb17f2e1c` · mesh: the surface of a field as triangles, checked against the field

> [!abstract]- Full source (247 lines)
> ```cpp
> #include "elements.h"
>
> #include <algorithm>
> #include <cmath>
> #include <limits>
> #include <utility>
>
> namespace fg::mesh {
> namespace {
>
> constexpr double kInf = std::numeric_limits<double>::infinity();
>
> double& at(Vec3& v, int k) { return k == 0 ? v.x : k == 1 ? v.y : v.z; }
> double at(const Vec3& v, int k) { return k == 0 ? v.x : k == 1 ? v.y : v.z; }
> Vec3 unit(const Vec3& v, const Vec3& otherwise) {
>   const double l = norm(v);
>   return l > 0.0 && std::isfinite(l) ? v / l : otherwise;
> }
>
> }  // namespace
>
> Elements::Elements(const compile::Program& program) : program_(program) {
>   // From the root down: which level of every leaf's own distance ends up on the surface. An
>   // offset by c moves the surface to where the shape below it has the distance c.
>   struct Todo {
>     std::uint32_t instr;
>     double level;
>     bool flipped;
>   };
>   if (program.tape.empty()) return;
>   std::vector<Todo> todo{{static_cast<std::uint32_t>(program.tape.size() - 1), 0.0, false}};
>   while (!todo.empty()) {
>     const Todo t = todo.back();
>     todo.pop_back();
>     const compile::Instr& in = program.tape[t.instr];
>     switch (in.op) {
>       case compile::Op::Leaf:
>         add_leaf(program.leaves[in.a], in.a, t.level, t.flipped);
>         break;
>       case compile::Op::Min:
>       case compile::Op::Max:
>         todo.push_back({in.b, t.level, t.flipped});
>         todo.push_back({in.a, t.level, t.flipped});
>         break;
>       case compile::Op::Neg:
>         todo.push_back({in.a, -t.level, !t.flipped});
>         break;
>       case compile::Op::Offset:
>         todo.push_back({in.a, t.level + in.c.mid(), t.flipped});
>         break;
>       case compile::Op::MinRange:
>       case compile::Op::MaxRange:
>         break;  // reserved: nothing emits these
>     }
>   }
> }
>
> void Elements::add_leaf(const compile::Leaf& leaf, std::uint32_t index, double level,
>                         bool flipped) {
>   Place place;
>   for (int i = 0; i < 3; ++i) {
>     for (int j = 0; j < 3; ++j) place.m[i][j] = leaf.place.to_local.m[i][j].mid();
>   }
>   place.c = leaf.place.to_local.c.mid();
>   place.stretch = leaf.place.stretch.mid();
>   place.level = level / place.stretch;
>   place.leaf = index;
>   const double grow = place.level;
>   place.rounded = grow > 0.0;
>
>   Element base;
>   base.flipped = flipped;
>   base.place = static_cast<std::uint32_t>(places_.size());
>   const prim::Params& k = leaf.params;
>   const auto add = [&](Element::Kind kind, std::initializer_list<double> v) -> Element& {
>     Element e = base;
>     e.kind = kind;
>     std::copy(v.begin(), v.end(), e.v);
>     list_.push_back(e);
>     return list_.back();
>   };
>   const auto segment = [&](double r0, double z0, double r1, double z1, double nr, double nz) {
>     add(Element::Kind::Segment,
>         {r0 + grow * nr, z0 + grow * nz, r1 + grow * nr, z1 + grow * nz, nr, nz});
>   };
>   const auto arc = [&](double r, double z, double radius, int out, int up) {
>     if (!(radius > 0.0)) return;
>     Element& e = add(Element::Kind::Arc, {r, z, radius});
>     e.side[0] = static_cast<signed char>(out);
>     e.side[1] = static_cast<signed char>(up);
>   };
>   switch (leaf.kind) {
>     case compile::LeafKind::Plane: {
>       const double l = std::sqrt(k[0] * k[0] + k[1] * k[1] + k[2] * k[2]);
>       add(Element::Kind::Plane, {k[0] / l, k[1] / l, k[2] / l, k[3] / l + grow});
>       break;
>     }
>     case compile::LeafKind::Sphere:
>       arc(0.0, 0.0, k[0] + grow, 0, 0);
>       break;
>     case compile::LeafKind::Torus:
>       arc(k[0], 0.0, k[1] + grow, 0, 0);
>       break;
>     case compile::LeafKind::Capsule:
>       add(Element::Kind::Segment, {k[0] + grow, -k[1], k[0] + grow, k[1], 1.0, 0.0});
>       arc(0.0, -k[1], k[0] + grow, 0, -1);
>       arc(0.0, k[1], k[0] + grow, 0, 1);
>       places_.push_back(place);
>       places_.back().rounded = true;  // the wall runs into the two halves of a sphere
>       return;
>     case compile::LeafKind::Cylinder:
>     case compile::LeafKind::Cone: {
>       const bool cone = leaf.kind == compile::LeafKind::Cone;
>       const double r1 = k[0];
>       const double r2 = cone ? k[1] : k[0];
>       const double h = cone ? k[2] : k[1];
>       const double l = hypot2(2.0 * h, r2 - r1);
>       segment(r1, -h, r2, h, 2.0 * h / l, (r1 - r2) / l);
>       if (r1 > 0.0) segment(0.0, -h, r1, -h, 0.0, -1.0);
>       if (r2 > 0.0) segment(0.0, h, r2, h, 0.0, 1.0);
>       if (grow > 0.0) {
>         arc(r1, -h, grow, cone ? 0 : 1, cone ? 0 : -1);
>         arc(r2, h, grow, cone ? 0 : 1, cone ? 0 : 1);
>       }
>       break;
>     }
>     case compile::LeafKind::Box:
>       for (int s = 0; s < 27; ++s) {
>         const int side[3] = {s % 3 - 1, s / 3 % 3 - 1, s / 9 - 1};
>         const int axes = std::abs(side[0]) + std::abs(side[1]) + std::abs(side[2]);
>         if (axes == 0 || (axes > 1 && !(grow > 0.0))) continue;
>         Element& e = add(Element::Kind::BoxPart, {k[0], k[1], k[2]});
>         for (int a = 0; a < 3; ++a) e.side[a] = static_cast<signed char>(side[a]);
>       }
>       break;
>     case compile::LeafKind::Revolve:
>     case compile::LeafKind::FaceSet:
>     case compile::LeafKind::Sweep:
>       add(Element::Kind::Blob, {});
>       break;
>   }
>   places_.push_back(place);
> }
>
> Seen Elements::see(std::uint32_t index, const Vec3& from) const {
>   const Element& e = list_[index];
>   const Place& place = places_[e.place];
>   Seen out;
>   if (e.kind == Element::Kind::Blob) {
>     const compile::LeafSample s = compile::leaf_eval(program_, place.leaf, from);
>     const double level = place.level * place.stretch;
>     const double lo = s.lower_ok ? s.value.lo() - level : -kInf;
>     const double hi = s.upper_ok ? s.value.hi() - level : kInf;
>     out.distance = lo > 0.0 ? lo : hi < 0.0 ? -hi : 0.0;
>     out.normal = e.flipped ? -s.gradient : s.gradient;
>     out.toward = lo > 0.0 ? -s.gradient : s.gradient;
>     out.point = from + out.distance * out.toward;
>     out.radius = kInf;
>     return out;
>   }
>
>   const Vec3 p{
>       place.m[0][0] * from.x + place.m[0][1] * from.y + place.m[0][2] * from.z + place.c.x,
>       place.m[1][0] * from.x + place.m[1][1] * from.y + place.m[1][2] * from.z + place.c.y,
>       place.m[2][0] * from.x + place.m[2][1] * from.y + place.m[2][2] * from.z + place.c.z};
>   Vec3 q;  // the nearest point of the element, and its normal, in the leaf's own frame
>   Vec3 n;
>   double radius = kInf;
>   if (e.kind == Element::Kind::Plane) {
>     n = {e.v[0], e.v[1], e.v[2]};
>     q = p - (dot(n, p) - e.v[3]) * n;
>   } else if (e.kind == Element::Kind::BoxPart) {
>     const int axes = std::abs(e.side[0]) + std::abs(e.side[1]) + std::abs(e.side[2]);
>     const double grow = place.level;
>     double length = 0.0;
>     Vec3 past;  // how far past the box, along the axes the part faces
>     for (int a = 0; a < 3; ++a) {
>       const double half = e.v[a] + std::min(grow, 0.0);
>       if (e.side[a] == 0) {
>         at(q, a) = std::clamp(at(p, a), -std::abs(half), std::abs(half));
>       } else {
>         at(past, a) = std::max(e.side[a] * at(p, a) - e.v[a], 0.0);
>         length += at(past, a) * at(past, a);
>       }
>     }
>     length = std::sqrt(length);
>     for (int a = 0; a < 3; ++a) {
>       if (e.side[a] == 0) continue;
>       const double share = axes == 1      ? 1.0
>                            : length > 0.0 ? at(past, a) / length
>                                           : 1.0 / std::sqrt(axes);
>       at(q, a) = e.side[a] * (e.v[a] + grow * share);
>       at(n, a) = e.side[a] * share;
>     }
>     if (axes > 1) radius = grow;
>   } else {
>     const double rho = hypot2(p.x, p.y);
>     const double cx = rho > 0.0 ? p.x / rho : 1.0;
>     const double cy = rho > 0.0 ? p.y / rho : 0.0;
>     double r = 0.0;
>     double z = 0.0;
>     double nr = 0.0;
>     double nz = 0.0;
>     if (e.kind == Element::Kind::Segment) {
>       const double dr = e.v[2] - e.v[0];
>       const double dz = e.v[3] - e.v[1];
>       const double l2 = dr * dr + dz * dz;
>       const double t =
>           l2 > 0.0 ? std::clamp(((rho - e.v[0]) * dr + (p.z - e.v[1]) * dz) / l2, 0.0, 1.0) : 0.0;
>       r = e.v[0] + t * dr;
>       z = e.v[1] + t * dz;
>       nr = e.v[4];
>       nz = e.v[5];
>       if (nr != 0.0) radius = std::abs(r / nr);
>     } else {
>       double dr = rho - e.v[0];
>       double dz = p.z - e.v[1];
>       if (e.side[0] * dr < 0.0) dr = 0.0;
>       if (e.side[1] * dz < 0.0) dz = 0.0;
>       const double l = hypot2(dr, dz);
>       nr = l > 0.0 ? dr / l : e.side[1] != 0 ? 0.0 : 1.0;
>       nz = l > 0.0 ? dz / l : e.side[1];
>       r = e.v[0] + e.v[2] * nr;
>       z = e.v[1] + e.v[2] * nz;
>       radius = e.v[2];
>       if (e.v[0] > 0.0 && nr != 0.0) radius = std::min(radius, std::abs(r / nr));
>     }
>     q = {r * cx, r * cy, z};
>     n = {nr * cx, nr * cy, nz};
>   }
>
>   const auto turned = [&](const Vec3& v) {
>     return Vec3{place.m[0][0] * v.x + place.m[1][0] * v.y + place.m[2][0] * v.z,
>                 place.m[0][1] * v.x + place.m[1][1] * v.y + place.m[2][1] * v.z,
>                 place.m[0][2] * v.x + place.m[1][2] * v.y + place.m[2][2] * v.z};
>   };
>   out.distance = norm(q - p) * place.stretch;
>   out.normal = unit(turned(e.flipped ? -n : n), {0.0, 0.0, 1.0});
>   // A point next to the element: the direction to it is lost in rounding, and is the normal.
>   const bool touching = !(norm(q - p) > 1e-9 * (std::abs(q.x) + std::abs(q.y) + std::abs(q.z)));
>   out.toward = touching ? out.normal : unit(turned(q - p), out.normal);
>   out.point = from + out.distance * out.toward;
>   out.radius = radius * place.stretch;
>   return out;
> }
>
> }  // namespace fg::mesh
> ```
<!-- context:end -->

## Connections
- [[dot-add_leaf()]] - `contains` [EXTRACTED]
- [[dot-see()]] - `contains` [EXTRACTED]
- [[ElementsElements()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[at()_2]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[elements.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[unit()_7]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
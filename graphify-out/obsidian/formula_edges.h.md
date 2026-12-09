---
source_file: "include/fieldgeom/prim/formula_edges.h"
type: "code"
community: "Community 159"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# formula_edges.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/prim/formula_edges.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula_edges.h) · 286 lines

Recent commits:

- 2026-12-08 · `3dae35261` · Exact distances at edges from a design's formula, and a map of which shapes matter where

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The edges of a design, for the places where its formula alone does not give the distance. Part of
// prim/formula.h, which includes it.
//
// The nearest place on a part is either inside one of its smooth faces, and then it is the nearest
// place on that face of the simple shape, or it is on an edge, where the faces of two shapes meet.
// So with every face of every shape and with a list of all edges, the nearest place that is really
// on the part gives the distance. compile/formula_edges.cpp makes the list. It holds lines and arcs
// of circles, cut to where they are on the part. Other curves are kept as pieces of space that they
// are in: those only say how near an edge may be.
```

> [!abstract]- Full source (286 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The edges of a design, for the places where its formula alone does not give the distance. Part of
> // prim/formula.h, which includes it.
> //
> // The nearest place on a part is either inside one of its smooth faces, and then it is the nearest
> // place on that face of the simple shape, or it is on an edge, where the faces of two shapes meet.
> // So with every face of every shape and with a list of all edges, the nearest place that is really
> // on the part gives the distance. compile/formula_edges.cpp makes the list. It holds lines and arcs
> // of circles, cut to where they are on the part. Other curves are kept as pieces of space that they
> // are in: those only say how near an edge may be.
> #pragma once
>
> namespace fg::prim::formula {
>
> enum EdgeKind : std::uint32_t {
>   kLine,  // `radius` to both sides of `at`
>   kArc,
>   kSpace  // a ball that holds a piece of a curve where steps a and b meet
> };
> struct alignas(16) Edge {
>   // By rows of four, as the GPU reads them. The first two are enough for most.
>   float at[3];  // the middle of a line, the centre of a circle, from the design's centre
>   float radius;
>   float axis[3];  // the direction of a line, the axis of a circle
>   float cos;      // of half the arc. kAllAround, kNoArc, or kNoEdge for a kSpace
>   float x[3];     // kArc: to the middle of the arc
>   float sin;
>   float rest[3];  // what float32 leaves of `at`
>   std::uint32_t kind;
>   // The way from the edge into the one corner that is different from the other three: metal at an
>   // outer edge, air at an inner one. kArc: away from the centre, along the axis.
>   float into[3];
>   std::uint32_t step;  // whose face is meant when the edge is nearest, and its number
>   std::uint32_t face;
>   std::uint32_t other;  // the second shape
>   float pad[2];
> };
> inline constexpr float kAllAround = -2.0F;
> inline constexpr float kNoArc = 4.0F;
> inline constexpr float kNoEdge = 8.0F;
>
> FG_HOT V scaled_sum(float a, V u, float b, V v) {
>   return {a * u.x + b * v.x, a * u.y + b * v.y, a * u.z + b * v.z};
> }
> FG_HOT float dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
> FG_HOT V from_edge(const Edge& e, const Point& p) {
>   return {(p.hi.x - e.at[0]) + (p.lo.x - e.rest[0]), (p.hi.y - e.at[1]) + (p.lo.y - e.rest[1]),
>           (p.hi.z - e.at[2]) + (p.lo.z - e.rest[2])};
> }
>
> // The edge is no nearer than this, and about that far. Not for a kSpace. `space`: it is one.
> FG_HOT float from_afar(const Edge* edges, std::uint32_t i, const Point& p, bool& space) {
> #ifdef __CUDA_ARCH__
>   const float4 a = __ldg(reinterpret_cast<const float4*>(edges + i));
>   const float4 b = __ldg(reinterpret_cast<const float4*>(edges + i) + 1);
>   const V at{a.x, a.y, a.z};
>   const V axis{b.x, b.y, b.z};
>   const float radius = a.w;
>   const float cos = b.w;
> #else
>   const Edge& e = edges[i];
>   const V at{e.at[0], e.at[1], e.at[2]};
>   const V axis{e.axis[0], e.axis[1], e.axis[2]};
>   const float radius = e.radius;
>   const float cos = e.cos;
> #endif
>   space = cos == kNoEdge;
>   const V d{(p.hi.x - at.x) + p.lo.x, (p.hi.y - at.y) + p.lo.y, (p.hi.z - at.z) + p.lo.z};
>   const float along = dot(d, axis);
>   const V flat = scaled_sum(1.0F, d, -along, axis);
>   const float far = length(flat);
>   float square = 0.0F;  // of the way to it
>   if (cos >= kNoArc) {
>     const float over = max_of(abs_of(along) - radius, 0.0F);
>     square = far * far + over * over;
>   } else {
>     square = (far - radius) * (far - radius) + along * along;
>     if (cos > kAllAround) {
> #ifdef __CUDA_ARCH__
>       const float4 c = __ldg(reinterpret_cast<const float4*>(edges + i) + 2);
>       const V x{c.x, c.y, c.z};
>       const float sin = c.w;
> #else
>       const V x{e.x[0], e.x[1], e.x[2]};
>       const float sin = e.sin;
> #endif
>       const float u = dot(flat, x);
>       if (u < far * cos) {  // nearest is an end of the arc
>         const float v = sqrtf(max_of(far * far - u * u, 0.0F));
>         const float du = u - radius * cos;
>         const float dv = v - radius * sin;
>         square = du * du + dv * dv + along * along;
>       }
>     }
>   }
>   return sqrtf(square) - 3.0e-6F * (abs_of(d.x) + abs_of(d.y) + abs_of(d.z) + radius) -
>          1.2e-7F * (abs_of(at.x) + abs_of(at.y) + abs_of(at.z));
> }
> FG_HOT Edge edge_at(const Edge* edges, std::uint32_t i) {
> #ifdef __CUDA_ARCH__
>   Edge e;
>   const float4* from = reinterpret_cast<const float4*>(edges + i);
>   float4* to = reinterpret_cast<float4*>(&e);
>   for (int k = 0; k < 6; ++k) {
>     to[k] = __ldg(from + k);
>   }
>   return e;
> #else
>   return edges[i];
> #endif
> }
>
> // The way from the point to the nearest place on the edge. `into`: see Edge. At the end of an edge
> // there is a third face, so there it also leads back along the edge.
> FG_HOT V to_edge(const Edge& e, V d, V& into) {
>   const V axis{e.axis[0], e.axis[1], e.axis[2]};
>   const float along = dot(d, axis);
>   if (e.kind == kLine) {
>     const float t = along > e.radius ? e.radius : (along < -e.radius ? -e.radius : along);
>     const float back =
>         e.radius > 0.0F ? (along >= e.radius ? -1.0F : (along <= -e.radius ? 1.0F : 0.0F)) : 0.0F;
>     into = scaled_sum(1.0F, {e.into[0], e.into[1], e.into[2]}, back, axis);
>     return {t * axis.x - d.x, t * axis.y - d.y, t * axis.z - d.z};
>   }
>   const V x{e.x[0], e.x[1], e.x[2]};
>   const V flat = scaled_sum(1.0F, d, -along, axis);
>   const float far = length(flat);
>   V u = far > 0.0F ? V{flat.x / far, flat.y / far, flat.z / far} : x;
>   V back{0.0F, 0.0F, 0.0F};
>   if (dot(u, x) <= e.cos) {
>     const V y{axis.y * x.z - axis.z * x.y, axis.z * x.x - axis.x * x.z,
>               axis.x * x.y - axis.y * x.x};
>     const float side = dot(u, y) < 0.0F ? -1.0F : 1.0F;
>     u = scaled_sum(e.cos, x, side * e.sin, y);
>     back = scaled_sum(e.sin, x, -side * e.cos, y);
>   }
>   into = scaled_sum(1.0F, scaled_sum(e.into[0], u, e.into[1], axis), 1.0F, back);
>   return {e.radius * u.x - d.x, e.radius * u.y - d.y, e.radius * u.z - d.z};
> }
> // How far off that can be.
> FG_HOT float edge_off(const Edge& e, V d) {
>   return 1.0e-6F * (abs_of(d.x) + abs_of(d.y) + abs_of(d.z) + e.radius);
> }
>
> FG_HOT std::uint32_t face_count(const Step& l) {
>   switch (l.shape) {
>     case 2:
>       return 6;
>     case 3:
>     case 5:
>       return 3;
>     case kPlate:
>       return l.round > 0.0F && (l.open & 1U) == 0U ? 18 : 10;
>     default:
>       return 1;
>   }
> }
> // The nearest place on one smooth face of a shape, seen from any side. False: the nearest place on
> // that surface is not on the face, so nothing inside the face is nearest. `e`: how exact q is.
> FG_HOT bool foot_on(const Step& l, V q, std::uint32_t face, float e, Foot& out) {
>   const float* k = l.k;
>   e *= 4.0F;
>   const bool shut = ((l.open >> face) & 1U) == 0U;
>   switch (l.shape) {
>     case 2: {
>       const std::uint32_t axis = face / 2U;
>       const float c[3] = {q.x, q.y, q.z};
>       float g[3] = {q.x, q.y, q.z};
>       float n[3] = {0.0F, 0.0F, 0.0F};
>       for (std::uint32_t i = 0; i < 3; ++i) {
>         if (i != axis &&
>             max_of(beyond(l, -c[i], k[i], 2U * i), beyond(l, c[i], k[i], 2U * i + 1U)) > e) {
>           return false;
>         }
>       }
>       n[axis] = (face & 1U) != 0U ? 1.0F : -1.0F;
>       g[axis] = n[axis] * k[axis];
>       out = {{g[0], g[1], g[2]}, {n[0], n[1], n[2]}, face};
>       return shut;
>     }
>     case 3: {
>       const float rho = length(q.x, q.y);
>       if (face == 0U) {
>         const float ux = rho > 0.0F ? q.x / rho : 1.0F;
>         const float uy = rho > 0.0F ? q.y / rho : 0.0F;
>         out = {{k[0] * ux, k[0] * uy, q.z}, {ux, uy, 0.0F}, 0U};
>         return max_of(beyond(l, -q.z, k[1], 1U), beyond(l, q.z, k[1], 2U)) <= e;
>       }
>       const float n = face == 2U ? 1.0F : -1.0F;
>       out = {{q.x, q.y, n * k[1]}, {0.0F, 0.0F, n}, face};
>       return shut && rho <= k[0] + e;
>     }
>     case 5: {
>       const float rho = length(q.x, q.y);
>       if (face != 0U) {
>         const float n = face == 2U ? 1.0F : -1.0F;
>         const float r = face == 2U ? k[1] : k[0];
>         out = {{q.x, q.y, n * k[2]}, {0.0F, 0.0F, n}, face};
>         return shut && r > 0.0F && rho <= r + e;
>       }
>       const float run = k[1] - k[0];
>       const float rise = 2.0F * k[2];
>       const float slope = length(run, rise);
>       const float t = ((rho - k[0]) * run + (q.z + k[2]) * rise) / (slope * slope);
>       const float ux = rho > 0.0F ? q.x / rho : 1.0F;
>       const float uy = rho > 0.0F ? q.y / rho : 0.0F;
>       const float r = k[0] + t * run;
>       out = {{r * ux, r * uy, t * rise - k[2]},
>              {rise / slope * ux, rise / slope * uy, -run / slope},
>              0U};
>       return (t * slope >= -e || (l.open & 2U) != 0U) &&
>              ((t - 1.0F) * slope <= e || (l.open & 4U) != 0U) && r >= -e;
>     }
>     case kPlate: {
>       if (face < 2U) {
>         out = {
>             {q.x, q.y, face == 1U ? k[2] : -k[2]}, {0.0F, 0.0F, face == 1U ? 1.0F : -1.0F}, face};
>         return shut && outline(k, q) + (face == 0U ? l.round : 0.0F) <= e;
>       }
>       const bool round = face >= 10U;
>       const std::uint32_t part = round ? face - 8U : face;
>       const float below = beyond(l, -q.z, k[2] - l.round, 0U);  // the round edge starts there
>       if (round ? below < -e : (below > e || beyond(l, q.z, k[2], 1U) > e)) {
>         return false;
>       }
>       // (u, 0 or 1): in the plane of the outline, from the middle of the part, outwards.
>       const float a = abs_of(q.x) - k[0];
>       const float b = abs_of(q.y) - k[1];
>       const float sx = part < 4U ? ((part & 1U) != 0U ? 1.0F : -1.0F)
>                                  : (((part - 6U) & 1U) != 0U ? 1.0F : -1.0F);
>       const float sy = part < 6U ? ((part & 1U) != 0U ? 1.0F : -1.0F)
>                                  : (((part - 6U) & 2U) != 0U ? 1.0F : -1.0F);
>       V from{0.0F, 0.0F, 0.0F};  // where r = 0 is
>       V u{0.0F, 0.0F, 0.0F};
>       float r = 0.0F;
>       if (part < 4U) {
>         if (b > e) {
>           return false;
>         }
>         from = {sx * k[0], q.y, 0.0F};
>         u.x = sx;
>         r = sx * q.x - k[0];
>       } else if (part < 6U) {
>         if (a > e) {
>           return false;
>         }
>         from = {q.x, sy * k[1], 0.0F};
>         u.y = sy;
>         r = sy * q.y - k[1];
>       } else {
>         const float x = sx * q.x - k[0];
>         const float y = sy * q.y - k[1];
>         if (x < -e || y < -e) {
>           return false;
>         }
>         from = {sx * k[0], sy * k[1], 0.0F};
>         r = length(x, y);
>         u.x = r > 0.0F ? sx * x / r : sx * 0.70710678F;
>         u.y = r > 0.0F ? sy * y / r : sy * 0.70710678F;
>       }
>       float far = k[3];
>       float z = q.z;
>       float nr = 1.0F;
>       float nz = 0.0F;
>       if (round) {
>         const float w = r - (k[3] - l.round);
>         if (w < -e) {
>           return false;
>         }
>         const float n = length(w, below);
>         nr = n > 0.0F ? w / n : 0.70710678F;
>         nz = n > 0.0F ? -below / n : -0.70710678F;
>         far = (k[3] - l.round) + l.round * nr;
>         z = (l.round - k[2]) + l.round * nz;
>       }
>       out = {{from.x + far * u.x, from.y + far * u.y, z}, {nr * u.x, nr * u.y, nz}, face};
>       return true;
>     }
>     default:
>       out = foot(l, q);
>       return true;
>   }
> }
>
> }  // namespace fg::prim::formula
> ```
<!-- context:end -->

## Connections
- [[Edge]] - `contains` [EXTRACTED]
- [[EdgeKind]] - `contains` [EXTRACTED]
- [[dot()_2]] - `contains` [EXTRACTED]
- [[edge_at()]] - `contains` [EXTRACTED]
- [[edge_off()]] - `contains` [EXTRACTED]
- [[foot_on()]] - `contains` [EXTRACTED]
- [[from_afar()]] - `contains` [EXTRACTED]
- [[from_edge()]] - `contains` [EXTRACTED]
- [[primformula.h]] - `imports` [EXTRACTED]
- [[scaled_sum()]] - `contains` [EXTRACTED]
- [[stduint32_t face_count()]] - `contains` [EXTRACTED]
- [[to_edge()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159
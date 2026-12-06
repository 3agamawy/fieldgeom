---
source_file: "tests/scene_support.h"
type: "code"
community: "Expected Face Loops"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# scene_support.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/scene_support.h](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h) · 340 lines

Recent commits:

- 2026-12-05 · `f6b0b014` · compile: the graph becomes leaves and a tape

Opening comment:

```cpp
// Test helpers for whole graphs: a plain float64 evaluation of a graph that shares no code with
// compile and eval, the surface of a graph's shape as a cloud of points, and seeded random scenes.
```

> [!abstract]- Full source (340 lines)
> ```cpp
> // Test helpers for whole graphs: a plain float64 evaluation of a graph that shares no code with
> // compile and eval, the surface of a graph's shape as a cloud of points, and seeded random scenes.
> #pragma once
>
> #include <algorithm>
> #include <cmath>
> #include <cstdint>
> #include <random>
> #include <vector>
>
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/prim/kernels.h"
> #include "prim_support.h"
>
> namespace fg::test {
>
> using fg::graph::Graph;
> using fg::graph::Kind;
> using fg::graph::Node;
> using fg::graph::NodeId;
>
> // The plain double kernel of one primitive.
> inline double plain_value(Shape s, const Params& k, Vec3 p) {
>   switch (s) {
>     case Shape::Plane:
>       return prim::plane_value<double>(k[0], k[1], k[2], k[3], p.x, p.y, p.z);
>     case Shape::Sphere:
>       return prim::sphere_value<double>(k[0], p.x, p.y, p.z);
>     case Shape::Box:
>       return prim::box_value<double>(k[0], k[1], k[2], p.x, p.y, p.z);
>     case Shape::Cylinder:
>       return prim::cylinder_value<double>(k[0], k[1], p.x, p.y, p.z);
>     case Shape::Capsule:
>       return prim::capsule_value<double>(k[0], k[1], p.x, p.y, p.z);
>     case Shape::Cone:
>       return prim::cone_value<double>(k[0], k[1], k[2], p.x, p.y, p.z);
>     case Shape::Torus:
>       return prim::torus_value<double>(k[0], k[1], p.x, p.y, p.z);
>   }
>   return 0.0;
> }
>
> inline bool is_primitive(Kind k) { return static_cast<int>(k) <= static_cast<int>(Kind::Torus); }
>
> // A primitive node's sizes as the kernel wants them: radii and half sizes.
> inline Params kernel_sizes(const Graph& g, const Node& n) {
>   Params k{};
>   for (std::size_t i = 0; i < n.args.size(); ++i) {
>     k[i] = (n.kind == Kind::Plane ? 1.0 : 0.5) * g.value(n.args[i]);
>   }
>   return k;
> }
> // The frame a Transform node places its input in.
> inline Frame3 frame_of(const Graph& g, const Node& n) {
>   double v[12] = {0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1};
>   for (std::size_t i = 0; i < n.args.size(); ++i) {
>     v[i] = g.value(n.args[i]);
>   }
>   return {{v[0], v[1], v[2]}, {v[3], v[4], v[5]}, {v[6], v[7], v[8]}, {v[9], v[10], v[11]}};
> }
>
> // The value of the graph's min/max expression at p, in plain float64. `scale` is the product of
> // the Scale factors above the node.
> inline double plain_field(const Graph& g, NodeId id, Vec3 p, double scale = 1.0) {
>   const Node& n = *g.find(id);
>   if (is_primitive(n.kind)) {
>     return scale * plain_value(static_cast<Shape>(n.kind), kernel_sizes(g, n), p);
>   }
>   const std::vector<NodeId> in = g.active_inputs(n);
>   switch (n.kind) {
>     case Kind::Transform:
>       return plain_field(g, in[0], to_local(frame_of(g, n), p), scale);
>     case Kind::Scale:
>       return plain_field(g, in[0], p / g.value(n.args[0]), scale * g.value(n.args[0]));
>     case Kind::Complement:
>       return -plain_field(g, in[0], p, scale);
>     case Kind::Offset:
>       return plain_field(g, in[0], p, scale) - scale * g.value(n.args[0]);
>     case Kind::Union:
>     case Kind::Intersection:
>     case Kind::Difference: {
>       double v = plain_field(g, in[0], p, scale);
>       for (std::size_t i = 1; i < in.size(); ++i) {
>         const double w = plain_field(g, in[i], p, scale);
>         v = n.kind == Kind::Union ? std::min(v, w)
>                                   : std::max(v, n.kind == Kind::Difference ? -w : w);
>       }
>       return v;
>     }
>     default:
>       return 0.0;
>   }
> }
>
> // A primitive as the graph places it: a point q of its own frame is at to_world(frame, scale * q).
> struct Placed {
>   Shape shape;
>   Params k;
>   Frame3 frame;
>   double scale = 1.0;
>   NodeId node;
> };
> inline void collect(const Graph& g, NodeId id, const Frame3& frame, double scale,
>                     std::vector<Placed>& out) {
>   const Node& n = *g.find(id);
>   if (is_primitive(n.kind)) {
>     out.push_back({static_cast<Shape>(n.kind), kernel_sizes(g, n), frame, scale, id});
>     return;
>   }
>   for (const NodeId child : g.active_inputs(n)) {
>     if (n.kind == Kind::Transform) {
>       const Frame3 t = frame_of(g, n);
>       const Frame3 inner{to_world(frame, scale * t.origin), rotate(frame, t.x), rotate(frame, t.y),
>                          rotate(frame, t.z)};
>       collect(g, child, inner, scale, out);
>     } else if (n.kind == Kind::Scale) {
>       collect(g, child, frame, scale * g.value(n.args[0]), out);
>     } else {
>       collect(g, child, frame, scale, out);
>     }
>   }
> }
> inline std::vector<Placed> placed_primitives(const Graph& g, NodeId root) {
>   std::vector<Placed> out;
>   collect(g, root, Frame3{}, 1.0, out);
>   return out;
> }
>
> // Points of the surface of the graph's shape. Every primitive's surface is sampled on a grid; a
> // sample is kept when the plain field changes sign across it, which means it is on the surface of
> // the whole shape and not buried in, or cut away by, another part. Samples on edges may be
> // dropped. `cover`: every kept region has a sample within this distance. A plane is sampled on a
> // square of side 2 * plane_reach around the point of it nearest its own origin.
> struct SurfaceCloud {
>   std::vector<Vec3> points;
>   double cover = 0.0;
>   bool grown = false;  // true when an Offset is in the graph: the cloud is then not the surface
> };
> inline bool has_kind(const Graph& g, NodeId id, Kind kind) {
>   const Node& n = *g.find(id);
>   if (n.kind == kind) {
>     return true;
>   }
>   for (const NodeId child : g.active_inputs(n)) {
>     if (has_kind(g, child, kind)) {
>       return true;
>     }
>   }
>   return false;
> }
> inline SurfaceCloud surface_cloud(const Graph& g, NodeId root, int n, double plane_reach = 14.0) {
>   SurfaceCloud cloud;
>   cloud.grown = has_kind(g, root, Kind::Offset);
>   const double step = 1e-6;
>   for (const Placed& part : placed_primitives(g, root)) {
>     std::vector<Patch> parts = patches({part.shape, part.k, 0.0});
>     if (part.shape == Shape::Plane) {
>       // dot(nrm, q) = d: a square in the plane around its point nearest the origin.
>       const Vec3 nrm{part.k[0], part.k[1], part.k[2]};
>       const Vec3 unit = nrm / norm(nrm);
>       const Vec3 u = any_perpendicular(unit);
>       const Vec3 v = cross(unit, u);
>       const Vec3 foot = (part.k[3] / dot(nrm, nrm)) * nrm;
>       parts.push_back(
>           rect(foot - plane_reach * u - plane_reach * v, 2 * plane_reach * u, 2 * plane_reach * v));
>     }
>     for (const Patch& patch : parts) {
>       for (int i = 0; i <= n; ++i) {
>         for (int j = 0; j <= n; ++j) {
>           const Vec3 q = patch.at(i / static_cast<double>(n), j / static_cast<double>(n));
>           // The primitive's own normal there, from its plain kernel.
>           const auto f = [&](Vec3 at) { return plain_value(part.shape, part.k, at); };
>           const double h = 1e-5;
>           Vec3 normal{f(q + Vec3{h, 0, 0}) - f(q - Vec3{h, 0, 0}),
>                       f(q + Vec3{0, h, 0}) - f(q - Vec3{0, h, 0}),
>                       f(q + Vec3{0, 0, h}) - f(q - Vec3{0, 0, h})};
>           const double length = norm(normal);
>           if (!(length > 0.0)) {
>             continue;
>           }
>           const Vec3 world = to_world(part.frame, part.scale * q);
>           const Vec3 out_dir = rotate(part.frame, normal / length);
>           const double before = plain_field(g, root, world - step * out_dir);
>           const double after = plain_field(g, root, world + step * out_dir);
>           if ((before < -1e-9 && after > 1e-9) || (before > 1e-9 && after < -1e-9)) {
>             cloud.points.push_back(world);
>           }
>         }
>       }
>       cloud.cover =
>           std::max(cloud.cover, 0.5 * part.scale * std::hypot(patch.lu / n, patch.lv / n));
>     }
>   }
>   return cloud;
> }
> inline double nearest(const SurfaceCloud& cloud, Vec3 p) {
>   double best = std::numeric_limits<double>::infinity();
>   for (const Vec3& q : cloud.points) {
>     best = std::min(best, dot(p - q, p - q));
>   }
>   return std::sqrt(best);
> }
>
> // Does the plain field take both signs within `radius` of q? Walks downhill from q until the
> // field is clearly negative, then uphill until it is clearly positive. Stepping straight back
> // along the surface normal would not do: at the tip of a sharp cone that leaves the solid.
> inline bool changes_sign_near(const Graph& g, NodeId root, Vec3 q, double radius) {
>   const auto f = [&](Vec3 x) { return plain_field(g, root, x); };
>   const double step = radius / 16;
>   const double e = step / 8;
>   for (const double want : {-1.0, 1.0}) {
>     Vec3 x = q;
>     bool found = false;
>     for (int i = 0; i < 16 && !found; ++i) {
>       const Vec3 slope{f(x + Vec3{e, 0, 0}) - f(x - Vec3{e, 0, 0}),
>                        f(x + Vec3{0, e, 0}) - f(x - Vec3{0, e, 0}),
>                        f(x + Vec3{0, 0, e}) - f(x - Vec3{0, 0, e})};
>       const double length = norm(slope);
>       if (!(length > 0.0)) {
>         break;
>       }
>       x = x + (want * step / length) * slope;
>       found = want * f(x) > 1e-3 * step;
>     }
>     if (!found) {
>       return false;
>     }
>   }
>   return true;
> }
>
> // A random rotation as a frame: unit axes from a random unit quaternion, at a random origin.
> inline Frame3 random_frame(std::mt19937_64& rng, double reach) {
>   double q[4];
>   double length = 0.0;
>   do {
>     for (double& c : q) {
>       c = between(rng, -1.0, 1.0);
>     }
>     length = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
>   } while (length < 0.1 || length > 1.0);
>   const double w = q[0] / length;
>   const double x = q[1] / length;
>   const double y = q[2] / length;
>   const double z = q[3] / length;
>   return {random_point(rng, reach),
>           {1 - 2 * (y * y + z * z), 2 * (x * y + w * z), 2 * (x * z - w * y)},
>           {2 * (x * y - w * z), 1 - 2 * (x * x + z * z), 2 * (y * z + w * x)},
>           {2 * (x * z + w * y), 2 * (y * z - w * x), 1 - 2 * (x * x + y * y)}};
> }
>
> struct SceneOptions {
>   bool planes = false;
>   bool complements = false;
>   bool offsets = false;
>   bool scales = true;
> };
>
> // A primitive of a random kind with sizes of a few millimetres, placed at random near the origin.
> inline NodeId random_part(Graph& g, std::mt19937_64& rng, const SceneOptions& options) {
>   const auto size = [&] { return between(rng, 1.0, 4.0); };
>   NodeId id;
>   switch (rng() % (options.planes ? 7 : 6)) {
>     case 0:
>       id = g.add(Kind::Sphere, {}, {size()});
>       break;
>     case 1:
>       id = g.add(Kind::Box, {}, {size(), size(), size()});
>       break;
>     case 2:
>       id = g.add(Kind::Cylinder, {}, {size(), size()});
>       break;
>     case 3:
>       id = g.add(Kind::Capsule, {}, {0.5 * size(), size()});
>       break;
>     case 4:
>       id = g.add(Kind::Cone, {}, {size(), rng() % 3 == 0 ? 0.0 : size(), size()});
>       break;
>     case 5: {
>       const double ring = size();
>       id = g.add(Kind::Torus, {}, {ring, between(rng, 0.2, 0.8) * ring});
>       break;
>     }
>     default:
>       id = g.add(
>           Kind::Plane, {},
>           {between(rng, -1, 1), between(rng, -1, 1), between(rng, 0.2, 1), between(rng, -1, 1)});
>       break;
>   }
>   if (options.scales && rng() % 4 == 0) {
>     id = g.add(Kind::Scale, {id}, {between(rng, 0.5, 1.5)});
>   }
>   if (rng() % 3 == 0) {
>     const Vec3 t = random_point(rng, 1.5);
>     return g.add(Kind::Transform, {id}, {t.x, t.y, t.z});
>   }
>   const Frame3 f = random_frame(rng, 1.5);
>   return g.add(Kind::Transform, {id},
>                {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z, f.y.x, f.y.y, f.y.z, f.z.x,
>                 f.z.y, f.z.z});
> }
>
> // A random tree of Booleans over random parts. Only graphs that validate are returned.
> inline NodeId random_tree(Graph& g, std::mt19937_64& rng, int depth, const SceneOptions& options) {
>   if (depth == 0 || rng() % 4 == 0) {
>     return random_part(g, rng, options);
>   }
>   static constexpr Kind kOps[] = {Kind::Union, Kind::Intersection, Kind::Difference};
>   const Kind op = kOps[rng() % 3];
>   std::vector<NodeId> in{random_tree(g, rng, depth - 1, options),
>                          random_tree(g, rng, depth - 1, options)};
>   if (rng() % 4 == 0) {
>     in.push_back(random_tree(g, rng, depth - 1, options));
>   }
>   NodeId id = g.add(op, in, std::span<const graph::Scalar>());
>   if (options.complements && rng() % 6 == 0) {
>     id = g.add(Kind::Complement, {id}, {});
>   }
>   if (options.offsets && rng() % 3 == 0) {
>     const double r = between(rng, 0.1, 0.4) * (rng() % 2 == 0 ? 1.0 : -1.0);
>     const NodeId moved = g.add(Kind::Offset, {id}, {r});
>     if (g.validate(moved).empty()) {
>       id = moved;
>     }
>   }
>   return id;
> }
>
> struct Scene {
>   Graph graph;
>   NodeId root;
> };
> inline Scene random_scene(std::mt19937_64& rng, const SceneOptions& options = {}) {
>   Scene s;
>   s.root = random_tree(s.graph, rng, 2, options);
>   return s;
> }
>
> }  // namespace fg::test
> ```
<!-- context:end -->

## Connections
- [[Placed_1]] - `contains` [EXTRACTED]
- [[Scene_1]] - `contains` [EXTRACTED]
- [[SceneOptions]] - `contains` [EXTRACTED]
- [[SurfaceCloud]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[changes_sign_near()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[collect()]] - `contains` [EXTRACTED]
- [[compile_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[eval_test.cpp]] - `imports` [EXTRACTED]
- [[frame_of()_1]] - `contains` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[has_kind()]] - `contains` [EXTRACTED]
- [[is_primitive()_1]] - `contains` [EXTRACTED]
- [[kernel_sizes()]] - `contains` [EXTRACTED]
- [[kernels.h]] - `imports` [EXTRACTED]
- [[nearest()_1]] - `contains` [EXTRACTED]
- [[placed_primitives()]] - `contains` [EXTRACTED]
- [[plain_field()]] - `contains` [EXTRACTED]
- [[plain_value()]] - `contains` [EXTRACTED]
- [[prim_support.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[random_frame()_1]] - `contains` [EXTRACTED]
- [[random_part()]] - `contains` [EXTRACTED]
- [[random_scene()]] - `contains` [EXTRACTED]
- [[random_tree()]] - `contains` [EXTRACTED]
- [[surface_cloud()]] - `contains` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_66]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops
---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# brep_support.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/brep_support.h](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h) · 501 lines

Recent commits:

- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `961259f50` · brep: a small torus face with such edges finds its starting points
- 2026-12-06 · `9137e9217` · brep: faces with B-spline, hyperbola or parabola edges are evaluated
- 2026-12-05 · `4b9f58050` · brep: a cone face that holds its apex with nothing there reaches the apex
- 2026-12-05 · `72ee32b51` · brep: the face set, the field of an imported solid (P2 steps 3 to 8, 10)

Opening comment:

```cpp
// Test helpers for imported solids. Everything here is a reference the production code is
// compared against, and shares nothing with it: the test models once more as Booleans of
// primitives (their "twins"), a slow in-trim test by winding numbers, and the faces of a model as
// clouds of points for brute-force searches.
```

> [!abstract]- Full source (501 lines)
> ```cpp
> // Test helpers for imported solids. Everything here is a reference the production code is
> // compared against, and shares nothing with it: the test models once more as Booleans of
> // primitives (their "twins"), a slow in-trim test by winding numbers, and the faces of a model as
> // clouds of points for brute-force searches.
> #pragma once
>
> #include <algorithm>
> #include <cmath>
> #include <cstdint>
> #include <cstdlib>
> #include <fstream>
> #include <random>
> #include <sstream>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/brep/tessellate.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/io/importer.h"
> #include "fieldgeom/step/reader.h"
> #include "scene_support.h"
>
> namespace fg::test {
>
> // The tests run a quick version by default. FG_TEST_TIER=full runs the counts the pass criteria
> // name (docs/specs/P2.md, section 8).
> inline bool full_tier() {
> #ifdef _MSC_VER
> #pragma warning(push)
> #pragma warning(disable : 4996)  // getenv: read here only, never written
> #endif
>   const char* tier = std::getenv("FG_TEST_TIER");
> #ifdef _MSC_VER
> #pragma warning(pop)
> #endif
>   return tier != nullptr && std::string(tier) == "full";
> }
>
> inline fg::io::ImportResult import_step(const std::string& name) {
>   std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/step/" + name, std::ios::binary);
>   std::ostringstream text;
>   text << in.rdbuf();
>   return fg::step::read(text.str(), name, fg::null_job_context());
> }
>
> // The model with every freeform surface made one that is not evaluated: a B-spline surface by a
> // degree above the highest that is, a swept one by taking its curve away.
> inline fg::brep::Model with_unevaluated_splines(fg::brep::Model m) {
>   for (fg::brep::BSplineSurface& s : m.spline_surfaces) {
>     s.degree_u = fg::brep::kMaxSurfaceDegree + 1;
>   }
>   for (fg::brep::Surface& s : m.surfaces) {
>     s.curve = fg::brep::kNoIndex;
>   }
>   return m;
> }
>
> // ------------------------------------------------------------------------------------- twins
> struct Twin {
>   Graph g;
>   NodeId root;
> };
> inline NodeId moved(Graph& g, NodeId n, Vec3 by) {
>   return g.add(Kind::Transform, {n}, {by.x, by.y, by.z});
> }
> inline NodeId box_between(Graph& g, Vec3 lo, Vec3 hi) {
>   const Vec3 size = hi - lo;
>   return moved(g, g.add(Kind::Box, {}, {size.x, size.y, size.z}), 0.5 * (lo + hi));
> }
> // A cylinder about the line through `base` along the unit vector `axis`, between two heights.
> inline NodeId cylinder_at(Graph& g, Vec3 base, Vec3 axis, double r, double h0, double h1) {
>   const Vec3 x = any_perpendicular(axis);
>   const Vec3 y = cross(axis, x);
>   const Vec3 o = base + (0.5 * (h0 + h1)) * axis;
>   const NodeId c = g.add(Kind::Cylinder, {}, {2 * r, h1 - h0});
>   return g.add(Kind::Transform, {c},
>                {o.x, o.y, o.z, x.x, x.y, x.z, y.x, y.y, y.z, axis.x, axis.y, axis.z});
> }
> // The points with dot(p - at, normal) <= 0.
> inline NodeId half_space(Graph& g, Vec3 at, Vec3 normal) {
>   return g.add(Kind::Plane, {}, {normal.x, normal.y, normal.z, dot(normal, at)});
> }
>
> // The twin of a test file, with the sizes of tools/gen_step_fixtures.py. root.v == 0: none.
> inline Twin twin_of(const std::string& file) {
>   Twin t;
>   Graph& g = t.g;
>   const Vec3 X{1, 0, 0};
>   const Vec3 Y{0, 1, 0};
>   const Vec3 Z{0, 0, 1};
>   if (file == "box.stp") {
>     t.root = box_between(g, {0, 0, 0}, {40.0, 30.5, 12.7});
>   } else if (file == "cylinder_seam.stp" || file == "cylinder_seamless.stp") {
>     t.root = cylinder_at(g, {5.0, -3.0, 2.0}, Z, 7.5, 0.0, 22.0);
>   } else if (file == "sphere_seam.stp" || file == "sphere_vertex_loop.stp") {
>     t.root = moved(g, g.add(Kind::Sphere, {}, {25.0}), {1.0, 2.0, 3.0});
>   } else if (file == "torus.stp") {
>     t.root = moved(g, g.add(Kind::Torus, {}, {40.0, 12.0}), {0.0, 0.0, 5.0});
>   } else if (file == "cone_frustum.stp") {
>     t.root = moved(g, g.add(Kind::Cone, {}, {12.0, 22.0, 15.0}), {0.0, 0.0, 7.5});
>   } else if (file == "cone_apex.stp" || file == "cone_bare_apex.stp") {
>     t.root = moved(g, g.add(Kind::Cone, {}, {18.0, 0.0, 14.0}), {2.0, 3.0, 7.0});
>   } else if (file == "cylinder_cut.stp") {
>     const double phi = 25.0 * kPi / 180.0;
>     t.root = g.add(Kind::Intersection,
>                    {cylinder_at(g, {0, 0, 0}, Z, 8.0, 0.0, 200.0),
>                     half_space(g, {0, 0, 20.0}, {std::sin(phi), 0.0, std::cos(phi)})},
>                    {});
>   } else if (file == "cylinder_rounded.stp") {
>     t.root = g.add(Kind::Union,
>                    {cylinder_at(g, {0, 0, 0}, Z, 10.0, 0.0, 13.0),
>                     cylinder_at(g, {0, 0, 0}, Z, 7.0, 0.0, 16.0),
>                     moved(g, g.add(Kind::Torus, {}, {14.0, 6.0}), {0.0, 0.0, 13.0})},
>                    {});
>   } else if (file == "bracket.stp") {
>     const double th = 4.0;
>     const double rf = 3.0;
>     const double w = 24.0;
>     const double l1 = 40.0;
>     const double l2 = 32.0;
>     const double c = th + rf;
>     const double big = 1000.0;
>     const Vec3 bend{c, 0.0, c};
>     const NodeId corner =
>         g.add(Kind::Difference,
>               {box_between(g, {0, 0, 0}, {c, w, c}), cylinder_at(g, bend, Y, rf, -big, big)}, {});
>     const NodeId legs = g.add(
>         Kind::Union,
>         {box_between(g, {0, 0, 0}, {l1, w, th}), box_between(g, {0, 0, 0}, {th, w, l2}), corner},
>         {});
>     const NodeId round = g.add(Kind::Union,
>                                {half_space(g, {c, 0, 0}, -X), half_space(g, {0, 0, c}, -Z),
>                                 cylinder_at(g, bend, Y, c, -big, big)},
>                                {});
>     const NodeId profile = g.add(Kind::Intersection, {legs, round}, {});
>     t.root = g.add(Kind::Difference,
>                    {profile, cylinder_at(g, {26.0, 12.0, 0.0}, Z, 4.0, -big, big),
>                     cylinder_at(g, {0.0, 12.0, 21.0}, X, 3.5, -big, big)},
>                    {});
>   } else if (file == "box_void.stp") {
>     t.root = g.add(Kind::Difference,
>                    {box_between(g, {0, 0, 0}, {30.0, 30.0, 30.0}),
>                     moved(g, g.add(Kind::Sphere, {}, {16.0}), {15.0, 15.0, 15.0})},
>                    {});
>   } else if (file == "wedge.stp") {
>     // What is left of a slab's corner region beside a cylinder lying on the slab: see
>     // tools/gen_step_fixtures.py, wedge_solid.
>     t.root = g.add(Kind::Difference,
>                    {box_between(g, {0, 0, 0}, {8.0, 20.0, 10.0}),
>                     cylinder_at(g, {0.0, 0.0, 10.0}, Y, 10.0, -1000.0, 1000.0)},
>                    {});
>   } else if (file == "sphere_cap.stp") {
>     t.root = g.add(Kind::Intersection,
>                    {moved(g, g.add(Kind::Sphere, {}, {20.0}), {3.0, -2.0, 1.0}),
>                     half_space(g, {3.0, -2.0, 7.0}, -Z)},
>                    {});
>   } else if (file == "cylinder_cross_hole.stp") {
>     t.root = g.add(Kind::Difference,
>                    {cylinder_at(g, {0, 0, 0}, Z, 8.0, -10.0, 10.0),
>                     cylinder_at(g, {0, 0, 0}, X, 3.0, -1000.0, 1000.0)},
>                    {});
>   } else if (file == "cone_two_cuts.stp") {
>     // A cone cut by a plane along its axis (a hyperbola) and by a plane along one of its
>     // straight lines (a parabola): see tools/gen_step_fixtures.py, cut_cone_solid.
>     const double len = std::sqrt(369.0);
>     t.root = g.add(Kind::Intersection,
>                    {moved(g, g.add(Kind::Cone, {}, {24.0, 0.0, 15.0}), {0.0, 0.0, 7.5}),
>                     half_space(g, {5.0, 0.0, 0.0}, X),
>                     half_space(g, {0.0, 0.0, 9.0}, {-15.0 / len, 0.0, 12.0 / len})},
>                    {});
>   } else if (file.rfind("sphere_bands", 0) == 0) {
>     t.root = moved(g, g.add(Kind::Sphere, {}, {24.0}), {1.0, -2.0, 3.0});
>   } else if (file == "torus_piece.stp") {
>     // A quarter of a ring's tube between two planes through its axis: see
>     // tools/gen_step_fixtures.py, torus_piece_solid.
>     const Vec3 c{2.0, -1.0, 4.0};
>     const double a0 = 0.3;
>     const double a1 = 0.85;
>     t.root = g.add(Kind::Intersection,
>                    {moved(g, g.add(Kind::Torus, {}, {28.0, 8.0}), c), half_space(g, c, Z),
>                     cylinder_at(g, c, Z, 14.0, -40.0, 40.0),
>                     half_space(g, c, {std::sin(a0), -std::cos(a0), 0.0}),
>                     half_space(g, c, {-std::sin(a1), std::cos(a1), 0.0})},
>                    {});
>   }
>   return t;
> }
>
> // ------------------------------------------------------------------- the slow in-trim test
> // One loop of a face as points in space, about `per_edge` on every edge, in the loop's direction.
> inline std::vector<Vec3> loop_points(const brep::Model& m, const brep::Loop& loop, int per_edge) {
>   std::vector<Vec3> out;
>   for (const brep::CoEdge& ce : loop.coedges) {
>     const brep::Edge& e = m.edges[ce.edge];
>     for (int i = 0; i < per_edge; ++i) {
>       const double u = (i + 0.0) / per_edge;
>       const double t = ce.reversed ? e.t1 + (e.t0 - e.t1) * u : e.t0 + (e.t1 - e.t0) * u;
>       Vec3 p;
>       if (brep::point_on(m, e, t, p)) {
>         out.push_back(p);
>       }
>     }
>   }
>   return out;
> }
>
> // A flat map of the face's surface in which the face is a bounded region: the plane's own
> // coordinates, a cone seen along its axis, and a cylinder opened into a ring (the height becomes
> // the distance from the middle, in a way that keeps small shapes in proportion). Sphere and torus
> // have no such map.
> inline bool chart(const brep::Surface& s, Vec3 p, double& u, double& v) {
>   const Vec3 l = to_local(s.frame, p);
>   switch (s.kind) {
>     case brep::SurfaceKind::Plane:
>       u = l.x;
>       v = l.y;
>       return true;
>     case brep::SurfaceKind::Cone:
>       u = l.x;
>       v = l.y;
>       return true;
>     case brep::SurfaceKind::Cylinder: {
>       const double rho = std::hypot(l.x, l.y);
>       const double ring = std::exp(l.z / s.params[0]);
>       u = ring * l.x / rho;
>       v = ring * l.y / rho;
>       return true;
>     }
>     default:
>       return false;
>   }
> }
>
> // Every loop of a face as points, for the two slow tests below when they are asked many times.
> using LoopPoints = std::vector<std::vector<Vec3>>;
> inline LoopPoints face_loops(const brep::Model& m, const brep::Face& face, int per_edge) {
>   LoopPoints out;
>   for (const brep::Loop& loop : face.loops) {
>     out.push_back(loop_points(m, loop, per_edge));
>   }
>   return out;
> }
>
> // How many times the face's loops go around the point, in the chart. Not 0: inside.
> inline int winding(const brep::Surface& s, const LoopPoints& loops, Vec3 q) {
>   double qu = 0;
>   double qv = 0;
>   chart(s, q, qu, qv);
>   double total = 0.0;
>   for (const std::vector<Vec3>& pts : loops) {
>     for (std::size_t i = 0; i < pts.size(); ++i) {
>       double au = 0;
>       double av = 0;
>       double bu = 0;
>       double bv = 0;
>       chart(s, pts[i], au, av);
>       chart(s, pts[(i + 1) % pts.size()], bu, bv);
>       au -= qu;
>       av -= qv;
>       bu -= qu;
>       bv -= qv;
>       total += std::atan2(au * bv - av * bu, au * bu + av * bv);
>     }
>   }
>   return static_cast<int>(std::lround(total / (2 * kPi)));
> }
> inline int winding(const brep::Model& m, const brep::Face& face, Vec3 q, int per_edge = 400) {
>   return winding(m.surfaces[face.surface], face_loops(m, face, per_edge), q);
> }
>
> // Is the plain field of the twin on both sides of zero next to q? Then q is on the solid's
> // surface. This is the slow test for sphere and torus faces.
> inline bool on_twin_surface(const Twin& t, Vec3 q, Vec3 normal, double step = 1e-6) {
>   const double a = plain_field(t.g, t.root, q - step * normal);
>   const double b = plain_field(t.g, t.root, q + step * normal);
>   return (a < 0.0) != (b < 0.0);
> }
>
> // The distance from q to the face's own loops, taken as chains of straight pieces.
> inline double to_boundary(const LoopPoints& loops, Vec3 q) {
>   double best = std::numeric_limits<double>::infinity();
>   for (const std::vector<Vec3>& pts : loops) {
>     for (std::size_t i = 0; i < pts.size(); ++i) {
>       const Vec3 a = pts[i];
>       const Vec3 ab = pts[(i + 1) % pts.size()] - a;
>       const double len2 = dot(ab, ab);
>       const double t = len2 > 0.0 ? std::clamp(dot(q - a, ab) / len2, 0.0, 1.0) : 0.0;
>       best = std::min(best, norm(a + t * ab - q));
>     }
>   }
>   return best;
> }
> inline double to_boundary(const brep::Model& m, const brep::Face& face, Vec3 q,
>                           int per_edge = 400) {
>   return to_boundary(face_loops(m, face, per_edge), q);
> }
>
> // ---------------------------------------------------------------------- the faces as clouds
> struct FacePoint {
>   Vec3 point;
>   Vec3 normal;         // of the surface there
>   std::uint32_t face;  // index into Model::faces
>   bool on_edge;
> };
> struct FaceCloud {
>   std::vector<FacePoint> points;
>   double cover = 0.0;  // every point of the solid's surface has a sample within this distance
> };
>
> // A point of a surface from its two parameters, and the normal there, by brep/model.h.
> inline FacePoint surface_point(const brep::Surface& s, double u, double v) {
>   const Frame3& f = s.frame;
>   const double c = std::cos(u);
>   const double sn = std::sin(u);
>   const Vec3 radial = c * f.x + sn * f.y;
>   FacePoint out{};
>   switch (s.kind) {
>     case brep::SurfaceKind::Plane:
>       out.point = f.origin + u * f.x + v * f.y;
>       out.normal = f.z;
>       break;
>     case brep::SurfaceKind::Cylinder:
>       out.point = f.origin + s.params[0] * radial + v * f.z;
>       out.normal = radial;
>       break;
>     case brep::SurfaceKind::Cone: {
>       const double k = std::tan(s.params[1]);
>       out.point = f.origin + (s.params[0] + v * k) * radial + v * f.z;
>       out.normal = (radial - k * f.z) / std::sqrt(1 + k * k);
>       break;
>     }
>     case brep::SurfaceKind::Sphere:
>       out.point = f.origin + s.params[0] * (std::cos(v) * radial + std::sin(v) * f.z);
>       out.normal = std::cos(v) * radial + std::sin(v) * f.z;
>       break;
>     default:  // torus
>       out.point = f.origin + (s.params[0] + s.params[1] * std::cos(v)) * radial +
>                   (s.params[1] * std::sin(v)) * f.z;
>       out.normal = std::cos(v) * radial + std::sin(v) * f.z;
>       break;
>   }
>   return out;
> }
>
> // Samples every face of one solid on an n by n grid of its surface's parameters, keeping the
> // samples that the slow test puts inside the face, and adds the points of its loops.
> inline FaceCloud face_cloud(const brep::Model& m, std::uint32_t solid, const Twin& twin, int n) {
>   FaceCloud cloud;
>   const int per_edge = 4 * n;
>   for (const brep::Shell& shell : m.solids[solid].shells) {
>     for (const std::uint32_t fi : shell.faces) {
>       const brep::Face& face = m.faces[fi];
>       const brep::Surface& s = m.surfaces[face.surface];
>       // Where the loops reach, in the surface's parameters.
>       double lo_u = 0.0;
>       double hi_u = 2 * kPi;
>       double lo_v = -kPi / 2;
>       double hi_v = kPi / 2;
>       if (s.kind == brep::SurfaceKind::Torus) {
>         lo_v = 0.0;
>         hi_v = 2 * kPi;
>       }
>       bool edges = false;
>       double edge_step = 0.0;
>       if (s.kind == brep::SurfaceKind::Plane || s.kind == brep::SurfaceKind::Cylinder ||
>           s.kind == brep::SurfaceKind::Cone) {
>         const bool plane = s.kind == brep::SurfaceKind::Plane;
>         lo_v = 1e300;
>         hi_v = -1e300;
>         if (plane) {
>           lo_u = 1e300;
>           hi_u = -1e300;
>         }
>         for (const brep::Loop& loop : face.loops) {
>           for (const Vec3& p : loop_points(m, loop, per_edge)) {
>             const Vec3 l = to_local(s.frame, p);
>             const double v = plane ? l.y : l.z;
>             lo_v = std::min(lo_v, v);
>             hi_v = std::max(hi_v, v);
>             if (plane) {
>               lo_u = std::min(lo_u, l.x);
>               hi_u = std::max(hi_u, l.x);
>             }
>           }
>         }
>         // A cone face may run to its apex with no vertex or edge there: the loops then go around
>         // the apex, and the heights between them miss the tip.
>         if (s.kind == brep::SurfaceKind::Cone) {
>           const double apex = -s.params[0] / std::tan(s.params[1]);
>           if (std::isfinite(apex) &&
>               winding(m, face, s.frame.origin + apex * s.frame.z, per_edge) != 0) {
>             lo_v = std::min(lo_v, apex);
>             hi_v = std::max(hi_v, apex);
>           }
>         }
>       }
>       for (const brep::Loop& loop : face.loops) {
>         const std::vector<Vec3> pts = loop_points(m, loop, per_edge);
>         for (std::size_t i = 0; i < pts.size(); ++i) {
>           cloud.points.push_back({pts[i], Vec3{}, fi, true});
>           edge_step = std::max(edge_step, norm(pts[(i + 1) % pts.size()] - pts[i]));
>           edges = true;
>         }
>       }
>       double cell = 0.0;
>       FacePoint last{};
>       for (int i = 0; i <= n; ++i) {
>         for (int j = 0; j <= n; ++j) {
>           FacePoint fp =
>               surface_point(s, lo_u + (hi_u - lo_u) * i / n, lo_v + (hi_v - lo_v) * j / n);
>           fp.face = fi;
>           fp.on_edge = false;
>           if (i > 0 && j > 0) {
>             const FacePoint back = surface_point(s, lo_u + (hi_u - lo_u) * (i - 1) / n,
>                                                  lo_v + (hi_v - lo_v) * (j - 1) / n);
>             cell = std::max(cell, norm(fp.point - back.point));
>           }
>           bool keep = false;
>           if (s.kind == brep::SurfaceKind::Sphere || s.kind == brep::SurfaceKind::Torus) {
>             keep = !edges || on_twin_surface(twin, fp.point, fp.normal);
>           } else {
>             keep = winding(m, face, fp.point, per_edge) != 0;
>           }
>           if (keep) {
>             cloud.points.push_back(fp);
>           }
>           last = fp;
>         }
>       }
>       cloud.cover = std::max(cloud.cover, cell + edge_step);
>     }
>   }
>   return cloud;
> }
>
> struct NearestFace {
>   double distance = std::numeric_limits<double>::infinity();  // to the nearest sample
>   std::uint32_t face = brep::kNoIndex;                        // the face it is on
>   double other = std::numeric_limits<double>::infinity();     // nearest sample of any other face
> };
> inline NearestFace nearest_face(const FaceCloud& cloud, Vec3 p) {
>   // The nearest sample of every face, then the two nearest faces.
>   NearestFace out;
>   std::vector<std::pair<std::uint32_t, double>> best;
>   for (const FacePoint& fp : cloud.points) {
>     const double d2 = dot(p - fp.point, p - fp.point);
>     auto it =
>         std::find_if(best.begin(), best.end(), [&](const auto& b) { return b.first == fp.face; });
>     if (it == best.end()) {
>       best.emplace_back(fp.face, d2);
>     } else {
>       it->second = std::min(it->second, d2);
>     }
>   }
>   for (const auto& b : best) {
>     const double dist = std::sqrt(b.second);
>     if (dist < out.distance) {
>       out.other = out.distance;
>       out.distance = dist;
>       out.face = b.first;
>     } else {
>       out.other = std::min(out.other, dist);
>     }
>   }
>   return out;
> }
>
> // Query points for a solid: all over a box twice its size, and close to its faces, edges and
> // vertices, down to a millionth of a millimetre.
> inline std::vector<Vec3> solid_points(const brep::Model& m, const FaceCloud& cloud, Box3 box,
>                                       std::mt19937_64& rng, int count) {
>   std::vector<Vec3> out;
>   const Vec3 centre = 0.5 * (box.lo + box.hi);
>   const Vec3 half = box.hi - centre;
>   const auto nudge = [&](Vec3 p) {
>     const double size = std::pow(10.0, between(rng, -6.0, 0.5));
>     return p + size * random_point(rng, 1.0);
>   };
>   for (int i = 0; i < count; ++i) {
>     switch (i % 4) {
>       case 0:
>       case 1:
>         out.push_back(centre + Vec3{2 * half.x * between(rng, -1, 1),
>                                     2 * half.y * between(rng, -1, 1),
>                                     2 * half.z * between(rng, -1, 1)});
>         break;
>       case 2:
>         out.push_back(nudge(cloud.points[rng() % cloud.points.size()].point));
>         break;
>       default:
>         out.push_back(m.vertices.empty() ? centre
>                                          : nudge(m.vertices[rng() % m.vertices.size()].point));
>         break;
>     }
>   }
>   return out;
> }
>
> }  // namespace fg::test
> ```
<!-- context:end -->

## Connections
- [[FaceCloud]] - `contains` [EXTRACTED]
- [[FacePoint]] - `contains` [EXTRACTED]
- [[LoopPoints]] - `contains` [EXTRACTED]
- [[Model_20]] - `imports` [EXTRACTED]
- [[NearestFace]] - `contains` [EXTRACTED]
- [[Twin]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[assembly_test.cpp]] - `imports` [EXTRACTED]
- [[bezier_test.cpp]] - `imports` [EXTRACTED]
- [[boundary_test.cpp]] - `imports` [EXTRACTED]
- [[box_between()]] - `contains` [EXTRACTED]
- [[bricks_test.cpp]] - `imports` [EXTRACTED]
- [[chart()]] - `contains` [EXTRACTED]
- [[check_7]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[curve_edges_test.cpp]] - `imports` [EXTRACTED]
- [[cylinder_at()]] - `contains` [EXTRACTED]
- [[face_cloud()]] - `contains` [EXTRACTED]
- [[face_loops()]] - `contains` [EXTRACTED]
- [[face_set_test.cpp]] - `imports` [EXTRACTED]
- [[fingerprint_test.cpp]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[full_tier()]] - `contains` [EXTRACTED]
- [[half_space()]] - `contains` [EXTRACTED]
- [[import_step()]] - `contains` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[loop_points()]] - `contains` [EXTRACTED]
- [[mesh_test.cpp]] - `imports` [EXTRACTED]
- [[moved()_2]] - `contains` [EXTRACTED]
- [[nearest_face()]] - `contains` [EXTRACTED]
- [[on_twin_surface()]] - `contains` [EXTRACTED]
- [[oracle_test.cpp]] - `imports` [EXTRACTED]
- [[patch_test.cpp]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[scene_support.h]] - `imports` [EXTRACTED]
- [[seam_free_test.cpp]] - `imports` [EXTRACTED]
- [[shell_test.cpp]] - `imports` [EXTRACTED]
- [[solid_leaf_test.cpp]] - `imports` [EXTRACTED]
- [[solid_points()]] - `contains` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[surface_point()]] - `contains` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[to_boundary()]] - `contains` [EXTRACTED]
- [[twin_of()]] - `contains` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]
- [[winding()]] - `contains` [EXTRACTED]
- [[with_unevaluated_splines()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
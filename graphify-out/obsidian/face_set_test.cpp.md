---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# face_set_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/face_set_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp) · 1,614 lines

Recent commits:

- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-09 · `234ede7d3` · Box faces by their trimmed edges, decide the cone apex once
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `29ab9b77e` · face set: a hierarchy over the edges of a large face, and over the faces for rays
- 2026-12-06 · `9137e9217` · brep: faces with B-spline, hyperbola or parabola edges are evaluated
- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-05 · `f36c6c372` · brep: a ray is given up beside a face's edge as well as on it
- 2026-12-05 · `4b9f58050` · brep: a cone face that holds its apex with nothing there reaches the apex
- 2026-12-05 · `dd8be2a65` · brep: a face set carries the content id of its solid
- 2026-12-05 · `e9e2cf010` · brep: a face on a B-spline surface is bounded by the surface's box
- and 1 earlier

Opening comment:

```cpp
// Tests for imported solids (P2 criteria 7 to 17, docs/specs/P2.md). A test never compares the
// code with itself: the references are the Boolean twin of each model, a brute-force search over
// sampled faces, a slow in-trim test by winding numbers, and counting crossings along rays.
```

> [!abstract]- Full source (1,614 lines)
> ```cpp
> // Tests for imported solids (P2 criteria 7 to 17, docs/specs/P2.md). A test never compares the
> // code with itself: the references are the Boolean twin of each model, a brute-force search over
> // sampled faces, a slow in-trim test by winding numbers, and counting crossings along rays.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <cstring>
> #include <functional>
> #include <iostream>
> #include <map>
> #include <memory>
> #include <random>
> #include <string>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/brep/brick_kernel.h"
> #include "fieldgeom/brep/bricks.h"
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/sha256.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace {
>
> using fg::Box3;
> using fg::Interval;
> using fg::IVec3;
> using fg::Vec3;
> using fg::brep::FaceSet;
> using fg::brep::FaceSetInfo;
> using fg::brep::FaceSetQuery;
> using fg::brep::FaceSetSample;
> using fg::brep::SignBy;
> using fg::brep::Tri;
> using namespace fg::test;
>
> constexpr std::uint64_t kSeed = 0x5eed'2b07;
>
> const char* const kModels[] = {
>     "box.stp",          "cylinder_seam.stp",      "cylinder_seamless.stp",
>     "sphere_seam.stp",  "sphere_vertex_loop.stp", "torus.stp",
>     "cone_frustum.stp", "cone_apex.stp",          "cone_bare_apex.stp",
>     "cylinder_cut.stp", "cylinder_rounded.stp",   "bracket.stp",
>     "box_void.stp",     "sphere_cap.stp",         "wedge.stp"};
>
> // One test model with everything the tests compare it against. Built once.
> struct Loaded {
>   std::string file;
>   fg::io::ImportResult result;
>   const fg::brep::Model* model = nullptr;
>   double tolerance = 0.0;
>   std::shared_ptr<const FaceSet> set;
>   fg::Diagnostics diagnostics;
>   Twin twin;
>   std::shared_ptr<const fg::compile::Program> program;  // the twin, compiled
>   FaceCloud cloud;
>   Box3 box;
> };
>
> const Loaded& loaded(const std::string& file) {
>   static std::map<std::string, std::unique_ptr<Loaded>> cache;
>   auto it = cache.find(file);
>   if (it != cache.end()) {
>     return *it->second;
>   }
>   auto l = std::make_unique<Loaded>();
>   l->file = file;
>   l->result = import_step(file);
>   EXPECT_EQ(l->result.parts.size(), 1U) << file;
>   if (l->result.parts.empty()) {
>     return *(cache[file] = std::move(l));
>   }
>   const fg::io::Part& part = l->result.parts[0];
>   l->model = &part.model;
>   l->tolerance = part.check.solids.at(0).measured_tolerance;
>   l->set = FaceSet::build(part.model, 0, l->tolerance, l->diagnostics);
>   l->twin = twin_of(file);
>   EXPECT_NE(l->twin.root.v, 0U) << file << " has no twin";
>   l->program = fg::compile::compile(l->twin.g, l->twin.root).program;
>   l->cloud = face_cloud(part.model, 0, l->twin, 36);
>   l->box = l->set->info().bounds;
>   return *(cache[file] = std::move(l));
> }
>
> double half_width(const Interval& v) { return 0.5 * (v.hi() - v.lo()); }
> // The band abs(d) lies in when d lies in v.
> Interval magnitude(const Interval& v) { return fg::abs(v); }
>
> std::string at(const Loaded& l, Vec3 p) {
>   char text[160];
>   std::snprintf(text, sizeof text, " %s at (%.17g, %.17g, %.17g)", l.file.c_str(), p.x, p.y, p.z);
>   return text;
> }
>
> // ------------------------------------------------------------------------- preparation
> TEST(FaceSet, EveryTestModelIsPreparedInFull) {
>   for (const char* file : kModels) {
>     const Loaded& l = loaded(file);
>     ASSERT_NE(l.set, nullptr) << file;
>     const FaceSetInfo& info = l.set->info();
>     std::uint32_t faces = 0;
>     for (const fg::brep::Shell& shell : l.model->solids[0].shells) {
>       faces += static_cast<std::uint32_t>(shell.faces.size());
>     }
>     EXPECT_EQ(info.faces, faces) << file;
>     EXPECT_EQ(info.exact, faces) << file;
>     EXPECT_EQ(info.bound_only, 0U) << file;
>     EXPECT_EQ(info.unbounded, 0U) << file;
>     EXPECT_TRUE(info.closed) << file;
>     EXPECT_FALSE(info.inside_out) << file;
>     EXPECT_TRUE(info.bounds.is_finite()) << file;
>     for (const fg::Diagnostic& d : l.diagnostics.items()) {
>       ADD_FAILURE() << file << ": " << d.code << ": " << d.message;
>     }
>     // The test models are exact: nothing in them is farther apart than rounding.
>     EXPECT_LE(l.tolerance, 1e-12) << file;
>   }
> }
>
> // ---------------------------------------------------- criteria 7, 8, 9, 10 and 12, in one sweep
> TEST(FaceSet, DistanceSignAndFaceAgreeWithTheReferences) {
>   const int count = full_tier() ? 100000 : 3000;
>   double worst_bound = 0.0;
>   std::string worst_at;
>   for (const char* file : kModels) {
>     const Loaded& l = loaded(file);
>     ASSERT_NE(l.program, nullptr) << file;
>     std::mt19937_64 rng(kSeed);
>     const std::vector<Vec3> points = solid_points(*l.model, l.cloud, l.box, rng, count);
>     const fg::DistanceClass cls = l.twin.g.classify(l.twin.root);
>     const bool closed_form =
>         cls.inside == fg::DistanceKind::Exact && cls.outside == fg::DistanceKind::Exact;
>     int by_features = 0;
>     int by_rays = 0;
>     int on_surface = 0;
>     int certified = 0;
>     int same_face = 0;
>     int failures = 0;
>     for (const Vec3& p : points) {
>       const FaceSetSample s = l.set->eval(p);
>       const std::string where = at(l, p);
>       const auto fail = [&](const std::string& what) {
>         if (++failures <= 5) {
>           ADD_FAILURE() << what << where << ": value [" << s.value.lo() << ", " << s.value.hi()
>                         << "]";
>         }
>       };
>       if (!s.value.is_valid() || !s.lower_ok || !s.upper_ok || !s.has_closest) {
>         fail("no full answer");
>         continue;
>       }
>       by_features += s.sign_by == SignBy::Features ? 1 : 0;
>       by_rays += s.sign_by == SignBy::Rays ? 1 : 0;
>       on_surface += s.sign_by == SignBy::Surface ? 1 : 0;
>       if (s.sign_by == SignBy::None) {
>         fail("the sign was not found");
>         continue;
>       }
>       const double bound = half_width(s.value);
>       if (bound > worst_bound) {
>         worst_bound = bound;
>         worst_at = where;
>       }
>       // Criterion 7: the sign is the twin's. The twin's numbers are the file's only up to
>       // rounding, so a point within a millionth of a micron of the surface is not asked.
>       const double twin = plain_field(l.twin.g, l.twin.root, p);
>       if (std::fabs(twin) > 1e-9) {
>         if ((s.value.lo() > 0.0 && twin < 0.0) || (s.value.hi() < 0.0 && twin > 0.0)) {
>           fail("wrong sign");
>         }
>       }
>       // Criterion 8: where the twin is one primitive, its value is the distance in closed form.
>       if (closed_form) {
>         const double slack = 1e-11 * (1.0 + std::fabs(twin));
>         if (twin < s.value.lo() - slack || twin > s.value.hi() + slack) {
>           fail("not the closed-form distance " + std::to_string(twin));
>         }
>       } else {
>         // Elsewhere the twin's own evaluation gives the distance wherever it certifies it.
>         const fg::eval::Detail t = fg::eval::evaluate(*l.program, p);
>         if (t.sample.status == fg::eval::Status::Certified) {
>           ++certified;
>           if (t.distance.hi() < s.value.lo() - 1e-11 || t.distance.lo() > s.value.hi() + 1e-11) {
>             fail("not the twin's certified distance " + std::to_string(t.sample.value));
>           }
>         }
>       }
>       // Criterion 9: never above the brute-force distance, and within the sampling of it.
>       const NearestFace brute = nearest_face(l.cloud, p);
>       const Interval size = magnitude(s.value);
>       if (size.lo() > brute.distance + 1e-9) {
>         fail("farther than a sampled surface point at " + std::to_string(brute.distance));
>       }
>       if (size.hi() < brute.distance - l.cloud.cover - 1e-9) {
>         fail("nearer than any sampled surface point: " + std::to_string(brute.distance));
>       }
>       // Criterion 12: the face is the nearest face, where the next one is clearly farther.
>       if (brute.other - brute.distance > 2.0 * l.cloud.cover + 1e-6) {
>         if (s.face != brute.face) {
>           fail("face " + std::to_string(s.face) + ", but the nearest is " +
>                std::to_string(brute.face));
>         } else {
>           ++same_face;
>         }
>       }
>       // The closest point is on the surface, at the distance reported.
>       const Vec3 q = s.closest.mid();
>       if (std::fabs(plain_field(l.twin.g, l.twin.root, q)) > 1e-7) {
>         fail("the closest point is off the surface");
>       }
>       if (norm(p - q) > size.hi() + fg::rad(s.closest) + 1e-12 ||
>           norm(p - q) < size.lo() - fg::rad(s.closest) - 1e-12) {
>         fail("the closest point is not at the distance reported");
>       }
>       if (std::fabs(norm(s.gradient) - 1.0) > 1e-9) {
>         fail("the gradient is not a unit vector");
>       }
>     }
>     EXPECT_EQ(failures, 0) << file;
>     std::cout << "[   info   ] " << file << ": " << points.size() << " points, sign from features "
>               << by_features << ", from rays " << by_rays << ", on the surface " << on_surface
>               << "; twin certified " << certified << "; face checked " << same_face << "\n";
>   }
>   // Criterion 10: the largest error bound on models with exact geometry. 1e-6 mm is one nanometre.
>   std::cout << "[   info   ] largest error bound " << worst_bound << " mm," << worst_at << "\n";
>   EXPECT_LE(worst_bound, 1e-6);
> }
>
> // ----------------------------------------------------------------------------- criterion 11
> TEST(FaceSet, InTrimAgreesWithTheSlowTest) {
>   const int n = full_tier() ? 60 : 24;
>   for (const char* file : kModels) {
>     const Loaded& l = loaded(file);
>     const fg::brep::Model& m = *l.model;
>     std::mt19937_64 rng(kSeed + 11);
>     int inside = 0;
>     int outside = 0;
>     int skipped = 0;
>     int failures = 0;
>     for (const fg::brep::Shell& shell : m.solids[0].shells) {
>       for (const std::uint32_t fi : shell.faces) {
>         const fg::brep::Face& face = m.faces[fi];
>         const fg::brep::Surface& s = m.surfaces[face.surface];
>         const bool flat = s.kind == fg::brep::SurfaceKind::Plane;
>         const bool round =
>             s.kind == fg::brep::SurfaceKind::Sphere || s.kind == fg::brep::SurfaceKind::Torus;
>         // Where to look: around the face's own loops, and well beyond them.
>         double lo_v = -40.0;
>         double hi_v = 40.0;
>         if (!flat && !round) {
>           lo_v = 1e300;
>           hi_v = -1e300;
>           for (const fg::brep::Loop& loop : face.loops) {
>             for (const Vec3& p : loop_points(m, loop, 16)) {
>               const double z = to_local(s.frame, p).z;
>               lo_v = std::min(lo_v, z - 3.0);
>               hi_v = std::max(hi_v, z + 3.0);
>             }
>           }
>           if (s.kind == fg::brep::SurfaceKind::Cone) {
>             lo_v = std::max(lo_v, -s.params[0] / std::tan(s.params[1]));  // not below the apex
>           }
>         }
>         const bool whole = std::all_of(face.loops.begin(), face.loops.end(), [&](const auto& loop) {
>           // A loop that only runs out along a seam and back bounds nothing.
>           for (const auto& ce : loop.coedges) {
>             int uses = 0;
>             for (const auto& other : loop.coedges) {
>               uses += other.edge == ce.edge ? 1 : 0;
>             }
>             if (uses != 2) {
>               return false;
>             }
>           }
>           return true;
>         });
>         for (int i = 0; i < n * n; ++i) {
>           const double u = flat ? between(rng, -45.0, 45.0) : between(rng, 0.0, 2 * kPi);
>           const double v = round ? between(rng, -kPi, kPi) : between(rng, lo_v, hi_v);
>           const FacePoint fp = surface_point(s, u, v);
>           const Vec3 q = fp.point;
>           // The slow test is made of sampled loops, so it says nothing next to the boundary.
>           if (!whole && to_boundary(m, face, q, 200) < 0.02) {
>             ++skipped;
>             continue;
>           }
>           const bool want =
>               whole || (round ? on_twin_surface(l.twin, q, fp.normal) : winding(m, face, q) != 0);
>           const Tri got = l.set->in_trim(fi, q);
>           inside += want ? 1 : 0;
>           outside += want ? 0 : 1;
>           if (got != (want ? Tri::Yes : Tri::No) && ++failures <= 5) {
>             ADD_FAILURE() << "face " << fi << at(l, q) << ": the slow test says "
>                           << (want ? "inside" : "outside") << ", got "
>                           << (got == Tri::Yes  ? "inside"
>                               : got == Tri::No ? "outside"
>                                                : "undecided");
>           }
>         }
>       }
>     }
>     EXPECT_EQ(failures, 0) << file;
>     EXPECT_GT(inside, 0) << file;
>     std::cout << "[   info   ] " << file << ": " << inside << " inside, " << outside << " outside, "
>               << skipped << " too close to a boundary for the slow test\n";
>   }
> }
>
> // ----------------------------------------------------------------------------- criterion 13
> // Points where a formula could divide by zero or a rule could fail to choose: every vertex, the
> // middle of every edge, points of every face, and the centres, axes and apexes of the surfaces
> // and curves.
> TEST(FaceSet, SpecialPositionsKeepEveryPromise) {
>   for (const char* file : kModels) {
>     const Loaded& l = loaded(file);
>     const fg::brep::Model& m = *l.model;
>     struct Special {
>       Vec3 p;
>       bool on_surface;
>     };
>     std::vector<Special> points;
>     for (const fg::brep::Vertex& v : m.vertices) {
>       points.push_back({v.point, true});
>     }
>     for (const fg::brep::Edge& e : m.edges) {
>       const fg::brep::Curve& c = m.curves[e.curve];
>       points.push_back({fg::brep::point_at(c, 0.5 * (e.t0 + e.t1)), true});
>       points.push_back({fg::brep::point_at(c, e.t0 + 0.25 * (e.t1 - e.t0)), true});
>       if (c.kind != fg::brep::CurveKind::Line) {
>         points.push_back({c.frame.origin, false});
>         points.push_back({c.frame.origin + 2.5 * c.frame.z, false});
>       }
>     }
>     for (std::size_t i = 0; i < l.cloud.points.size(); i += 97) {
>       if (!l.cloud.points[i].on_edge) {
>         points.push_back({l.cloud.points[i].point, true});
>       }
>     }
>     for (const fg::brep::Surface& s : m.surfaces) {
>       if (s.kind == fg::brep::SurfaceKind::Plane) {
>         continue;
>       }
>       for (const double h : {0.0, 1.0, -3.5, 7.25, 100.0}) {
>         points.push_back({s.frame.origin + h * s.frame.z, false});
>       }
>       if (s.kind == fg::brep::SurfaceKind::Cone) {
>         const double apex = -s.params[0] / std::tan(s.params[1]);
>         for (const double h : {0.0, -1.0, 1e-9, 0.5}) {
>           points.push_back({s.frame.origin + (apex + h) * s.frame.z, false});
>         }
>       }
>       if (s.kind == fg::brep::SurfaceKind::Torus) {
>         for (const double a : {0.0, 1.0, 2.5, 4.0}) {
>           points.push_back(
>               {s.frame.origin + s.params[0] * (std::cos(a) * s.frame.x + std::sin(a) * s.frame.y),
>                false});
>         }
>       }
>     }
>     int failures = 0;
>     for (const Special& sp : points) {
>       for (const bool hierarchy : {true, false}) {
>         FaceSetQuery query;
>         query.hierarchy = hierarchy;
>         const FaceSetSample s = l.set->eval(sp.p, query);
>         const std::string where = at(l, sp.p);
>         const auto fail = [&](const std::string& what) {
>           if (++failures <= 5) {
>             ADD_FAILURE() << what << where << ": value [" << s.value.lo() << ", " << s.value.hi()
>                           << "]";
>           }
>         };
>         if (!s.value.is_valid() || !s.lower_ok || !s.upper_ok || !s.has_closest ||
>             !fg::is_finite(s.gradient) || !s.closest.is_valid()) {
>           fail("no full answer");
>           continue;
>         }
>         const double twin = plain_field(l.twin.g, l.twin.root, sp.p);
>         if (sp.on_surface) {
>           // On the surface: the value must say so, to within a millionth of a micron.
>           if (!s.value.contains(0.0) || half_width(s.value) > 1e-9) {
>             fail("a point of the surface is not at distance zero");
>           }
>           continue;
>         }
>         if (std::fabs(twin) > 1e-9 &&
>             ((s.value.lo() > 0.0 && twin < 0.0) || (s.value.hi() < 0.0 && twin > 0.0))) {
>           fail("wrong sign");
>         }
>         if (s.sign_by == SignBy::None) {
>           fail("the sign was not found");
>         }
>         const NearestFace brute = nearest_face(l.cloud, sp.p);
>         const Interval size = magnitude(s.value);
>         if (size.lo() > brute.distance + 1e-9 ||
>             size.hi() < brute.distance - l.cloud.cover - 1e-9) {
>           fail("not the brute-force distance " + std::to_string(brute.distance));
>         }
>         if (half_width(s.value) > 1e-6) {
>           fail("the bound is wide");
>         }
>       }
>     }
>     EXPECT_EQ(failures, 0) << file;
>     EXPECT_GT(points.size(), 10U) << file;
>   }
> }
>
> // ----------------------------------------------------------------------------- criterion 14
> TEST(FaceSet, RaysAgreeWithTheNearestFeatureAndWithTheTwin) {
>   const int count = full_tier() ? 20000 : 1500;
>   for (const char* file : kModels) {
>     const Loaded& l = loaded(file);
>     std::mt19937_64 rng(kSeed + 14);
>     const std::vector<Vec3> points = solid_points(*l.model, l.cloud, l.box, rng, count);
>     int compared = 0;
>     int undecided = 0;
>     int failures = 0;
>     for (const Vec3& p : points) {
>       const double twin = plain_field(l.twin.g, l.twin.root, p);
>       if (std::fabs(twin) < 1e-9) {
>         continue;
>       }
>       const Tri rays = l.set->inside_by_rays(p);
>       if (rays == Tri::Maybe) {
>         ++undecided;
>         continue;
>       }
>       ++compared;
>       if ((rays == Tri::Yes) != (twin < 0.0) && ++failures <= 5) {
>         ADD_FAILURE() << "rays say " << (rays == Tri::Yes ? "inside" : "outside") << at(l, p)
>                       << ", the twin says " << twin;
>       }
>       // The two rules against each other, where both give a sign.
>       const FaceSetSample s = l.set->eval(p);
>       if (s.sign_by == SignBy::Features && (s.value.hi() < 0.0) != (rays == Tri::Yes) &&
>           ++failures <= 5) {
>         ADD_FAILURE() << "rays and the nearest feature disagree" << at(l, p);
>       }
>     }
>     EXPECT_EQ(failures, 0) << file;
>     // A ray that gives no answer is allowed, but it must stay the exception.
>     EXPECT_LE(undecided * 100, static_cast<int>(points.size())) << file;
>     std::cout << "[   info   ] " << file << ": rays compared at " << compared << " points, "
>               << undecided << " without an answer\n";
>   }
> }
>
> // Where two faces fold onto each other the nearest edge has no side of its own. The wedge has
> // such an edge along the y axis, and the points here are the ones nearest to it.
> TEST(FaceSet, TheFoldOfTheWedgeFallsBackToRays) {
>   const Loaded& l = loaded("wedge.stp");
>   std::mt19937_64 rng(kSeed + 15);
>   const int count = full_tier() ? 100000 : 4000;
>   int by_rays = 0;
>   int failures = 0;
>   for (int i = 0; i < count; ++i) {
>     // Around the fold, on the side away from the solid, where the edge is the nearest feature,
>     // and all around it at every scale down to a millionth of a millimetre.
>     const double size = std::pow(10.0, between(rng, -6.0, 0.7));
>     const Vec3 p{size * between(rng, -1.0, 0.3), between(rng, -3.0, 23.0),
>                  size * between(rng, -1.0, 1.0)};
>     const FaceSetSample s = l.set->eval(p);
>     const double twin = plain_field(l.twin.g, l.twin.root, p);
>     by_rays += s.sign_by == SignBy::Rays ? 1 : 0;
>     if (!s.lower_ok || !s.upper_ok || s.sign_by == SignBy::None) {
>       if (++failures <= 5) {
>         ADD_FAILURE() << "no sign" << at(l, p);
>       }
>       continue;
>     }
>     if (std::fabs(twin) > 1e-9 &&
>         ((s.value.lo() > 0.0 && twin < 0.0) || (s.value.hi() < 0.0 && twin > 0.0)) &&
>         ++failures <= 5) {
>       ADD_FAILURE() << "wrong sign" << at(l, p) << ": value [" << s.value.lo() << ", "
>                     << s.value.hi() << "], twin " << twin;
>     }
>   }
>   EXPECT_EQ(failures, 0);
>   EXPECT_GT(by_rays, count / 20) << "the fold was not met";
>   std::cout << "[   info   ] wedge: " << count << " points at the fold, " << by_rays
>             << " signed by rays\n";
> }
>
> // ----------------------------------------------------------------------------- criterion 15
> // Sets every edge's parameters again from its vertices, as the reader does after reading.
> void refit_edges(fg::brep::Model& m) {
>   for (fg::brep::Edge& e : m.edges) {
>     const fg::brep::Curve& c = m.curves[e.curve];
>     e.t0 = fg::brep::parameter_of(c, m.vertices[e.v0].point);
>     e.t1 = fg::brep::parameter_of(c, m.vertices[e.v1].point);
>     if (c.kind == fg::brep::CurveKind::Line) {
>       continue;
>     }
>     if (e.v0 == e.v1) {
>       e.t1 = e.t0 + (e.same_sense ? 2 * kPi : -2 * kPi);
>     } else if (e.same_sense && e.t1 <= e.t0) {
>       e.t1 += 2 * kPi;
>     } else if (!e.same_sense && e.t1 >= e.t0) {
>       e.t1 -= 2 * kPi;
>     }
>   }
> }
>
> // Every edge curve is moved 3 microns off its place. The surfaces and the vertices stay. The
> // solid the file then states is each surface trimmed by its own, displaced, curves.
> TEST(FaceSet, AFileWithGapsGetsAWiderBoundThatHolds) {
>   const double delta = 0.003;
>   const Vec3 shift = delta * Vec3{0.6, 0.0, 0.8};
>   const int count = full_tier() ? 100000 : 3000;
>   for (const char* file : {"box.stp", "cylinder_seam.stp", "bracket.stp"}) {
>     fg::brep::Model m = *loaded(file).model;
>     for (fg::brep::Curve& c : m.curves) {
>       c.frame.origin = c.frame.origin + shift;
>     }
>     refit_edges(m);
>     fg::Diagnostics found;
>     const fg::brep::ModelCheck check = fg::brep::check(m, -1.0, found);
>     const double measured = check.solids.at(0).measured_tolerance;
>     // The check measures the gap between a vertex and the end of its edge's curve, which is
>     // the whole displacement where the displacement is square to the curve.
>     EXPECT_NEAR(measured, delta, 1e-12) << file;
>     fg::Diagnostics diagnostics;
>     const std::shared_ptr<const FaceSet> set = FaceSet::build(m, 0, measured, diagnostics);
>     EXPECT_EQ(set->info().exact, set->info().faces) << file;
>     EXPECT_FALSE(set->info().inside_out) << file;
>
>     const Twin twin = twin_of(file);
>     const FaceCloud cloud = face_cloud(m, 0, twin, 36);
>     std::mt19937_64 rng(kSeed + 15);
>     const std::vector<Vec3> points = solid_points(m, cloud, set->info().bounds, rng, count);
>     int failures = 0;
>     double widest = 0.0;
>     for (const Vec3& p : points) {
>       const FaceSetSample s = set->eval(p);
>       const auto fail = [&](const std::string& what) {
>         if (++failures <= 5) {
>           ADD_FAILURE() << what << " " << file << " at (" << p.x << ", " << p.y << ", " << p.z
>                         << "): value [" << s.value.lo() << ", " << s.value.hi() << "]";
>         }
>       };
>       if (!s.value.is_valid() || !s.lower_ok || !s.upper_ok) {
>         fail("no full answer");
>         continue;
>       }
>       // Against a brute-force search of the same, displaced, model.
>       const NearestFace brute = nearest_face(cloud, p);
>       const Interval size = magnitude(s.value);
>       if (size.lo() > brute.distance + 1e-9 || size.hi() < brute.distance - cloud.cover - 1e-9) {
>         fail("not the brute-force distance " + std::to_string(brute.distance));
>       }
>       // The surfaces did not move, so away from them the twin still gives the sign.
>       const double was = plain_field(twin.g, twin.root, p);
>       if (std::fabs(was) > 4.0 * delta &&
>           ((s.value.lo() > 0.0 && was < 0.0) || (s.value.hi() < 0.0 && was > 0.0))) {
>         fail("wrong sign");
>       }
>       if (std::fabs(was) > 4.0 * delta && s.sign_by == SignBy::None) {
>         fail("the sign was not found");
>       }
>       // The bound says what the gaps can hide: twice the measured gap, and not more.
>       if (half_width(s.value) < 2.0 * measured) {
>         fail("the bound ignores the gaps");
>       }
>       // (A point within the bound of the surface has a value that spans both signs. Its
>       // half width is then its distance as well, so it is left out here.)
>       if (s.sign_by == SignBy::Features || s.sign_by == SignBy::Rays) {
>         widest = std::max(widest, half_width(s.value));
>       }
>     }
>     EXPECT_EQ(failures, 0) << file;
>     EXPECT_LE(widest, 3.0 * measured) << file;
>     std::cout << "[   info   ] " << file << ": curves moved " << delta << " mm, measured gap "
>               << measured << " mm, widest bound " << widest << " mm\n";
>   }
> }
>
> // plans/VIEWER_FIXES.md, item 5 (E1 to E3): the curve of one edge of the box is moved 3 microns
> // off its place. That seam is loose and every other one is tight. A bound adds the gap only where
> // the faces at that seam could be the nearest (docs/specs/P2.md, section 14).
> TEST(FaceSet, ALooseSeamWidensTheBoundOnlyNearIt) {
>   const double delta = 0.003;
>   const Vec3 shift = delta * Vec3{0.6, 0.0, 0.8};
>   const int count = full_tier() ? 100000 : 3000;
>   const char* file = "box.stp";
>   fg::brep::Model m = *loaded(file).model;
>   constexpr std::uint32_t kLoose = 0;
>   for (std::uint32_t e = 1; e < m.edges.size(); ++e) {
>     ASSERT_NE(m.edges[e].curve, m.edges[kLoose].curve) << "the curve is not the edge's own";
>   }
>   fg::brep::Curve& curve = m.curves.at(m.edges[kLoose].curve);
>   curve.frame.origin = curve.frame.origin + shift;
>   refit_edges(m);
>   fg::Diagnostics found;
>   const fg::brep::ModelCheck check = fg::brep::check(m, -1.0, found);
>   const double measured = check.solids.at(0).measured_tolerance;
>   ASSERT_GT(measured, 0.5 * delta);
>   EXPECT_DOUBLE_EQ(check.edge_gap.at(kLoose), measured);
>   // E4 starts here: the loosest seam is that edge, with its two faces.
>   ASSERT_FALSE(check.solids[0].loosest.empty());
>   EXPECT_EQ(check.solids[0].loosest[0].edge, kLoose);
>   EXPECT_DOUBLE_EQ(check.solids[0].loosest[0].gap, measured);
>   EXPECT_NE(check.solids[0].loosest[0].faces[1], fg::brep::kNoIndex);
>
>   fg::Diagnostics diagnostics;
>   const std::shared_ptr<const FaceSet> set = FaceSet::build(m, 0, check, diagnostics);
>   const std::shared_ptr<const FaceSet> whole = FaceSet::build(m, 0, measured, diagnostics);
>   EXPECT_EQ(set->info().exact, set->info().faces);
>   EXPECT_DOUBLE_EQ(set->info().tolerance, measured);  // the worst on the part is kept
>   // The faces at the loose edge's two corners have the gap. The two others have none, or what
>   // the rounding of the file's numbers leaves.
>   std::vector<bool> loose_face(m.faces.size(), false);
>   int loose_faces = 0;
>   for (const auto& [face, gap] : set->face_gaps()) {
>     if (gap > 1e-9) {
>       loose_face.at(face) = true;
>       ++loose_faces;
>       EXPECT_DOUBLE_EQ(gap, measured);
>     }
>   }
>   EXPECT_EQ(loose_faces, 4);
>
>   const Twin twin = twin_of(file);
>   const FaceCloud cloud = face_cloud(m, 0, twin, 36);
>   const auto away_from_loose = [&](const Vec3& q, double reach) {
>     for (const FacePoint& fp : cloud.points) {
>       if (loose_face[fp.face] && norm(q - fp.point) <= reach) return false;
>     }
>     return true;
>   };
>   int failures = 0;
>   const auto fail = [&](const std::string& what, const Vec3& p, const FaceSetSample& s) {
>     if (++failures <= 5) {
>       ADD_FAILURE() << what << " at (" << p.x << ", " << p.y << ", " << p.z << "): value ["
>                     << s.value.lo() << ", " << s.value.hi() << "]";
>     }
>   };
>
>   // E1: on a tight face away from the loose seam the bound is under 0.000001 mm.
>   int away = 0;
>   double widest_away = 0.0;
>   for (const FacePoint& fp : cloud.points) {
>     if (fp.on_edge || loose_face[fp.face]) continue;
>     for (const double t : {-0.5, -0.05, 0.05, 0.5}) {
>       const Vec3 q = fp.point + t * fp.normal;
>       if (!away_from_loose(q, std::fabs(t) + 4.0 * measured + cloud.cover + 0.01)) continue;
>       const FaceSetSample s = set->eval(q);
>       ++away;
>       widest_away = std::max(widest_away, half_width(s.value));
>       if (!(half_width(s.value) < 1e-6)) fail("a wide bound away from the seam", q, s);
>     }
>   }
>   EXPECT_GE(away, 100);
>
>   // E2: next to the loose seam the bound is never smaller than its gap.
>   std::mt19937_64 rng(kSeed + 51);
>   std::uniform_real_distribution<double> unit(-1.0, 1.0);
>   const Vec3 v0 = m.vertices.at(m.edges[kLoose].v0).point;
>   const Vec3 v1 = m.vertices.at(m.edges[kLoose].v1).point;
>   double narrowest_near = 1e300;
>   for (int i = 0; i < 1000; ++i) {
>     const Vec3 q =
>         v0 + (0.5 + 0.5 * unit(rng)) * (v1 - v0) + 0.2 * Vec3{unit(rng), unit(rng), unit(rng)};
>     const FaceSetSample s = set->eval(q);
>     narrowest_near = std::min(narrowest_near, half_width(s.value));
>     if (half_width(s.value) < measured) fail("a bound below the gap beside the seam", q, s);
>   }
>
>   // E3: no answer outside its bound, against a brute-force search of the same model. No decision
>   // differs from the one the gaps of the whole solid give, but one: a point that is off the
>   // surface by more than the gaps of its place gets its side, and the twin agrees with it (the
>   // surfaces did not move).
>   const std::vector<Vec3> points = solid_points(m, cloud, set->info().bounds, rng, count);
>   double narrower = 0.0;
>   int sided = 0;
>   for (const Vec3& p : points) {
>     const FaceSetSample s = set->eval(p);
>     const FaceSetSample w = whole->eval(p);
>     if (!s.value.is_valid() || !s.lower_ok || !s.upper_ok) {
>       fail("no full answer", p, s);
>       continue;
>     }
>     if (w.sign_by == SignBy::Surface && s.sign_by != SignBy::Surface) {
>       ++sided;
>       const double was = plain_field(twin.g, twin.root, p);
>       if ((s.value.lo() > 0.0) != (was > 0.0)) fail("a side the twin does not have", p, s);
>     } else if (s.sign_by != w.sign_by) {
>       fail("another way to the side than with the gaps of the whole solid", p, s);
>     }
>     if (s.face != w.face || s.lower_ok != w.lower_ok || s.upper_ok != w.upper_ok) {
>       fail("another decision than with the gaps of the whole solid", p, s);
>     }
>     if (half_width(s.value) > half_width(w.value)) fail("wider than the whole solid's", p, s);
>     narrower = std::max(narrower, half_width(w.value) - half_width(s.value));
>     const NearestFace brute = nearest_face(cloud, p);
>     const Interval size = magnitude(s.value);
>     if (size.lo() > brute.distance + 1e-9 || size.hi() < brute.distance - cloud.cover - 1e-9) {
>       fail("not the brute-force distance " + std::to_string(brute.distance), p, s);
>     }
>   }
>   // E3 on the bricks, whose bits the card gives too (E5): an answer's own bound and the gaps that
>   // can matter where it is, as the engine states them.
>   const std::shared_ptr<const fg::brep::Bricks> bricks = fg::brep::build_bricks(set);
>   ASSERT_NE(bricks, nullptr);
>   std::vector<fg::brep::brick::Answer> answers(points.size());
>   fg::brep::evaluate(*bricks, points, answers, 1);
>   std::size_t certified = 0;
>   for (std::size_t i = 0; i < points.size(); ++i) {
>     const fg::brep::brick::Answer& a = answers[i];
>     if (a.state != fg::brep::brick::kCertified) continue;
>     ++certified;
>     const double size = std::fabs(static_cast<double>(a.value));
>     const double bound = a.bound + set->gaps_near(points[i], size + a.bound);
>     const NearestFace brute = nearest_face(cloud, points[i]);
>     if (size - bound > brute.distance + 1e-9 ||
>         size + bound < brute.distance - cloud.cover - 1e-9) {
>       FaceSetSample shown;
>       shown.value = Interval(size - bound, size + bound);
>       fail("bricks: not the brute-force distance " + std::to_string(brute.distance), points[i],
>            shown);
>     }
>   }
>   EXPECT_GT(certified, points.size() / 2);
>   EXPECT_EQ(failures, 0);
>   std::cout << "[   info   ] gap " << measured << " mm on one seam: " << away
>             << " points away from it, widest bound there " << widest_away
>             << " mm; beside it the narrowest bound " << narrowest_near
>             << " mm; most a bound got narrower " << narrower << " mm; " << sided
>             << " points got their side\n";
> }
>
> // Every plane of the box is moved 0.3 mm along its own normal. The edges and the vertices stay,
> // so each face now ends in a step of that height. A ray can pass through such a step and meet
> // neither of the two faces, or both: it must be given up, never counted.
> TEST(FaceSet, ARayNeverSlipsThroughTheStepBetweenTwoFaces) {
>   const double delta = 0.3;
>   const int count = full_tier() ? 100000 : 3000;
>   fg::brep::Model m = *loaded("box.stp").model;
>   for (fg::brep::Surface& s : m.surfaces) {
>     if (s.kind == fg::brep::SurfaceKind::Plane) {
>       s.frame.origin = s.frame.origin + delta * s.frame.z;
>     }
>   }
>   fg::Diagnostics found;
>   const fg::brep::ModelCheck check = fg::brep::check(m, -1.0, found);
>   const double measured = check.solids.at(0).measured_tolerance;
>   EXPECT_NEAR(measured, delta, 1e-9);
>   fg::Diagnostics diagnostics;
>   const std::shared_ptr<const FaceSet> set = FaceSet::build(m, 0, measured, diagnostics);
>   ASSERT_NE(set, nullptr);
>   EXPECT_FALSE(set->info().inside_out);
>
>   const Twin twin = twin_of("box.stp");
>   const Box3 b = loaded("box.stp").box;
>   std::mt19937_64 rng(kSeed + 18);
>   std::uniform_real_distribution<double> unit(0.0, 1.0);
>   int clear = 0;
>   int decided = 0;
>   int failures = 0;
>   for (int i = 0; i < count; ++i) {
>     const Vec3 p{b.lo.x - 5.0 + unit(rng) * (b.hi.x - b.lo.x + 10.0),
>                  b.lo.y - 5.0 + unit(rng) * (b.hi.y - b.lo.y + 10.0),
>                  b.lo.z - 5.0 + unit(rng) * (b.hi.z - b.lo.z + 10.0)};
>     // The solid the file states is the box up to the steps: farther from its surface the side
>     // is the box's.
>     const double was = plain_field(twin.g, twin.root, p);
>     if (std::fabs(was) <= 4.0 * delta) {
>       continue;
>     }
>     ++clear;
>     const Tri rays = set->inside_by_rays(p);
>     if (rays != Tri::Maybe) {
>       ++decided;
>       if ((rays == Tri::Yes) != (was < 0.0) && ++failures <= 5) {
>         ADD_FAILURE() << "rays say " << (rays == Tri::Yes ? "inside" : "outside") << " at (" << p.x
>                       << ", " << p.y << ", " << p.z << "), the box says " << was;
>       }
>     }
>     const FaceSetSample s = set->eval(p);
>     if (((s.value.lo() > 0.0 && was < 0.0) || (s.value.hi() < 0.0 && was > 0.0)) &&
>         ++failures <= 5) {
>       ADD_FAILURE() << "wrong sign at (" << p.x << ", " << p.y << ", " << p.z << "): value ["
>                     << s.value.lo() << ", " << s.value.hi() << "], the box says " << was;
>     }
>   }
>   EXPECT_EQ(failures, 0);
>   // Giving up is allowed, but most rays are nowhere near a step.
>   EXPECT_GT(2 * decided, clear);
>   std::cout << "[   info   ] planes moved " << delta << " mm, measured gap " << measured
>             << " mm: " << clear << " points clear of the surface, rays decided at " << decided
>             << "\n";
> }
>
> // ----------------------------------------------------------------------------- criterion 16
> // What is asked of a solid some of whose faces are known only as boxes, against the same solid
> // with every face evaluated. `boxes` are the boxes of those faces as the test knows them.
> void expect_honest(const Loaded& full, const FaceSet& set, const fg::brep::Model& m,
>                    const std::vector<Box3>& boxes, std::uint64_t seed, const char* label) {
>   const auto to_boxes = [&](Vec3 p) {
>     double best = 1e300;
>     for (const Box3& b : boxes) {
>       const Vec3 d{std::max({b.lo.x - p.x, p.x - b.hi.x, 0.0}),
>                    std::max({b.lo.y - p.y, p.y - b.hi.y, 0.0}),
>                    std::max({b.lo.z - p.z, p.z - b.hi.z, 0.0})};
>       best = std::min(best, norm(d));
>     }
>     return best;
>   };
>   std::mt19937_64 rng(seed);
>   const int count = full_tier() ? 100000 : 5000;
>   const std::vector<Vec3> points = solid_points(m, full.cloud, full.box, rng, count);
>   int certified = 0;
>   int unknown = 0;
>   int failures = 0;
>   for (const Vec3& p : points) {
>     const FaceSetSample whole = full.set->eval(p);
>     const FaceSetSample part = set.eval(p);
>     const double distance = magnitude(whole.value).hi();
>     const double reach = to_boxes(p);
>     const bool sure = part.lower_ok && part.upper_ok;
>     certified += sure ? 1 : 0;
>     unknown += sure ? 0 : 1;
>     const auto fail = [&](const char* what) {
>       if (++failures <= 5) {
>         ADD_FAILURE() << label << ": " << what << " at (" << p.x << ", " << p.y << ", " << p.z
>                       << ")";
>       }
>     };
>     if (sure) {
>       // No certified result differs from the full model beyond its bound.
>       if (part.value.hi() < whole.value.lo() || part.value.lo() > whole.value.hi()) {
>         fail("a certified result differs from the full model");
>       }
>       if (!part.has_closest) {
>         fail("a certified result has no closest point");
>       }
>     }
>     // Far from those faces: certified, and the same numbers as the full model.
>     if (reach > distance + 1e-6) {
>       if (!sure) {
>         fail("unknown far from the faces that are not evaluated");
>       } else if (!(part.value == whole.value)) {
>         fail("far from the faces that are not evaluated the value changed");
>       }
>     }
>     // Where one of them is the nearest face: nothing is promised.
>     if (reach < magnitude(whole.value).lo() - 1e-6 && sure) {
>       fail("certified where a face that is not evaluated is nearer");
>     }
>   }
>   EXPECT_EQ(failures, 0) << label;
>   EXPECT_GT(certified, count / 10) << label;
>   EXPECT_GT(unknown, count / 100) << label;
>   std::cout << "[   info   ] " << label << ": " << certified << " certified, " << unknown
>             << " unknown\n";
> }
>
> // The bracket with one straight edge given a curve the kernel does not evaluate: the same
> // straight stretch as a B-spline curve of degree 17, one above the highest that is. The two
> // faces that use the edge are then known only as boxes.
> TEST(FaceSet, AFaceThatIsNotEvaluatedNeverGivesAConfidentWrongAnswer) {
>   const Loaded& full = loaded("bracket.stp");
>   fg::brep::Model m = *full.model;
>   // A straight edge between two flat faces, so that the boxes of those faces are known here
>   // from their vertices alone.
>   const auto between_flat_faces = [&](std::uint32_t edge) {
>     for (const fg::brep::Face& face : m.faces) {
>       for (const fg::brep::Loop& loop : face.loops) {
>         for (const fg::brep::CoEdge& ce : loop.coedges) {
>           if (ce.edge == edge && m.surfaces[face.surface].kind != fg::brep::SurfaceKind::Plane) {
>             return false;
>           }
>         }
>       }
>     }
>     return true;
>   };
>   std::uint32_t changed = fg::brep::kNoIndex;
>   for (std::uint32_t i = 0; i < m.edges.size() && changed == fg::brep::kNoIndex; ++i) {
>     if (m.curves[m.edges[i].curve].kind == fg::brep::CurveKind::Line && between_flat_faces(i)) {
>       changed = i;
>     }
>   }
>   ASSERT_NE(changed, fg::brep::kNoIndex);
>   fg::brep::BSplineCurve spline;
>   spline.degree = fg::brep::kMaxCurveDegree + 1;
>   const Vec3 from = m.vertices[m.edges[changed].v0].point;
>   const Vec3 to = m.vertices[m.edges[changed].v1].point;
>   for (std::uint32_t i = 0; i <= spline.degree; ++i) {
>     spline.points.push_back(from + (static_cast<double>(i) / spline.degree) * (to - from));
>   }
>   spline.knots.assign(spline.degree + 1, 0.0);
>   spline.knots.insert(spline.knots.end(), spline.degree + 1, 1.0);
>   m.splines.push_back(spline);
>   fg::brep::Curve curve;
>   curve.kind = fg::brep::CurveKind::BSpline;
>   curve.spline = static_cast<std::uint32_t>(m.splines.size() - 1);
>   m.curves.push_back(curve);
>   m.edges[changed].curve = static_cast<std::uint32_t>(m.curves.size() - 1);
>
>   fg::Diagnostics diagnostics;
>   const std::shared_ptr<const FaceSet> set = FaceSet::build(m, 0, full.tolerance, diagnostics);
>   EXPECT_EQ(set->info().bound_only, 2U);
>   EXPECT_EQ(set->info().unbounded, 0U);
>   EXPECT_EQ(set->info().exact + 2U, set->info().faces);
>   EXPECT_EQ(diagnostics.count("face_set.bound_only"), 2U);
>
>   // The boxes of the two faces, found here from their vertices (both are flat).
>   std::vector<Box3> boxes;
>   for (std::uint32_t fi = 0; fi < m.faces.size(); ++fi) {
>     bool uses = false;
>     Box3 box{};
>     bool first = true;
>     for (const fg::brep::Loop& loop : m.faces[fi].loops) {
>       for (const fg::brep::CoEdge& ce : loop.coedges) {
>         uses = uses || ce.edge == changed;
>         for (const std::uint32_t v : {m.edges[ce.edge].v0, m.edges[ce.edge].v1}) {
>           const Vec3 q = m.vertices[v].point;
>           box = first ? Box3{q, q} : hull(box, Box3{q, q});
>           first = false;
>         }
>       }
>     }
>     if (uses) {
>       boxes.push_back(box);
>     }
>   }
>   ASSERT_EQ(boxes.size(), 2U);
>   expect_honest(full, *set, m, boxes, kSeed + 16, "bracket with two faces as boxes");
> }
>
> // The same from a file: the bracket with the end face of one leg on a B-spline surface, whose
> // degree is raised here above the highest that is evaluated. What is left is the box of the
> // surface's control points, which the test knows from the fixture (tools/gen_step_fixtures.py).
> TEST(FaceSet, ABSplineFaceOfTooHighADegreeIsKeptAsTheBoxOfItsControlPoints) {
>   const Loaded& full = loaded("bracket.stp");
>   const fg::io::ImportResult r = import_step("bracket_bspline.stp");
>   ASSERT_EQ(r.parts.size(), 1U);
>   const fg::brep::Model m = with_unevaluated_splines(r.parts[0].model);
>   // The same tolerance as the full model, so that the numbers can be compared bit for bit. Gaps
>   // to a freeform surface are measured to its rounding.
>   EXPECT_LE(r.parts[0].check.solids.at(0).measured_tolerance, full.tolerance + 1e-11);
>   fg::Diagnostics diagnostics;
>   const std::shared_ptr<const FaceSet> set = FaceSet::build(m, 0, full.tolerance, diagnostics);
>   EXPECT_EQ(set->info().bound_only, 1U);
>   EXPECT_EQ(set->info().unbounded, 0U);
>   EXPECT_EQ(set->info().exact + 1U, set->info().faces);
>   EXPECT_TRUE(set->info().bounds.is_finite());
>   EXPECT_TRUE(set->info().closed);
>   EXPECT_EQ(diagnostics.count("face_set.bound_only"), 1U);
>   EXPECT_FALSE(diagnostics.has_errors());
>   const std::vector<Box3> boxes = {Box3{{40.0, -1.0, -1.0}, {40.0, 25.0, 5.0}}};
>   expect_honest(full, *set, m, boxes, kSeed + 17, "bracket with a B-spline face");
> }
>
> // The P1 fixture with a B-spline surface and two B-spline edge curves, one of them rational. The
> // rational curve is a quarter circle that leaves the box sideways, off both of its faces: that is
> // measured as a gap of several millimetres, and the solid is known no better than that.
> TEST(FaceSet, BSplineEdgesAndSurfacesAllGetBoxes) {
>   const fg::io::ImportResult r = import_step("box_bspline.stp");
>   ASSERT_EQ(r.parts.size(), 1U);
>   const double gap = r.parts[0].check.solids.at(0).measured_tolerance;
>   EXPECT_GT(gap, 5.0);
>   EXPECT_LT(gap, 10.0);
>   for (const bool evaluated : {true, false}) {
>     SCOPED_TRACE(evaluated);
>     fg::Diagnostics diagnostics;
>     const fg::brep::Model& m = r.parts[0].model;
>     const std::shared_ptr<const FaceSet> set =
>         FaceSet::build(evaluated ? m : with_unevaluated_splines(m), 0, gap, diagnostics);
>     EXPECT_EQ(set->info().faces, 6U);
>     EXPECT_EQ(set->info().unbounded, 0U);
>     EXPECT_GE(set->info().bound_only, evaluated ? 0U : 1U);
>     EXPECT_EQ(set->info().exact + set->info().bound_only, 6U);
>     EXPECT_TRUE(set->info().bounds.is_finite());
>     EXPECT_FALSE(diagnostics.has_errors());
>     EXPECT_LE(set->info().bounds.hi.z, 12.7 + gap + 1e-6);
>     if (!evaluated) {
>       // The top face is known as the 100 x 100 patch of its control points, at z = 12.7.
>       EXPECT_LE(set->info().bounds.lo.x, -50.0);
>       EXPECT_GE(set->info().bounds.hi.x, 50.0);
>       // Beside the box, level with it, the patch is nearer than any face that is evaluated.
>       const FaceSetSample s = set->eval({-30.0, 15.0, 6.0});
>       EXPECT_FALSE(s.lower_ok && s.upper_ok);
>     }
>   }
> }
>
> // A face whose surface is of a kind that gives no box leaves nothing to say about the solid.
> TEST(FaceSet, AFaceWithoutABoxMakesTheWholeSolidUnknown) {
>   const Loaded& full = loaded("bracket.stp");
>   // A kind the reader could not use at all, and a B-spline surface whose box it could not
>   // establish (a weight that is not positive, say).
>   for (const fg::brep::SurfaceKind kind :
>        {fg::brep::SurfaceKind::Unsupported, fg::brep::SurfaceKind::BSpline,
>         fg::brep::SurfaceKind::Revolution, fg::brep::SurfaceKind::Extrusion}) {
>     SCOPED_TRACE(to_string(kind));
>     fg::brep::Model m = *full.model;
>     fg::brep::Surface& surface = m.surfaces[m.faces[m.solids[0].shells[0].faces[2]].surface];
>     surface.kind = kind;
>     surface.boxed = false;
>     fg::Diagnostics diagnostics;
>     const std::shared_ptr<const FaceSet> set = FaceSet::build(m, 0, full.tolerance, diagnostics);
>     EXPECT_EQ(set->info().unbounded, 1U);
>     EXPECT_FALSE(set->info().bounds.is_finite());
>     EXPECT_EQ(diagnostics.count("face_set.unbounded"), 1U);
>     EXPECT_TRUE(diagnostics.has_errors());
>     std::mt19937_64 rng(kSeed + 18);
>     for (int i = 0; i < 200; ++i) {
>       const FaceSetSample s = set->eval(random_point(rng, 60.0));
>       EXPECT_FALSE(s.lower_ok);
>       EXPECT_FALSE(s.upper_ok);
>       EXPECT_FALSE(s.has_closest);
>     }
>   }
> }
>
> // An open shell has no inside: distances are given without a promise.
> TEST(FaceSet, AnOpenShellIsNeverCertified) {
>   const fg::io::ImportResult r = import_step("box_missing_face.stp");
>   ASSERT_EQ(r.parts.size(), 1U);
>   fg::Diagnostics diagnostics;
>   const std::shared_ptr<const FaceSet> set = FaceSet::build(
>       r.parts[0].model, 0, r.parts[0].check.solids.at(0).measured_tolerance, diagnostics);
>   EXPECT_FALSE(set->info().closed);
>   EXPECT_EQ(diagnostics.count("face_set.open"), 1U);
>   std::mt19937_64 rng(kSeed + 19);
>   for (int i = 0; i < 200; ++i) {
>     const FaceSetSample s = set->eval(random_point(rng, 60.0));
>     EXPECT_FALSE(s.lower_ok);
>     EXPECT_FALSE(s.upper_ok);
>     EXPECT_EQ(s.sign_by == SignBy::Features || s.sign_by == SignBy::Rays, false);
>   }
> }
>
> // ----------------------------------------------------------------------------- criterion 17
> TEST(FaceSet, TheHierarchyChangesNothing) {
>   const int count = full_tier() ? 20000 : 2000;
>   for (const char* file : kModels) {
>     const Loaded& l = loaded(file);
>     std::mt19937_64 rng(kSeed + 17);
>     const std::vector<Vec3> points = solid_points(*l.model, l.cloud, l.box, rng, count);
>     int failures = 0;
>     for (const Vec3& p : points) {
>       FaceSetQuery all;
>       all.hierarchy = false;
>       const FaceSetSample a = l.set->eval(p);
>       const FaceSetSample b = l.set->eval(p, all);
>       const bool same = a.value == b.value && a.lower_ok == b.lower_ok &&
>                         a.upper_ok == b.upper_ok && a.has_closest == b.has_closest &&
>                         a.closest.x == b.closest.x && a.closest.y == b.closest.y &&
>                         a.closest.z == b.closest.z && a.gradient == b.gradient &&
>                         a.face == b.face && a.sign_by == b.sign_by;
>       if (!same && ++failures <= 5) {
>         ADD_FAILURE() << "the hierarchy changed the answer" << at(l, p);
>       }
>     }
>     EXPECT_EQ(failures, 0) << file;
>   }
> }
>
> // ------------------------------------------------------------- faces with many edges
> // A prism over a star with 400 sides and seven round holes: its top and bottom have 407 edges each,
> // so they are searched through the hierarchy over a face's edges. The reference is the distance
> // to a polygon with round holes, pulled straight up, which has a closed form.
> struct Star {
>   static constexpr int kSides = 400;
>   static constexpr double kHalf = 4.0;  // half the height
>   std::vector<Vec3> corner;             // z = 0
>   std::vector<Vec3> hole;               // the centre, with the radius in z
>
>   Star() {
>     for (int i = 0; i < kSides; ++i) {
>       const double a = 2.0 * 3.141592653589793 * i / kSides;
>       const double r = (i % 2 == 0 ? 50.0 : 47.0) + 4.0 * std::sin(5.0 * a);
>       corner.push_back({r * std::cos(a) + 3.0, r * std::sin(a) - 2.0, 0.0});
>     }
>     hole.push_back({3.0, -2.0, 9.0});
>     for (int i = 0; i < 6; ++i) {
>       const double a = 2.0 * 3.141592653589793 * (i + 0.2) / 6;
>       hole.push_back({3.0 + 27.0 * std::cos(a), -2.0 + 27.0 * std::sin(a), 4.0 + 0.5 * i});
>     }
>   }
>
>   fg::brep::Model model() const {
>     using namespace fg::brep;
>     Model m;
>     const auto frame = [](Vec3 o, Vec3 x, Vec3 z) {
>       fg::Frame3 f;
>       f.origin = o;
>       f.x = x;
>       f.y = fg::cross(z, x);
>       f.z = z;
>       return f;
>     };
>     const auto index = [](const auto& v) { return static_cast<std::uint32_t>(v.size() - 1); };
>     const auto line = [&](std::uint32_t a, std::uint32_t b) {
>       const Vec3 from = m.vertices[a].point;
>       const Vec3 way = m.vertices[b].point - from;
>       const double len = fg::norm(way);
>       const Vec3 x = way / len;
>       const Vec3 up = std::fabs(x.z) > 0.5 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 0.0, 1.0};
>       Curve c;
>       c.kind = CurveKind::Line;
>       c.frame = frame(from, x, up);
>       m.curves.push_back(c);
>       Edge e;
>       e.curve = index(m.curves);
>       e.v0 = a;
>       e.v1 = b;
>       e.t1 = len;
>       m.edges.push_back(e);
>       return index(m.edges);
>     };
>     const auto face = [&](SurfaceKind kind, const fg::Frame3& f, double r, bool same_sense,
>                           std::vector<Loop> loops) {
>       Surface s;
>       s.kind = kind;
>       s.frame = f;
>       s.params[0] = r;
>       m.surfaces.push_back(s);
>       Face out;
>       out.surface = index(m.surfaces);
>       out.same_sense = same_sense;
>       out.loops = std::move(loops);
>       m.faces.push_back(out);
>     };
>     const auto n = static_cast<std::uint32_t>(kSides);
>     for (const double z : {-kHalf, kHalf}) {
>       for (const Vec3& c : corner) {
>         m.vertices.push_back({{c.x, c.y, z}, {}});
>       }
>     }
>     for (const std::uint32_t level : {0U, n}) {
>       for (std::uint32_t i = 0; i < n; ++i) {
>         line(level + i, level + (i + 1) % n);  // edge number level + i
>       }
>     }
>     for (std::uint32_t i = 0; i < n; ++i) {
>       line(i, n + i);  // edge number 2 n + i
>     }
>     Loop bottom;
>     Loop top;
>     for (std::uint32_t i = 0; i < n; ++i) {
>       bottom.coedges.push_back({n - 1 - i, true});
>       top.coedges.push_back({n + i, false});
>       Loop side;
>       side.coedges = {{i, false}, {2 * n + (i + 1) % n, false}, {n + i, true}, {2 * n + i, true}};
>       const Vec3 way = m.vertices[(i + 1) % n].point - m.vertices[i].point;
>       const Vec3 x = way / fg::norm(way);
>       face(SurfaceKind::Plane, frame(m.vertices[i].point, x, {x.y, -x.x, 0.0}), 0.0, true, {side});
>     }
>     std::vector<Loop> low{bottom};
>     std::vector<Loop> high{top};
>     for (const Vec3& h : hole) {
>       const double r = h.z;
>       std::uint32_t ring[2];
>       for (const int level : {0, 1}) {
>         const double z = level == 0 ? -kHalf : kHalf;
>         m.vertices.push_back({{h.x + r, h.y, z}, {}});
>         Curve c;
>         c.kind = CurveKind::Circle;
>         c.frame = frame({h.x, h.y, z}, {1.0, 0.0, 0.0}, {0.0, 0.0, 1.0});
>         c.params[0] = r;
>         m.curves.push_back(c);
>         Edge e;
>         e.curve = index(m.curves);
>         e.v0 = e.v1 = index(m.vertices);
>         e.t1 = 2.0 * 3.141592653589793;
>         m.edges.push_back(e);
>         ring[level] = index(m.edges);
>       }
>       low.push_back({{{ring[0], false}}, kNoIndex});
>       high.push_back({{{ring[1], true}}, kNoIndex});
>       face(SurfaceKind::Cylinder, frame({h.x, h.y, 0.0}, {1.0, 0.0, 0.0}, {0.0, 0.0, 1.0}), r,
>            false, {{{{ring[0], true}}, kNoIndex}, {{{ring[1], false}}, kNoIndex}});
>     }
>     face(SurfaceKind::Plane, frame({0.0, 0.0, -kHalf}, {1.0, 0.0, 0.0}, {0.0, 0.0, -1.0}), 0.0,
>          true, low);
>     face(SurfaceKind::Plane, frame({0.0, 0.0, kHalf}, {1.0, 0.0, 0.0}, {0.0, 0.0, 1.0}), 0.0, true,
>          high);
>     Shell shell;
>     for (std::uint32_t i = 0; i < m.faces.size(); ++i) {
>       shell.faces.push_back(i);
>     }
>     shell.closed = true;
>     Solid solid;
>     solid.shells.push_back(shell);
>     m.solids.push_back(solid);
>     return m;
>   }
>
>   double distance(Vec3 p) const {
>     double flat = 1e300;
>     bool inside = false;
>     for (std::size_t i = 0; i < corner.size(); ++i) {
>       const Vec3 a = corner[i];
>       const Vec3 b = corner[(i + 1) % corner.size()];
>       const double ex = b.x - a.x;
>       const double ey = b.y - a.y;
>       const double t =
>           std::clamp(((p.x - a.x) * ex + (p.y - a.y) * ey) / (ex * ex + ey * ey), 0.0, 1.0);
>       flat = std::min(flat, std::hypot(p.x - a.x - t * ex, p.y - a.y - t * ey));
>       if ((a.y > p.y) != (b.y > p.y) && p.x < a.x + (p.y - a.y) / ey * ex) {
>         inside = !inside;
>       }
>     }
>     for (const Vec3& h : hole) {
>       const double off = std::hypot(p.x - h.x, p.y - h.y) - h.z;
>       flat = std::min(flat, std::fabs(off));
>       inside = inside && off > 0.0;
>     }
>     flat = inside ? -flat : flat;
>     const double up = std::fabs(p.z) - kHalf;
>     return std::min(std::max(flat, up), 0.0) + std::hypot(std::max(flat, 0.0), std::max(up, 0.0));
>   }
> };
>
> TEST(FaceSet, AFaceWithManyEdgesGivesTheSameAnswers) {
>   const Star star;
>   const fg::brep::Model model = star.model();
>   fg::Diagnostics diagnostics;
>   const std::shared_ptr<const FaceSet> set = FaceSet::build(model, 0, 0.0, diagnostics);
>   ASSERT_EQ(set->info().exact, 409U);
>   ASSERT_TRUE(set->info().closed);
>   ASSERT_FALSE(set->info().inside_out);
>   std::mt19937_64 rng(kSeed + 20);
>   const int count = full_tier() ? 50000 : 5000;
>   int failures = 0;
>   for (int i = 0; i < count; ++i) {
>     Vec3 p = random_point(rng, i % 2 == 0 ? 70.0 : 55.0);
>     if (i % 2 != 0) {
>       p.z *= 0.1;  // near the two large faces
>     }
>     if (i % 8 == 1) {  // and right beside the outline
>       const Vec3 c = star.corner[static_cast<std::size_t>(i) % star.corner.size()];
>       p = {c.x + 0.02 * p.x, c.y + 0.02 * p.y, p.z};
>     }
>     const FaceSetSample s = set->eval(p);
>     const double want = star.distance(p);
>     if ((!s.lower_ok || !s.upper_ok || want < s.value.lo() - 1e-9 || want > s.value.hi() + 1e-9 ||
>          half_width(s.value) > 1e-9) &&
>         ++failures <= 5) {
>       ADD_FAILURE() << "(" << p.x << ", " << p.y << ", " << p.z << "): [" << s.value.lo() << ", "
>                     << s.value.hi() << "], the formula says " << want;
>     }
>     FaceSetQuery all;
>     all.hierarchy = false;
>     const FaceSetSample b = set->eval(p, all);
>     if ((s.value != b.value || s.gradient != b.gradient || s.face != b.face ||
>          s.sign_by != b.sign_by) &&
>         ++failures <= 5) {
>       ADD_FAILURE() << "the hierarchy changed the answer";
>     }
>     const Tri rays = set->inside_by_rays(p);
>     if (rays != Tri::Maybe && std::fabs(want) > 1e-9 && (rays == Tri::Yes) != (want < 0.0) &&
>         ++failures <= 5) {
>       ADD_FAILURE() << "the rays find the wrong side";
>     }
>   }
>   EXPECT_EQ(failures, 0);
> }
>
> // ------------------------------------------------------------------------- the content id
> // The id names what the answers depend on: the solid's geometry, its face numbers and the
> // tolerance. Where the file kept its entities does not matter.
> TEST(FaceSet, TheContentIdNamesTheSolidAndNothingElse) {
>   std::map<std::string, std::string> seen;
>   for (const char* file : kModels) {
>     const Loaded& l = loaded(file);
>     const std::string id = fg::to_hex(l.set->info().id);
>     EXPECT_EQ(id.size(), 64U);
>     for (const auto& [other, other_id] : seen) {
>       EXPECT_NE(id, other_id) << file << " and " << other;
>     }
>     seen[file] = id;
>     // Read again, it is the same solid.
>     const fg::io::ImportResult again = import_step(file);
>     fg::Diagnostics diagnostics;
>     EXPECT_EQ(FaceSet::build(again.parts[0].model, 0, l.tolerance, diagnostics)->info().id,
>               l.set->info().id)
>         << file;
>   }
>   // The two cylinders differ in how the side is cut into faces, and so do their ids. The two
>   // spheres differ in a loop that is a single vertex.
>   EXPECT_NE(seen["cylinder_seam.stp"], seen["cylinder_seamless.stp"]);
>   EXPECT_NE(seen["sphere_seam.stp"], seen["sphere_vertex_loop.stp"]);
>
>   const Loaded& l = loaded("bracket.stp");
>   const auto id_of = [&](const fg::brep::Model& m, double tolerance) {
>     fg::Diagnostics diagnostics;
>     return FaceSet::build(m, 0, tolerance, diagnostics)->info().id;
>   };
>   const fg::Digest base = l.set->info().id;
>   EXPECT_EQ(id_of(*l.model, l.tolerance), base);
>   // What does not matter: where the entities were in the file, and names.
>   {
>     fg::brep::Model m = *l.model;
>     for (fg::brep::Face& f : m.faces) {
>       f.source.entity_id += 1000;
>       f.name = "renamed";
>     }
>     for (fg::brep::Edge& e : m.edges) {
>       e.source.entity_id += 1000;
>     }
>     m.solids[0].name = "another name";
>     EXPECT_EQ(id_of(m, l.tolerance), base);
>   }
>   // What matters: every number and every flag the answers depend on.
>   const auto changed = [&](const char* what, const std::function<void(fg::brep::Model&)>& edit) {
>     fg::brep::Model m = *l.model;
>     edit(m);
>     EXPECT_NE(id_of(m, l.tolerance), base) << what;
>   };
>   EXPECT_NE(id_of(*l.model, l.tolerance + 1e-9), base) << "the tolerance";
>   changed("a vertex", [](fg::brep::Model& m) { m.vertices[3].point.y += 1e-9; });
>   changed("a surface radius", [](fg::brep::Model& m) {
>     for (fg::brep::Surface& s : m.surfaces) {
>       if (s.kind == fg::brep::SurfaceKind::Cylinder) {
>         s.params[0] = std::nextafter(s.params[0], 1e9);
>         return;
>       }
>     }
>   });
>   changed("a surface frame", [](fg::brep::Model& m) { m.surfaces[0].frame.origin.z += 1e-9; });
>   changed("a curve frame", [](fg::brep::Model& m) { m.curves[0].frame.origin.x += 1e-9; });
>   changed("the sense of a face",
>           [](fg::brep::Model& m) { m.faces[4].same_sense = !m.faces[4].same_sense; });
>   changed("the sense of an edge",
>           [](fg::brep::Model& m) { m.edges[2].same_sense = !m.edges[2].same_sense; });
>   changed("the direction of an edge in a loop", [](fg::brep::Model& m) {
>     m.faces[0].loops[0].coedges[0].reversed = !m.faces[0].loops[0].coedges[0].reversed;
>   });
>   changed("an edge's range", [](fg::brep::Model& m) { m.edges[5].t1 += 1e-9; });
>   changed("the order of the faces", [](fg::brep::Model& m) {
>     std::swap(m.solids[0].shells[0].faces[0], m.solids[0].shells[0].faces[1]);
>   });
>   changed("a face that is not complete", [](fg::brep::Model& m) { m.faces[1].complete = false; });
>   changed("the box of a surface that is not evaluated", [](fg::brep::Model& m) {
>     m.surfaces[0].kind = fg::brep::SurfaceKind::BSpline;
>     m.surfaces[0].boxed = true;
>     m.surfaces[0].box = Box3{{0.0, 0.0, 0.0}, {1.0, 1.0, 1.0}};
>   });
>   // Another solid of the same part is another id, even with the same geometry.
>   {
>     fg::brep::Model m = *l.model;
>     const std::uint32_t first = static_cast<std::uint32_t>(m.faces.size());
>     for (std::uint32_t i = 0; i < first; ++i) {
>       m.faces.push_back(m.faces[i]);
>     }
>     fg::brep::Solid copy = m.solids[0];
>     for (fg::brep::Shell& shell : copy.shells) {
>       for (std::uint32_t& f : shell.faces) {
>         f += first;
>       }
>     }
>     m.solids.push_back(copy);
>     fg::Diagnostics diagnostics;
>     EXPECT_EQ(FaceSet::build(m, 0, l.tolerance, diagnostics)->info().id, base);
>     EXPECT_NE(FaceSet::build(m, 1, l.tolerance, diagnostics)->info().id, base)
>         << "its faces carry other numbers";
>   }
> }
>
> // ------------------------------------------------------------- a box no larger than the solid
> // A frustum of a cone whose apex lies far away, as the drafted wall of a moulded part. It is
> // written whole (two round loops) or in two halves, each bounded by two arcs and two straight
> // lines, as many CAD systems write it. `apex` 0: the cone runs up to its apex, with no edge there.
> struct Frustum {
>   Vec3 base;      // the centre of the base
>   Vec3 axis;      // unit, from the base to the top
>   double angle;   // half angle, radians
>   double apex;    // from the apex to the base, mm
>   double height;  // from the base to the top, mm. Negative: the cone ends at its apex
>   bool halves;
>   const char* name;
>
>   double r0() const { return apex * std::tan(angle); }
>   double r1() const { return (apex + height) * std::tan(angle); }
>   bool pointed() const { return height < 0.0; }
>   fg::Frame3 frame(Vec3 o) const {
>     fg::Frame3 f;
>     f.origin = o;
>     f.z = axis;
>     f.x = fg::any_perpendicular(axis);
>     f.x = f.x / fg::norm(f.x);
>     f.y = fg::cross(f.z, f.x);
>     return f;
>   }
>
>   fg::brep::Model model() const {
>     using namespace fg::brep;
>     Model m;
>     const auto index = [](const auto& v) { return static_cast<std::uint32_t>(v.size() - 1); };
>     const auto vertex = [&](Vec3 p) {
>       m.vertices.push_back({p, {}});
>       return index(m.vertices);
>     };
>     const auto circle = [&](const fg::Frame3& f, double r) {
>       Curve c;
>       c.kind = CurveKind::Circle;
>       c.frame = f;
>       c.params[0] = r;
>       m.curves.push_back(c);
>       return index(m.curves);
>     };
>     const auto edge = [&](std::uint32_t curve, std::uint32_t a, std::uint32_t b, double t1) {
>       Edge e;
>       e.curve = curve;
>       e.v0 = a;
>       e.v1 = b;
>       e.t1 = t1;
>       m.edges.push_back(e);
>       return index(m.edges);
>     };
>     const auto line = [&](std::uint32_t a, std::uint32_t b) {
>       const Vec3 from = m.vertices[a].point;
>       const Vec3 way = m.vertices[b].point - from;
>       const double len = fg::norm(way);
>       Curve c;
>       c.kind = CurveKind::Line;
>       c.frame.origin = from;
>       c.frame.x = way / len;
>       c.frame.y = fg::any_perpendicular(c.frame.x);
>       c.frame.y = c.frame.y / fg::norm(c.frame.y);
>       c.frame.z = fg::cross(c.frame.x, c.frame.y);
>       m.curves.push_back(c);
>       return edge(index(m.curves), a, b, len);
>     };
>     const auto face = [&](SurfaceKind kind, const fg::Frame3& f, std::vector<Loop> loops) {
>       Surface s;
>       s.kind = kind;
>       s.frame = f;
>       if (kind == SurfaceKind::Cone) {
>         s.params = {pointed() ? -height * std::tan(angle) : r0(), angle, 0.0, 0.0};
>       }
>       m.surfaces.push_back(s);
>       Face out;
>       out.surface = index(m.surfaces);
>       out.same_sense = true;
>       out.loops = std::move(loops);
>       m.faces.push_back(out);
>     };
>     constexpr double kTurn = 2.0 * 3.141592653589793;
>     const fg::Frame3 f0 = frame(base);
>     fg::Frame3 down = f0;  // the base faces away from the top
>     down.z = -1.0 * axis;
>     down.y = fg::cross(down.z, down.x);
>     if (pointed()) {
>       // The apex is at `base`, the round base `-height` above it, and nothing marks the apex.
>       const fg::Frame3 f1 = frame(base - height * axis);
>       const double r = -height * std::tan(angle);
>       const std::uint32_t c = circle(f1, r);
>       const std::uint32_t v = vertex(fg::to_world(f1, {r, 0.0, 0.0}));
>       const std::uint32_t e = edge(c, v, v, kTurn);
>       face(SurfaceKind::Cone, f1, {Loop{{{e, true}}, kNoIndex}});
>       face(SurfaceKind::Plane, f1, {Loop{{{e, false}}, kNoIndex}});
>     } else {
>       const fg::Frame3 f1 = frame(base + height * axis);
>       const std::uint32_t cb = circle(f0, r0());
>       const std::uint32_t ct = circle(f1, r1());
>       if (!halves) {
>         const std::uint32_t b = vertex(fg::to_world(f0, {r0(), 0.0, 0.0}));
>         const std::uint32_t t = vertex(fg::to_world(f1, {r1(), 0.0, 0.0}));
>         const std::uint32_t eb = edge(cb, b, b, kTurn);
>         const std::uint32_t et = edge(ct, t, t, kTurn);
>         face(SurfaceKind::Cone, f0, {Loop{{{eb, false}}, kNoIndex}, Loop{{{et, true}}, kNoIndex}});
>         face(SurfaceKind::Plane, down, {Loop{{{eb, true}}, kNoIndex}});
>         face(SurfaceKind::Plane, f1, {Loop{{{et, false}}, kNoIndex}});
>       } else {
>         const std::uint32_t b0 = vertex(fg::to_world(f0, {r0(), 0.0, 0.0}));
>         const std::uint32_t b1 = vertex(fg::to_world(f0, {-r0(), 0.0, 0.0}));
>         const std::uint32_t t0 = vertex(fg::to_world(f1, {r1(), 0.0, 0.0}));
>         const std::uint32_t t1 = vertex(fg::to_world(f1, {-r1(), 0.0, 0.0}));
>         const std::uint32_t eb0 = edge(cb, b0, b1, 0.0);
>         const std::uint32_t eb1 = edge(cb, b1, b0, 0.0);
>         const std::uint32_t et0 = edge(ct, t0, t1, 0.0);
>         const std::uint32_t et1 = edge(ct, t1, t0, 0.0);
>         const std::uint32_t el0 = line(b0, t0);
>         const std::uint32_t el1 = line(b1, t1);
>         face(SurfaceKind::Cone, f0,
>              {Loop{{{eb0, false}, {el1, false}, {et0, true}, {el0, true}}, kNoIndex}});
>         face(SurfaceKind::Cone, f0,
>              {Loop{{{eb1, false}, {el0, false}, {et1, true}, {el1, true}}, kNoIndex}});
>         face(SurfaceKind::Plane, down, {Loop{{{eb1, true}, {eb0, true}}, kNoIndex}});
>         face(SurfaceKind::Plane, f1, {Loop{{{et0, false}, {et1, false}}, kNoIndex}});
>       }
>     }
>     Shell shell;
>     for (std::uint32_t i = 0; i < m.faces.size(); ++i) {
>       shell.faces.push_back(i);
>     }
>     shell.closed = true;
>     Solid solid;
>     solid.shells.push_back(shell);
>     m.solids.push_back(solid);
>     return m;
>   }
>
>   // The box of the solid: that of its round ends, and of its apex when it has one.
>   Box3 box() const {
>     const auto round = [&](Vec3 c, double r) {
>       const Vec3 half{r * std::sqrt(std::max(0.0, 1.0 - axis.x * axis.x)),
>                       r * std::sqrt(std::max(0.0, 1.0 - axis.y * axis.y)),
>                       r * std::sqrt(std::max(0.0, 1.0 - axis.z * axis.z))};
>       return Box3{c - half, c + half};
>     };
>     if (pointed()) {
>       return fg::hull(Box3{base, base}, round(base - height * axis, -height * std::tan(angle)));
>     }
>     return fg::hull(round(base, r0()), round(base + height * axis, r1()));
>   }
>
>   // The signed distance, from the trapezoid that the solid turns about its axis.
>   double distance(Vec3 p) const {
>     const Vec3 d = p - base;
>     double h = fg::dot(d, axis);
>     const double rho = fg::norm(d - h * axis);
>     double a0 = r0();
>     double a1 = r1();
>     double top = height;
>     if (pointed()) {
>       a0 = 0.0;
>       a1 = -height * std::tan(angle);
>       top = -height;
>     }
>     const auto segment = [&](double x0, double y0, double x1, double y1) {
>       const double ex = x1 - x0;
>       const double ey = y1 - y0;
>       const double t =
>           std::clamp(((rho - x0) * ex + (h - y0) * ey) / (ex * ex + ey * ey), 0.0, 1.0);
>       return std::hypot(rho - x0 - t * ex, h - y0 - t * ey);
>     };
>     double off = std::min({segment(a0, 0.0, a1, top), segment(a1, top, 0.0, top)});
>     if (a0 > 0.0) {
>       off = std::min(off, segment(0.0, 0.0, a0, 0.0));
>     }
>     const bool inside = h >= 0.0 && h <= top && rho <= a0 + (a1 - a0) * h / top;
>     return inside ? -off : off;
>   }
> };
>
> TEST(FaceSet, TheBoxOfASolidReachesNoFartherThanTheSolid) {
>   const double degree = 3.141592653589793 / 180.0;
>   const Vec3 tilted = Vec3{1.0, -2.0, 2.0} / 3.0;
>   const Frustum cases[] = {
>       {{0.0, 0.0, 0.0}, {0.0, 0.0, 1.0}, degree, 2000.0, 30.0, false, "whole, 1 degree"},
>       {{0.0, 0.0, 0.0}, {0.0, 0.0, 1.0}, degree, 2000.0, 30.0, true, "in halves, 1 degree"},
>       {{5.0, 3.0, -4.0}, tilted, degree, 2000.0, 30.0, false, "whole, tilted"},
>       {{5.0, 3.0, -4.0}, tilted, degree, 2000.0, 30.0, true, "in halves, tilted"},
>       {{-7.0, 2.0, 1.0},
>        {0.0, -1.0, 0.0},
>        0.5 * degree,
>        3000.0,
>        12.0,
>        true,
>        "in halves, 0.5 degree"},
>       {{2.0, 3.0, 7.0}, tilted, 30.0 * degree, 0.0, -20.0, false, "up to its apex"}};
>   for (const Frustum& f : cases) {
>     const fg::brep::Model model = f.model();
>     fg::Diagnostics diagnostics;
>     const std::shared_ptr<const FaceSet> set = FaceSet::build(model, 0, 0.0, diagnostics);
>     ASSERT_EQ(set->info().exact, set->info().faces) << f.name;
>     ASSERT_TRUE(set->info().closed) << f.name;
>     ASSERT_FALSE(set->info().inside_out) << f.name;
>     for (const fg::Diagnostic& d : diagnostics.items()) {
>       ADD_FAILURE() << f.name << ": " << d.code << ": " << d.message;
>     }
>     // What every answer on this solid states besides its own rounding.
>     const Vec3 middle =
>         f.pointed() ? f.base - 0.75 * f.height * f.axis : f.base + 0.5 * f.height * f.axis;
>     const double slack = half_width(set->eval(middle).value);
>     const Box3 want = f.box();
>     const Box3 got = set->info().bounds;
>     const double allowed = 1e-9 + slack;
>     const auto along = [](Vec3 v, int k) { return k == 0 ? v.x : (k == 1 ? v.y : v.z); };
>     double off = 0.0;
>     for (int k = 0; k < 3; ++k) {
>       const double lo[2] = {along(want.lo, k), along(got.lo, k)};
>       const double hi[2] = {along(want.hi, k), along(got.hi, k)};
>       EXPECT_LE(lo[1], lo[0]) << f.name << ": the box must hold the solid, axis " << k;
>       EXPECT_GE(hi[1], hi[0]) << f.name << ": the box must hold the solid, axis " << k;
>       off = std::max({off, std::fabs(lo[1] - lo[0]), std::fabs(hi[1] - hi[0])});
>     }
>     std::cout << "[ measured ] " << f.name << ": the box reaches " << off
>               << " mm beyond the solid, allowed " << allowed << '\n';
>     EXPECT_LE(off, allowed) << f.name;
>     // The answers hold against the closed form, everywhere around the solid and near its surface.
>     std::mt19937_64 rng(kSeed + 41);
>     const Vec3 centre = 0.5 * (want.lo + want.hi);
>     const double size = fg::norm(want.hi - want.lo);
>     const int count = full_tier() ? 20000 : 2000;
>     int failures = 0;
>     for (int i = 0; i < count; ++i) {
>       Vec3 p = centre + random_point(rng, 0.7 * size);
>       if (i % 2 == 1) {
>         p = centre + 0.5 * (p - centre);
>       }
>       const FaceSetSample s = set->eval(p);
>       const double d = f.distance(p);
>       if ((!s.lower_ok || !s.upper_ok || d < s.value.lo() - 1e-9 || d > s.value.hi() + 1e-9) &&
>           ++failures <= 5) {
>         ADD_FAILURE() << f.name << " at (" << p.x << ", " << p.y << ", " << p.z << "): ["
>                       << s.value.lo() << ", " << s.value.hi() << "], the closed form says " << d;
>       }
>     }
>     EXPECT_EQ(failures, 0) << f.name;
>   }
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Frustum]] - `contains` [EXTRACTED]
- [[Loaded]] - `contains` [EXTRACTED]
- [[Memory_6]] - `imports` [EXTRACTED]
- [[Star]] - `contains` [EXTRACTED]
- [[TEST()_31]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[at()_1]] - `contains` [EXTRACTED]
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[brick_kernel.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[expect_honest()]] - `contains` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[half_width()_1]] - `contains` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[loaded()_1]] - `contains` [EXTRACTED]
- [[magnitude()]] - `contains` [EXTRACTED]
- [[map_15]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[refit_edges()]] - `contains` [EXTRACTED]
- [[sha256.h]] - `imports` [EXTRACTED]
- [[string_115]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
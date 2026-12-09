---
source_file: "tests/curve_edges_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# curve_edges_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/curve_edges_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp) · 667 lines

Recent commits:

- 2026-12-06 · `1f6297236` · brep: count crossings with curve edges piece by piece
- 2026-12-06 · `961259f50` · brep: a small torus face with such edges finds its starting points
- 2026-12-06 · `9137e9217` · brep: faces with B-spline, hyperbola or parabola edges are evaluated

Opening comment:

```cpp
// Tests for faces whose edges are B-spline curves, hyperbolas or parabolas (P2 criteria 31, 32
// and 34, docs/specs/P2.md, section 12). The references are those of face_set_test.cpp: the
// Boolean twin of each model, a brute-force search over sampled faces, and a slow in-trim test
// by winding numbers. Two kinds of model are asked: files that are written with such edges, and
// the exact test models with every edge written once more as a B-spline curve.
```

> [!abstract]- Full source (667 lines)
> ```cpp
> // Tests for faces whose edges are B-spline curves, hyperbolas or parabolas (P2 criteria 31, 32
> // and 34, docs/specs/P2.md, section 12). The references are those of face_set_test.cpp: the
> // Boolean twin of each model, a brute-force search over sampled faces, and a slow in-trim test
> // by winding numbers. Two kinds of model are asked: files that are written with such edges, and
> // the exact test models with every edge written once more as a B-spline curve.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <chrono>
> #include <cmath>
> #include <cstdio>
> #include <iostream>
> #include <memory>
> #include <random>
> #include <string>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace {
>
> using fg::Box3;
> using fg::Interval;
> using fg::Vec3;
> using fg::brep::FaceSet;
> using fg::brep::FaceSetInfo;
> using fg::brep::FaceSetSample;
> using fg::brep::SignBy;
> using fg::brep::Tri;
> using namespace fg::test;
>
> constexpr std::uint64_t kSeed = 0x5eed'2d31;
>
> // The exact test models. All five kinds of surface are among them. The last is a small piece of
> // a torus, as a rounded edge has it: public files showed that such a face needs its own test.
> const char* const kRewritten[] = {
>     "box.stp",          "cylinder_seam.stp",      "cylinder_seamless.stp",
>     "sphere_seam.stp",  "sphere_vertex_loop.stp", "torus.stp",
>     "cone_frustum.stp", "cone_apex.stp",          "cone_bare_apex.stp",
>     "cylinder_cut.stp", "cylinder_rounded.stp",   "bracket.stp",
>     "box_void.stp",     "sphere_cap.stp",         "wedge.stp",
>     "torus_piece.stp"};
> // Files written with such edges: a cross hole (two fitted B-spline curves), a cone cut along a
> // hyperbola and along a parabola, a ball whose faces meet in a circle written as a B-spline
> // curve, and that ball with the circle as two edges, one of which passes the place where the
> // closed curve starts.
> const char* const kWritten[] = {"cylinder_cross_hole.stp", "cone_two_cuts.stp", "sphere_bands.stp",
>                                 "sphere_bands_split_at_seam.stp"};
>
> // Writes every line as a B-spline curve of degree 1, and every arc of a circle or an ellipse as
> // a rational one of degree 2, which states the same curve. The edges then run over the new
> // curves' parameters.
> void as_splines(fg::brep::Model& m) {
>   using namespace fg::brep;
>   for (Edge& e : m.edges) {
>     const Curve old = m.curves[e.curve];
>     if (!is_exact(old.kind)) {
>       continue;
>     }
>     BSplineCurve s;
>     double length = 1.0;
>     if (old.kind == CurveKind::Line) {
>       s.degree = 1;
>       s.points = {m.vertices[e.same_sense ? e.v0 : e.v1].point,
>                   m.vertices[e.same_sense ? e.v1 : e.v0].point};
>       s.knots = {0.0, 0.0, 1.0, 1.0};
>     } else {
>       const double a = old.params[0];
>       const double b = old.kind == CurveKind::Circle ? old.params[0] : old.params[1];
>       const double lo = std::min(e.t0, e.t1);
>       const double hi = e.v0 == e.v1 ? lo + 2 * kPi : std::max(e.t0, e.t1);
>       // Arcs of a quarter turn at most.
>       const int n = std::max(1, static_cast<int>(std::ceil((hi - lo) / (0.5 * kPi) - 1e-9)));
>       const double step = (hi - lo) / n;
>       const double w = std::cos(0.5 * step);
>       const auto at = [&](double t, double scale) {
>         return old.frame.origin + (scale * a * std::cos(t)) * old.frame.x +
>                (scale * b * std::sin(t)) * old.frame.y;
>       };
>       s.degree = 2;
>       s.knots = {0.0};
>       for (int k = 0; k < n; ++k) {
>         s.points.push_back(at(lo + k * step, 1.0));
>         s.weights.push_back(1.0);
>         s.points.push_back(at(lo + (k + 0.5) * step, 1.0 / w));
>         s.weights.push_back(w);
>         s.knots.push_back(k);
>         s.knots.push_back(k);
>       }
>       s.points.push_back(e.v0 == e.v1 ? s.points.front() : at(hi, 1.0));
>       s.weights.push_back(1.0);
>       s.knots.insert(s.knots.end(), 3, static_cast<double>(n));
>       length = n;
>     }
>     e.t0 = e.same_sense ? 0.0 : length;
>     e.t1 = e.same_sense ? length : 0.0;
>     Curve c;
>     c.kind = CurveKind::BSpline;
>     c.spline = static_cast<std::uint32_t>(m.splines.size());
>     c.source = old.source;
>     m.splines.push_back(std::move(s));
>     e.curve = static_cast<std::uint32_t>(m.curves.size());
>     m.curves.push_back(c);
>   }
> }
>
> // One model with everything the tests compare it against. Built once.
> struct Case {
>   std::string name;
>   bool rewritten = false;
>   fg::brep::Model model;
>   double tolerance = 0.0;
>   std::shared_ptr<const FaceSet> set;
>   fg::Diagnostics diagnostics;
>   Twin twin;
>   std::shared_ptr<const fg::compile::Program> program;
>   FaceCloud cloud;
>   Box3 box;
> };
>
> std::unique_ptr<Case> make_case(const std::string& file, bool rewrite) {
>   auto c = std::make_unique<Case>();
>   c->name = file + (rewrite ? " as B-spline curves" : "");
>   c->rewritten = rewrite;
>   fg::io::ImportResult result = import_step(file);
>   EXPECT_EQ(result.parts.size(), 1U) << file;
>   if (result.parts.empty()) {
>     return c;
>   }
>   c->model = result.parts[0].model;
>   c->tolerance = result.parts[0].check.solids.at(0).measured_tolerance;
>   if (rewrite) {
>     as_splines(c->model);
>     fg::Diagnostics found;
>     c->tolerance = fg::brep::check(c->model, -1.0, found).solids.at(0).measured_tolerance;
>   }
>   c->set = FaceSet::build(c->model, 0, c->tolerance, c->diagnostics);
>   c->twin = twin_of(file);
>   EXPECT_NE(c->twin.root.v, 0U) << file << " has no twin";
>   c->program = fg::compile::compile(c->twin.g, c->twin.root).program;
>   c->cloud = face_cloud(c->model, 0, c->twin, 36);
>   c->box = c->set->info().bounds;
>   return c;
> }
>
> const std::vector<std::unique_ptr<Case>>& cases() {
>   static std::vector<std::unique_ptr<Case>> all;
>   if (all.empty()) {
>     for (const char* file : kWritten) {
>       all.push_back(make_case(file, false));
>     }
>     for (const char* file : kRewritten) {
>       all.push_back(make_case(file, true));
>     }
>   }
>   return all;
> }
>
> double half_width(const Interval& v) { return 0.5 * (v.hi() - v.lo()); }
>
> std::string at(const Case& c, Vec3 p) {
>   char text[200];
>   std::snprintf(text, sizeof text, " %s at (%.17g, %.17g, %.17g)", c.name.c_str(), p.x, p.y, p.z);
>   return text;
> }
>
> std::uint32_t faces_of(const fg::brep::Model& m) {
>   std::uint32_t faces = 0;
>   for (const fg::brep::Shell& shell : m.solids[0].shells) {
>     faces += static_cast<std::uint32_t>(shell.faces.size());
>   }
>   return faces;
> }
>
> // ------------------------------------------------------------------------- preparation
> TEST(CurveEdges, EveryFaceWithSuchEdgesIsEvaluated) {
>   for (const auto& made : cases()) {
>     const Case& c = *made;
>     ASSERT_NE(c.set, nullptr) << c.name;
>     const FaceSetInfo& info = c.set->info();
>     const std::uint32_t faces = faces_of(c.model);
>     EXPECT_EQ(info.faces, faces) << c.name;
>     EXPECT_EQ(info.exact, faces) << c.name;
>     EXPECT_EQ(info.bound_only, 0U) << c.name;
>     EXPECT_EQ(info.unbounded, 0U) << c.name;
>     EXPECT_TRUE(info.closed) << c.name;
>     EXPECT_FALSE(info.inside_out) << c.name;
>     EXPECT_TRUE(info.bounds.is_finite()) << c.name;
>     for (const fg::Diagnostic& d : c.diagnostics.items()) {
>       ADD_FAILURE() << c.name << ": " << d.code << ": " << d.message;
>     }
>     // A curve written as a B-spline states the same curve to within rounding, and a vertex on
>     // it is found to within a hundredth of a nanometre. The cross hole's two curves are fitted,
>     // and the file says how well.
>     EXPECT_LE(c.tolerance, c.name == "cylinder_cross_hole.stp" ? 1e-4 : 1e-11) << c.name;
>   }
> }
>
> // ----------------------------------------------------------------------------- criterion 31
> TEST(CurveEdges, InTrimAgreesWithTheSlowTestOrCannotTell) {
>   const int n = full_tier() ? 60 : 24;
>   long long asked = 0;
>   long long undecided = 0;
>   for (const auto& made : cases()) {
>     const Case& c = *made;
>     const fg::brep::Model& m = c.model;
>     std::mt19937_64 rng(kSeed + 31);
>     int inside = 0;
>     int outside = 0;
>     int unsure = 0;
>     int skipped = 0;
>     int failures = 0;
>     // The ball of the sphere_bands files is three faces of one sphere, which its twin cannot
>     // tell apart. In the order of the file they lie below the lower circle, between the two,
>     // and above the upper one (tools/gen_step_fixtures.py, sphere_bands_solid).
>     const bool bands = c.name.rfind("sphere_bands", 0) == 0;
>     const auto band_of = [](Vec3 q) { return q.z < 3.0 - 4.0 ? 0U : (q.z < 3.0 + 5.0 ? 1U : 2U); };
>     for (const fg::brep::Shell& shell : m.solids[0].shells) {
>       for (std::size_t place = 0; place < shell.faces.size(); ++place) {
>         const std::uint32_t fi = shell.faces[place];
>         const fg::brep::Face& face = m.faces[fi];
>         const fg::brep::Surface& s = m.surfaces[face.surface];
>         const bool flat = s.kind == fg::brep::SurfaceKind::Plane;
>         const bool round =
>             s.kind == fg::brep::SurfaceKind::Sphere || s.kind == fg::brep::SurfaceKind::Torus;
>         const LoopPoints coarse = face_loops(m, face, 200);
>         const LoopPoints fine = face_loops(m, face, 400);
>         // Where to look: around the face's own loops, and well beyond them.
>         double lo_v = -40.0;
>         double hi_v = 40.0;
>         if (!flat && !round) {
>           lo_v = 1e300;
>           hi_v = -1e300;
>           for (const std::vector<Vec3>& loop : coarse) {
>             for (const Vec3& p : loop) {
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
>           if (!whole && to_boundary(coarse, q) < 0.02) {
>             ++skipped;
>             continue;
>           }
>           const bool want = bands   ? band_of(q) == place
>                             : whole ? true
>                             : round ? on_twin_surface(c.twin, q, fp.normal)
>                                     : winding(s, fine, q) != 0;
>           const Tri got = c.set->in_trim(fi, q);
>           inside += want ? 1 : 0;
>           outside += want ? 0 : 1;
>           if (got == Tri::Maybe) {
>             ++unsure;
>           } else if (got != (want ? Tri::Yes : Tri::No) && ++failures <= 5) {
>             ADD_FAILURE() << "face " << fi << at(c, q) << ": the slow test says "
>                           << (want ? "inside" : "outside") << ", got "
>                           << (got == Tri::Yes ? "inside" : "outside");
>           }
>         }
>       }
>     }
>     EXPECT_EQ(failures, 0) << c.name;
>     EXPECT_GT(inside, 0) << c.name;
>     asked += inside + outside;
>     undecided += unsure;
>     std::cout << "[   info   ] " << c.name << ": " << inside << " inside, " << outside
>               << " outside, of which undecided " << unsure << "; " << skipped
>               << " too close to a boundary for the slow test\n";
>   }
>   std::cout << "[ measured ] " << asked << " points on faces with such edges: no confident wrong "
>             << "answer, " << undecided << " undecided ("
>             << (asked > 0 ? 100.0 * static_cast<double>(undecided) / static_cast<double>(asked)
>                           : 0.0)
>             << "%)\n";
> }
>
> // ----------------------------------------------------------------------------- criterion 32
> TEST(CurveEdges, SideAndDistanceAgreeWithTheTwin) {
>   const int count = full_tier() ? 100000 : 3000;
>   for (const auto& made : cases()) {
>     const Case& c = *made;
>     ASSERT_NE(c.program, nullptr) << c.name;
>     std::mt19937_64 rng(kSeed + 32);
>     const std::vector<Vec3> points = solid_points(c.model, c.cloud, c.box, rng, count);
>     const fg::DistanceClass cls = c.twin.g.classify(c.twin.root);
>     const bool closed_form =
>         cls.inside == fg::DistanceKind::Exact && cls.outside == fg::DistanceKind::Exact;
>     // The twin is the shape the file means. The file's own curves may miss it by what the
>     // check measured, so that much is allowed between the two.
>     const double gap = 4.0 * c.tolerance;
>     int by_features = 0;
>     int by_rays = 0;
>     int on_surface = 0;
>     int certified = 0;
>     int failures = 0;
>     double widest = 0.0;
>     for (const Vec3& p : points) {
>       const FaceSetSample s = c.set->eval(p);
>       const std::string where = at(c, p);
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
>       widest = std::max(widest, half_width(s.value));
>       // The side is the twin's wherever the point is clear of the surface.
>       const double twin = plain_field(c.twin.g, c.twin.root, p);
>       if (std::fabs(twin) > 1e-9 + gap) {
>         if ((s.value.lo() > 0.0 && twin < 0.0) || (s.value.hi() < 0.0 && twin > 0.0)) {
>           fail("wrong sign");
>         }
>       }
>       // The distance is the twin's: in closed form where the twin is one primitive, and
>       // elsewhere wherever the twin's own evaluation certifies it.
>       if (closed_form) {
>         const double slack = 1e-11 * (1.0 + std::fabs(twin)) + gap;
>         if (twin < s.value.lo() - slack || twin > s.value.hi() + slack) {
>           fail("not the closed-form distance " + std::to_string(twin));
>         }
>       } else {
>         const fg::eval::Detail t = fg::eval::evaluate(*c.program, p);
>         if (t.sample.status == fg::eval::Status::Certified) {
>           ++certified;
>           if (t.distance.hi() < s.value.lo() - 1e-11 - gap ||
>               t.distance.lo() > s.value.hi() + 1e-11 + gap) {
>             fail("not the twin's certified distance " + std::to_string(t.sample.value));
>           }
>         }
>       }
>       // Never above the brute-force distance of the model's own faces, and within its sampling.
>       const NearestFace brute = nearest_face(c.cloud, p);
>       const Interval size = fg::abs(s.value);
>       if (size.lo() > brute.distance + 1e-9) {
>         fail("farther than a sampled surface point at " + std::to_string(brute.distance));
>       }
>       if (size.hi() < brute.distance - c.cloud.cover - 1e-9) {
>         fail("nearer than any sampled surface point: " + std::to_string(brute.distance));
>       }
>       // The closest point is on the surface, at the distance reported.
>       const Vec3 q = s.closest.mid();
>       if (std::fabs(plain_field(c.twin.g, c.twin.root, q)) > 1e-7 + gap) {
>         fail("the closest point is off the surface");
>       }
>       if (norm(p - q) > size.hi() + fg::rad(s.closest) + 1e-12 ||
>           norm(p - q) < size.lo() - fg::rad(s.closest) - 1e-12) {
>         fail("the closest point is not at the distance reported");
>       }
>     }
>     EXPECT_EQ(failures, 0) << c.name;
>     // The bound is rounding and twice the gap the check measured. Where a point is that close
>     // to the surface its side is left open, and the band is as wide again.
>     EXPECT_LE(widest, 1e-6 + 4.5 * c.tolerance) << c.name;
>     std::cout << "[   info   ] " << c.name << ": " << points.size()
>               << " points, sign from features " << by_features << ", from rays " << by_rays
>               << ", on the surface " << on_surface << "; twin certified " << certified
>               << "; widest bound " << widest << " mm (gap measured " << c.tolerance << " mm)\n";
>   }
> }
>
> // ----------------------------------------------------------------------------- criterion 34
> struct Refused {
>   std::uint32_t bound_only = 0;
>   std::uint32_t unbounded = 0;
>   int certified = 0;
>   int wrong = 0;
>   std::string said;  // every face-set diagnostic, one after the other
> };
>
> // Prepares the model and asks points all around it. No answer that is given may be wrong.
> Refused ask_refused(const fg::brep::Model& model, const Twin& twin, const std::string& name) {
>   Refused out;
>   fg::brep::Model m = model;
>   fg::Diagnostics found;
>   const double tolerance = fg::brep::check(m, -1.0, found).solids.at(0).measured_tolerance;
>   fg::Diagnostics diagnostics;
>   const std::shared_ptr<const FaceSet> set = FaceSet::build(m, 0, tolerance, diagnostics);
>   out.bound_only = set->info().bound_only;
>   out.unbounded = set->info().unbounded;
>   for (const fg::Diagnostic& d : diagnostics.items()) {
>     out.said += d.code + ": " + d.message + "\n";
>   }
>   // The solid's own box, and when nothing bounds it, the box of its vertices.
>   Box3 box = set->info().bounds;
>   if (!box.is_finite()) {
>     box = Box3{m.vertices.front().point, m.vertices.front().point};
>     for (const fg::brep::Vertex& v : m.vertices) {
>       box = hull(box, Box3{v.point, v.point});
>     }
>   }
>   const Vec3 centre = 0.5 * (box.lo + box.hi);
>   const double reach = norm(box.hi - box.lo) + 5.0;
>   std::mt19937_64 rng(kSeed + 34);
>   for (int i = 0; i < 3000; ++i) {
>     const Vec3 p = centre + Vec3{between(rng, -reach, reach), between(rng, -reach, reach),
>                                  between(rng, -reach, reach)};
>     const FaceSetSample s = set->eval(p);
>     if (!s.lower_ok || !s.upper_ok) {
>       continue;
>     }
>     ++out.certified;
>     const double want = plain_field(twin.g, twin.root, p);
>     const fg::DistanceClass cls = twin.g.classify(twin.root);
>     const bool closed_form =
>         cls.inside == fg::DistanceKind::Exact && cls.outside == fg::DistanceKind::Exact;
>     const bool wrong_side = std::fabs(want) > 1e-9 && ((s.value.lo() > 0.0 && want < 0.0) ||
>                                                        (s.value.hi() < 0.0 && want > 0.0));
>     const bool wrong_size =
>         closed_form && (want < s.value.lo() - 1e-9 || want > s.value.hi() + 1e-9);
>     if ((wrong_side || wrong_size) && ++out.wrong <= 3) {
>       ADD_FAILURE() << name << ": a certified answer is wrong at (" << p.x << ", " << p.y << ", "
>                     << p.z << "): value [" << s.value.lo() << ", " << s.value.hi() << "], twin "
>                     << want;
>     }
>   }
>   return out;
> }
>
> bool has(const std::string& text, const std::string& part) {
>   return text.find(part) != std::string::npos;
> }
>
> // The planes through the middle of a model, along its axes, pass through the joints between the
> // pieces of its curves: the cross hole's fitted curves have joints at y = 3 and y = -3 on the
> // plane z = 0, and an arc written as a B-spline curve has one every quarter turn. A path in such
> // a plane meets a curve exactly at a joint, and both pieces that meet there report it. Found
> // after part 2d (A9): the answer was then certain but up to 2.5 mm wide.
> TEST(CurveEdges, AJointOnAPathsPlaneIsCountedOnce) {
>   const int n = full_tier() ? 120 : 40;
>   for (const auto& made : cases()) {
>     const Case& c = *made;
>     const Box3& b = c.box;
>     const Vec3 mid = 0.5 * (b.lo + b.hi);
>     const Vec3 size = b.hi - b.lo;
>     // A bound well clear of what the file's own gaps allow is a path that could not decide.
>     const double allowed = 4.0 * c.tolerance + 1e-9;
>     int wide = 0;
>     double widest = 0.0;
>     for (int axis = 0; axis < 3; ++axis) {
>       for (int i = 0; i < n; ++i) {
>         for (int j = 0; j < n; ++j) {
>           // A little beyond the box on every side, so the outside is asked too.
>           const double u = -0.6 + 1.2 * (i + 0.5) / n;
>           const double v = -0.6 + 1.2 * (j + 0.5) / n;
>           Vec3 p = mid;
>           if (axis == 0) {
>             p = Vec3{mid.x, mid.y + u * size.y, mid.z + v * size.z};
>           } else if (axis == 1) {
>             p = Vec3{mid.x + u * size.x, mid.y, mid.z + v * size.z};
>           } else {
>             p = Vec3{mid.x + u * size.x, mid.y + v * size.y, mid.z};
>           }
>           const FaceSetSample s = c.set->eval(p);
>           if (!(s.lower_ok && s.upper_ok)) {
>             continue;
>           }
>           const double w = half_width(s.value);
>           widest = std::max(widest, w);
>           if (w > allowed && ++wide <= 3) {
>             ADD_FAILURE() << "a bound of " << w << " mm" << at(c, p);
>           }
>         }
>       }
>     }
>     EXPECT_EQ(wide, 0) << c.name << ", widest " << widest << " mm";
>   }
> }
>
> TEST(CurveEdges, ACurveThatIsRefusedLeavesItsFacesAsBoundsAndSaysWhy) {
>   // The ball whose upper circle is a B-spline curve, written in four ways that cannot be
>   // evaluated. The reader names what is wrong, and the two faces that use the circle are kept
>   // as bounds.
>   struct File {
>     const char* name;
>     const char* code;     // the reader's diagnostic
>     const char* reader;   // words of its message
>     const char* prepare;  // words of the face set's message
>   };
>   const File files[] = {
>       {"sphere_bands_degree_18.stp", "step.unsupported_curve", "degree 18", "of a degree above 16"},
>       {"sphere_bands_negative_weight.stp", "step.invalid_geometry", "", "could not be read"},
>       {"sphere_bands_decreasing_knots.stp", "step.invalid_geometry", "", "could not be read"},
>       {"sphere_bands_no_points.stp", "step.invalid_instance", "", "could not be read"},
>   };
>   for (const File& file : files) {
>     const fg::io::ImportResult result = import_step(file.name);
>     ASSERT_EQ(result.parts.size(), 1U) << file.name;
>     std::string read;
>     for (const fg::Diagnostic& d : result.diagnostics.items()) {
>       if (d.code == file.code) {
>         read += d.message + "\n";
>       }
>     }
>     EXPECT_FALSE(read.empty()) << file.name << ": the reader did not say " << file.code;
>     EXPECT_TRUE(has(read, file.reader)) << file.name << ": " << read;
>     const Refused r = ask_refused(result.parts[0].model, twin_of(file.name), file.name);
>     EXPECT_EQ(r.bound_only, 2U) << file.name;
>     EXPECT_EQ(r.unbounded, 0U) << file.name;
>     EXPECT_TRUE(has(r.said, "face_set.bound_only")) << file.name << ": " << r.said;
>     EXPECT_TRUE(has(r.said, file.prepare)) << file.name << ": " << r.said;
>     EXPECT_EQ(r.wrong, 0) << file.name;
>     std::cout << "[   info   ] " << file.name << ": reader: " << read
>               << "             face set: " << r.bound_only << " faces kept as bounds, "
>               << r.certified << " of 3000 points answered with certainty, none wrongly\n";
>   }
>
>   // The same defects put into a model directly, where no reader stands in front.
>   const fg::io::ImportResult ball = import_step("sphere_bands.stp");
>   ASSERT_EQ(ball.parts.size(), 1U);
>   const Twin ball_twin = twin_of("sphere_bands.stp");
>   ASSERT_EQ(ball.parts[0].model.splines.size(), 1U);
>   {
>     fg::brep::Model m = ball.parts[0].model;
>     m.splines[0].weights[3] = -m.splines[0].weights[3];
>     const Refused r = ask_refused(m, ball_twin, "a negative weight");
>     EXPECT_EQ(r.bound_only, 2U);
>     EXPECT_TRUE(has(r.said, "a weight that is not positive")) << r.said;
>     EXPECT_EQ(r.wrong, 0);
>   }
>   {
>     fg::brep::Model m = ball.parts[0].model;
>     std::swap(m.splines[0].knots[4], m.splines[0].knots[7]);
>     const Refused r = ask_refused(m, ball_twin, "decreasing knots");
>     EXPECT_EQ(r.bound_only, 2U);
>     EXPECT_TRUE(has(r.said, "whose knots decrease")) << r.said;
>     EXPECT_EQ(r.wrong, 0);
>   }
>   {
>     fg::brep::Model m = ball.parts[0].model;
>     for (fg::brep::Curve& c : m.curves) {
>       c.spline = fg::brep::kNoIndex;
>     }
>     const Refused r = ask_refused(m, ball_twin, "a curve without data");
>     EXPECT_EQ(r.bound_only, 2U);
>     EXPECT_TRUE(has(r.said, "could not be read")) << r.said;
>     EXPECT_EQ(r.wrong, 0);
>   }
>
>   // A block with one straight edge written as a curve of degree 17. The curve is sound, so its
>   // control points still bound it: the two faces beside it become bounds, and the rest of the
>   // block goes on answering wherever those two cannot be nearer.
>   const fg::io::ImportResult block = import_step("box.stp");
>   ASSERT_EQ(block.parts.size(), 1U);
>   const Twin block_twin = twin_of("box.stp");
>   {
>     fg::brep::Model m = block.parts[0].model;
>     as_splines(m);
>     fg::brep::BSplineCurve& s = m.splines[m.curves[m.edges[0].curve].spline];
>     const Vec3 a = s.points[0];
>     const Vec3 b = s.points[1];
>     s.degree = 17;
>     s.points.clear();
>     for (int i = 0; i <= 17; ++i) {
>       s.points.push_back(a + (i / 17.0) * (b - a));
>     }
>     s.knots.assign(18, 0.0);
>     s.knots.insert(s.knots.end(), 18, 1.0);
>     const Refused r = ask_refused(m, block_twin, "degree 17 on a block");
>     EXPECT_EQ(r.bound_only, 2U);
>     EXPECT_EQ(r.unbounded, 0U);
>     EXPECT_TRUE(has(r.said, "of a degree above 16")) << r.said;
>     EXPECT_GT(r.certified, 0);
>     EXPECT_EQ(r.wrong, 0);
>     std::cout << "[   info   ] a block with one edge of degree 17: " << r.bound_only
>               << " faces kept as bounds, " << r.certified
>               << " of 3000 points answered with certainty, none wrongly\n";
>   }
>   // With a weight that is not positive the control points bound nothing. A flat face has no
>   // other bound, so the whole block is left unanswered, and the reason is given.
>   {
>     fg::brep::Model m = block.parts[0].model;
>     as_splines(m);
>     fg::brep::BSplineCurve& s = m.splines[m.curves[m.edges[0].curve].spline];
>     s.weights = {1.0, -1.0};
>     const Refused r = ask_refused(m, block_twin, "a negative weight on a block");
>     EXPECT_EQ(r.unbounded, 2U);
>     EXPECT_TRUE(has(r.said, "face_set.unbounded")) << r.said;
>     EXPECT_TRUE(has(r.said, "a weight that is not positive")) << r.said;
>     EXPECT_EQ(r.certified, 0);
>     EXPECT_EQ(r.wrong, 0);
>   }
> }
>
> // --------------------------------------------------------------- reported, without a gate
> // What a query costs on a model whose edges are B-spline curves, against the same model with
> // its lines and circles.
> TEST(CurveEdges, QueryTimeWithSuchEdgesIsReported) {
>   for (const char* file : {"box.stp", "cylinder_cut.stp", "bracket.stp"}) {
>     const fg::io::ImportResult result = import_step(file);
>     ASSERT_EQ(result.parts.size(), 1U) << file;
>     fg::brep::Model plain = result.parts[0].model;
>     fg::brep::Model curved = plain;
>     as_splines(curved);
>     double micros[2] = {0.0, 0.0};
>     std::vector<Vec3> points;
>     int k = 0;
>     for (fg::brep::Model* m : {&plain, &curved}) {
>       fg::Diagnostics found;
>       const double tolerance = fg::brep::check(*m, -1.0, found).solids.at(0).measured_tolerance;
>       fg::Diagnostics diagnostics;
>       const std::shared_ptr<const FaceSet> set = FaceSet::build(*m, 0, tolerance, diagnostics);
>       if (points.empty()) {
>         std::mt19937_64 rng(kSeed + 35);
>         const Box3 box = set->info().bounds;
>         const Vec3 size = box.hi - box.lo;
>         for (int i = 0; i < 20000; ++i) {
>           points.push_back(box.lo + Vec3{size.x * between(rng, -0.2, 1.2),
>                                          size.y * between(rng, -0.2, 1.2),
>                                          size.z * between(rng, -0.2, 1.2)});
>         }
>       }
>       double sum = 0.0;
>       const auto start = std::chrono::steady_clock::now();
>       for (const Vec3& p : points) {
>         sum += set->eval(p).value.lo();
>       }
>       const std::chrono::duration<double, std::micro> took =
>           std::chrono::steady_clock::now() - start;
>       micros[k++] = took.count() / static_cast<double>(points.size());
>       EXPECT_TRUE(std::isfinite(sum)) << file;
>     }
>     std::cout << "[ measured ] " << file << ": " << micros[0]
>               << " microseconds a query with lines and circles, " << micros[1]
>               << " with the same edges as B-spline curves (" << micros[1] / micros[0]
>               << " times)\n";
>   }
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Case_1]] - `contains` [EXTRACTED]
- [[Criterion 31 passes 269,621 points on the faces of 20 models, no confident wrong answer, 0 cannot tell]] - `references` [INFERRED]
- [[Criterion 32 passes 20 models at 100,000 points each; the cross hole's bound is 6.16e-5 mm for a measured gap of 1.54e-5 mm, the cut cone's 1.87e-12 mm]] - `references` [INFERRED]
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Refused_1]] - `contains` [EXTRACTED]
- [[TEST()_23]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[as_splines()]] - `contains` [EXTRACTED]
- [[ask_refused()]] - `contains` [EXTRACTED]
- [[at()_4]] - `contains` [EXTRACTED]
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[cases()_1]] - `contains` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[faces_of()]] - `contains` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[half_width()_1]] - `contains` [EXTRACTED]
- [[has()_2]] - `contains` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[make_case()]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[string_115]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
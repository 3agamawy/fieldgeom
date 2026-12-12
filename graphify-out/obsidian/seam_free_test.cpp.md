---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# seam_free_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/seam_free_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp) · 736 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// docs/specs/STEPS_1_TO_7.md, step #4 (marks 75 to 77): a shape is the set of its points. No
// answer and no fingerprint depends on how the axes of a shape are named, on the angle from which
// a round shape is counted, or on where a file wrote a seam.
//
// A shape is moved in two ways. Put elsewhere: any rigid motion, and the points move with it.
// Turned onto itself: a motion that leaves every point of the shape where it is (a turn about the
// axis of a round shape, a half turn of a box, a slide of a plane along itself), and the points
// stay.
```

> [!abstract]- Full source (736 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // docs/specs/STEPS_1_TO_7.md, step #4 (marks 75 to 77): a shape is the set of its points. No
> // answer and no fingerprint depends on how the axes of a shape are named, on the angle from which
> // a round shape is counted, or on where a file wrote a seam.
> //
> // A shape is moved in two ways. Put elsewhere: any rigid motion, and the points move with it.
> // Turned onto itself: a motion that leaves every point of the shape where it is (a turn about the
> // axis of a round shape, a half turn of a box, a slide of a plane along itself), and the points
> // stay.
> #include <gtest/gtest.h>
>
> #include <cmath>
> #include <cstdio>
> #include <iostream>
> #include <map>
> #include <memory>
> #include <random>
> #include <span>
> #include <string>
> #include <utility>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/brep/fingerprint.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/patch_id.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/fingerprint.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/graph/shape.h"
> #include "fieldgeom/io/source.h"
>
> namespace {
>
> using fg::Frame3;
> using fg::Vec3;
> using Answer = fg::eval::Sample;
> using fg::graph::Graph;
> using fg::graph::Kind;
> using fg::graph::NodeId;
> using fg::graph::Scalar;
> namespace brep = fg::brep;
> using namespace fg::test;
> using ScenePtr = std::shared_ptr<const fg::api::Scene>;
>
> constexpr std::uint64_t kSeed = 0x5eed'0004;
> constexpr double kTurnPi = 3.14159265358979323846;
> // What a caller allows the GPU, in mm.
> constexpr double kAllowed = 1e-3;
> // The test moves a point itself, in float64, before it asks: up to 2,000 mm away a float64 is
> // 2.3e-13 mm from the next one. Eight such steps are allowed for that, and no more.
> constexpr double kMoved = 8 * 0x1.0p-42;
>
> double any(std::mt19937_64& rng) { return static_cast<double>(rng() >> 11) * 0x1.0p-52 - 1.0; }
>
> Frame3 any_place(std::mt19937_64& rng, double far) {
>   Frame3 f;
>   double skew = 0.0;
>   while (!make_frame({far * any(rng), far * any(rng), far * any(rng)},
>                      {any(rng), any(rng), any(rng)}, {any(rng), any(rng), any(rng)}, f, skew)) {
>   }
>   return f;
> }
> // A turn about z, through the origin.
> Frame3 about_z(double angle) {
>   const double c = std::cos(angle);
>   const double s = std::sin(angle);
>   return {{0, 0, 0}, {c, s, 0}, {-s, c, 0}, {0, 0, 1}};
> }
> // A half turn about x (0), y (1) or z (2): exact, every number is 0, 1 or -1.
> Frame3 half_turn(int axis) {
>   const double x = axis == 0 ? 1.0 : -1.0;
>   const double y = axis == 1 ? 1.0 : -1.0;
>   const double z = axis == 2 ? 1.0 : -1.0;
>   return {{0, 0, 0}, {x, 0, 0}, {0, y, 0}, {0, 0, z}};
> }
> // A turn about the line through the origin along the unit vector n, and then a move by `shift`.
> Frame3 about(Vec3 n, double angle, Vec3 shift) {
>   const double c = std::cos(angle);
>   const double s = std::sin(angle);
>   const auto turned = [&](Vec3 v) { return c * v + s * cross(n, v) + ((1.0 - c) * dot(n, v)) * n; };
>   return {shift, turned({1, 0, 0}), turned({0, 1, 0}), turned({0, 0, 1})};
> }
>
> NodeId placed(Graph& g, NodeId n, const Frame3& f) {
>   return g.add(Kind::Transform, {n},
>                {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z, f.y.x, f.y.y, f.y.z, f.z.x,
>                 f.z.y, f.z.z});
> }
> NodeId leaf(Graph& g, Kind kind, const std::vector<double>& sizes, std::string_view name = {}) {
>   const std::vector<Scalar> args(sizes.begin(), sizes.end());
>   return g.add(kind, std::span<const NodeId>{}, std::span<const Scalar>(args), name);
> }
>
> // ------------------------------------------------------------------------------ the primitives
> // The motions that leave a shape where it is.
> enum class Onto : std::uint8_t {
>   AnyTurn,   // a sphere: every turn about its centre
>   AboutZ,    // round about its own z
>   HalfTurn,  // a box: a half turn about one of its own axes. Its faces change places.
>   Along      // a plane: a turn about its normal and a move along itself
> };
> struct Primitive {
>   const char* name;
>   Kind kind;
>   std::vector<double> sizes;
>   double reach;  // points are asked this far from its middle, in mm
>   Onto onto;
> };
> const std::vector<Primitive>& primitives() {
>   static const std::vector<Primitive> all = {
>       {"plane", Kind::Plane, {0.0, 0.6, 0.8, 16.0}, 40.0, Onto::Along},
>       {"sphere", Kind::Sphere, {18.0}, 20.0, Onto::AnyTurn},
>       {"box", Kind::Box, {40.0, 30.0, 12.0}, 40.0, Onto::HalfTurn},
>       {"cylinder", Kind::Cylinder, {14.0, 50.0}, 40.0, Onto::AboutZ},
>       {"capsule", Kind::Capsule, {8.0, 20.0}, 25.0, Onto::AboutZ},
>       {"cone", Kind::Cone, {18.0, 6.0, 16.0}, 25.0, Onto::AboutZ},
>       {"torus", Kind::Torus, {24.0, 6.0}, 30.0, Onto::AboutZ}};
>   return all;
> }
> Frame3 onto_itself(const Primitive& p, std::mt19937_64& rng) {
>   switch (p.onto) {
>     case Onto::AnyTurn:
>       return any_place(rng, 0.0);
>     case Onto::AboutZ:
>       return about_z(kTurnPi * any(rng));
>     case Onto::HalfTurn:
>       return half_turn(static_cast<int>(rng() % 3));
>     case Onto::Along: {
>       const Vec3 along{p.sizes[0], p.sizes[1], p.sizes[2]};
>       const Vec3 n = along / norm(along);
>       const Vec3 a = fg::any_perpendicular(n);
>       const Vec3 b = cross(n, a);
>       return about(n, kTurnPi * any(rng), (100.0 * any(rng)) * a + (100.0 * any(rng)) * b);
>     }
>   }
>   return {};
> }
>
> // Points in and around a shape, every second one next to its surface: 0.001 mm or 0.000001 mm
> // from it, inside or outside.
> std::vector<Vec3> points_at(const fg::compile::Program& program, double reach, std::mt19937_64& rng,
>                             std::size_t count) {
>   std::vector<Vec3> out(count);
>   for (std::size_t i = 0; i < count; ++i) {
>     Vec3 q{reach * any(rng), reach * any(rng), reach * any(rng)};
>     if (i % 2 == 1) {
>       const Answer s = fg::eval::evaluate(program, q).sample;
>       const double off = (i % 4 == 1 ? 1e-3 : 1e-6) * (i % 8 < 4 ? 1.0 : -1.0);
>       q = q - (s.value - off) * s.gradient;
>     }
>     out[i] = q;
>   }
>   return out;
> }
>
> struct Tally {
>   std::size_t points = 0;
>   std::size_t unlike = 0;      // another status, or a value outside the two bounds
>   std::size_t other_side = 0;  // both are sure of the side, and it is not the same
>   std::size_t other_face = 0;  // another face is named: it may be equally near
>   std::size_t not_there = 0;   // and it is not: no point around the nearest one has it
>   std::size_t wide = 0;        // the GPU's bound is wider than was allowed
>   std::size_t left = 0;        // points the GPU left to the processor
>   double widest = 0.0;
>   double apart = 0.0;  // the largest difference between two values
> };
>
> bool same_face(const fg::PatchId& a, const fg::PatchId& b) {
>   return a.role() == b.role() && a.node() == b.node() && a.face() == b.face();
> }
> // `a` is the answer of the shape at home, `b` that of the moved or turned one at the same point
> // of the shape.
> void compare(const Answer& a, const Answer& b, double rounding, Tally& t) {
>   ++t.points;
>   const double room = a.error_bound + b.error_bound + rounding;
>   const double apart = std::fabs(a.value - b.value);
>   t.unlike += a.status == b.status && apart <= room ? 0 : 1;
>   t.other_side +=
>       std::fabs(a.value) > room && std::fabs(b.value) > room && (a.value < 0.0) != (b.value < 0.0)
>           ? 1
>           : 0;
>   if (std::isfinite(a.error_bound)) t.widest = std::max(t.widest, a.error_bound);
>   if (std::isfinite(b.error_bound)) t.widest = std::max(t.widest, b.error_bound);
>   if (std::isfinite(apart)) t.apart = std::max(t.apart, apart);
> }
> // Two faces can be equally near: on an edge, and everywhere outside an edge that sticks out, the
> // nearest point is on both. Then either may be named, and rounding picks. The face that is named
> // has to be there: the shape at home is asked at points within 0.005 mm of the nearest point,
> // and one of them has to give that face. `is_named(point)`: the shape at home names it there.
> template <class IsNamed>
> void same_face_or_as_near(bool same, const Vec3& nearest, IsNamed&& is_named, Tally& t) {
>   if (same) return;
>   ++t.other_face;
>   std::mt19937_64 rng(0x7135 + t.other_face);
>   for (int k = 0; k < 400; ++k) {
>     if (is_named(nearest + 5e-3 * Vec3{any(rng), any(rng), any(rng)})) return;
>   }
>   ++t.not_there;
> }
> void expect_none(const Tally& t, const std::string& name) {
>   EXPECT_GT(t.points, 0U) << name;
>   EXPECT_EQ(t.unlike, 0U) << name;
>   EXPECT_EQ(t.other_side, 0U) << name;
>   EXPECT_EQ(t.not_there, 0U) << name;
>   EXPECT_EQ(t.wide, 0U) << name;
> }
>
> struct Engines {
>   std::shared_ptr<fg::api::Engine> plain = fg::api::Engine::create();
>   std::shared_ptr<fg::api::Engine> card;
>   Engines() {
>     fg::api::EngineConfig with;
>     with.threads = 4;
>     with.gpu = true;
>     card = fg::api::Engine::create(with);
>   }
> };
> ScenePtr loaded(fg::api::Engine& engine, const std::string& name, const Graph& g, NodeId root) {
>   fg::graph::Shape shape;
>   shape.graph = g;
>   shape.root = root;
>   const auto job = engine.load(
>       std::make_unique<fg::io::MemorySource>(name + ".shape.json", fg::graph::to_json(shape)));
>   return job->wait() == fg::api::JobState::Succeeded ? job->scene() : nullptr;
> }
>
> // ----------------------------------------------------------------------------- one design
> // Every kind once, in a design that has no symmetry. Way 0: each shape as it is first written.
> // Way 1: each shape turned onto itself, by an angle of its own. Way 2: each shape written the
> // other way round as well: end for end, a cone with its two diameters changed over, a box turned
> // a quarter with two of its sizes changed over, a plane with a normal twice as long.
> struct Design {
>   Graph g;
>   NodeId root;
> };
> Design design(int way, std::mt19937_64& rng) {
>   Design d;
>   Graph& g = d.g;
>   const auto angle = [&rng] { return kTurnPi * any(rng); };
>   const auto at = [&g](NodeId n, double x, double y, double z) {
>     return g.add(Kind::Transform, {n}, {x, y, z});
>   };
>   // Round about its own z.
>   const auto round = [&](Kind kind, std::vector<double> sizes, std::string_view name = {}) {
>     if (way == 2 && kind == Kind::Cone) std::swap(sizes[0], sizes[1]);
>     const NodeId n = leaf(g, kind, sizes, name);
>     if (way == 0) return n;
>     return placed(g, n, way == 1 ? about_z(angle()) : compose(half_turn(0), about_z(angle())));
>   };
>   const auto box = [&](double x, double y, double z, std::string_view name = {}) {
>     if (way == 0) return leaf(g, Kind::Box, {x, y, z}, name);
>     if (way == 1) {
>       return placed(g, leaf(g, Kind::Box, {x, y, z}, name), half_turn(static_cast<int>(rng() % 3)));
>     }
>     // A quarter turn about z: its own x lies along y, and its own y along -x.
>     return placed(g, leaf(g, Kind::Box, {y, x, z}, name),
>                   Frame3{{0, 0, 0}, {0, 1, 0}, {-1, 0, 0}, {0, 0, 1}});
>   };
>   const auto ball = [&](double size, std::string_view name) {
>     const NodeId n = leaf(g, Kind::Sphere, {size}, name);
>     return way == 0 ? n : placed(g, n, any_place(rng, 0.0));
>   };
>   const auto plane = [&](Vec3 n, double offset, std::string_view name) {
>     if (way == 0) return leaf(g, Kind::Plane, {n.x, n.y, n.z, offset}, name);
>     if (way == 2) return leaf(g, Kind::Plane, {2 * n.x, 2 * n.y, 2 * n.z, 2 * offset}, name);
>     const Vec3 a = fg::any_perpendicular(n);
>     const Vec3 b = cross(n, a);
>     return placed(g, leaf(g, Kind::Plane, {n.x, n.y, n.z, offset}, name),
>                   about(n, angle(), (30.0 * any(rng)) * a + (30.0 * any(rng)) * b));
>   };
>
>   const double c = std::cos(0.4);
>   const double s = std::sin(0.4);
>   const NodeId block = box(40.0, 30.0, 12.0, "block");
>   const NodeId leaning =
>       g.add(Kind::Transform, {round(Kind::Cylinder, {7.0, 50.0}, "leaning hole")},
>             {5.0, 3.0, 1.0, c, 0.0, -s, 0.0, 1.0, 0.0, s, 0.0, c});
>   const NodeId round_box = g.add(Kind::Offset, {box(8.0, 6.0, 10.0)}, {1.5});
>   const NodeId round_rod = g.add(Kind::Offset, {round(Kind::Cylinder, {6.0, 9.0})}, {1.0});
>   const NodeId cone = round(Kind::Cone, {9.0, 3.0, 8.0}, "cone");
>   const NodeId ring = round(Kind::Torus, {12.0, 3.0}, "ring");
>   const NodeId pill = g.add(Kind::Scale, {round(Kind::Capsule, {2.0, 5.0})}, {2.0}, "pill");
>   const NodeId body = g.add(Kind::Union,
>                             {block, at(round_box, -12, 4, 9), at(cone, 8, -6, 10),
>                              at(ring, -4, -6, 6), at(round_rod, 14, 8, 8)},
>                             {});
>   const NodeId cut =
>       g.add(Kind::Difference, {body, leaning, at(ball(9.0, "ball"), 17, -12, 6)}, {});
>   const NodeId below = plane({0.0, 0.6, 0.8}, 16.0, "slanted cut");
>   const NodeId not_pill = g.add(Kind::Complement, {at(pill, -15, -10, 3)}, {});
>   d.root = g.add(Kind::Intersection, {cut, below, not_pill}, {}, "everything");
>   return d;
> }
>
> // ------------------------------------------------------------------------------- STEP seams
> // Sets the parameters of an edge on a circle or an ellipse again from its vertices, as the reader
> // does after reading.
> void refit(const brep::Model& m, brep::Edge& e) {
>   const brep::Curve& c = m.curves[e.curve];
>   e.t0 = brep::parameter_of(c, m.vertices[e.v0].point);
>   e.t1 = brep::parameter_of(c, m.vertices[e.v1].point);
>   if (e.v0 == e.v1) {
>     e.t1 = e.t0 + (e.same_sense ? 2 * kTurnPi : -2 * kTurnPi);
>   } else if (e.same_sense && e.t1 <= e.t0) {
>     e.t1 += 2 * kTurnPi;
>   } else if (!e.same_sense && e.t1 >= e.t0) {
>     e.t1 -= 2 * kTurnPi;
>   }
> }
> Frame3 turned_about_own_z(const Frame3& f, double angle) {
>   const double c = std::cos(angle);
>   const double s = std::sin(angle);
>   return {f.origin, c * f.x + s * f.y, c * f.y - s * f.x, f.z};
> }
> // The solid with the seam of every round face and of every circle elsewhere: each cylinder, cone
> // and torus is counted from another angle about its axis, each sphere from another pole, each
> // circle from another point, and each ellipse from its other end. No point of the solid moves.
> brep::Model seams_elsewhere(brep::Model m, std::mt19937_64& rng, std::size_t& turned) {
>   for (brep::Surface& s : m.surfaces) {
>     if (s.kind == brep::SurfaceKind::Sphere) {
>       Frame3 f = any_place(rng, 0.0);
>       f.origin = s.frame.origin;
>       s.frame = f;
>     } else if (s.kind == brep::SurfaceKind::Cylinder || s.kind == brep::SurfaceKind::Cone ||
>                s.kind == brep::SurfaceKind::Torus) {
>       s.frame = turned_about_own_z(s.frame, kTurnPi * any(rng));
>     } else {
>       continue;
>     }
>     ++turned;
>   }
>   std::vector<bool> refitted(m.curves.size(), false);
>   for (std::size_t i = 0; i < m.curves.size(); ++i) {
>     brep::Curve& c = m.curves[i];
>     if (c.kind == brep::CurveKind::Circle) {
>       c.frame = turned_about_own_z(c.frame, kTurnPi * any(rng));
>     } else if (c.kind == brep::CurveKind::Ellipse) {
>       c.frame = {c.frame.origin, -1.0 * c.frame.x, -1.0 * c.frame.y, c.frame.z};
>     } else {
>       continue;
>     }
>     refitted[i] = true;
>     ++turned;
>   }
>   for (brep::Edge& e : m.edges) {
>     if (e.curve < refitted.size() && refitted[e.curve]) refit(m, e);
>   }
>   return m;
> }
>
> struct Built {
>   brep::Model model;
>   std::shared_ptr<const brep::FaceSet> set;
> };
> Built built(brep::Model m) {
>   Built b;
>   b.model = std::move(m);
>   fg::Diagnostics found;
>   const brep::ModelCheck check = brep::check(b.model, -1.0, found);
>   const double gap = check.solids.empty() ? 0.0 : check.solids[0].measured_tolerance;
>   fg::Diagnostics about;
>   b.set = brep::FaceSet::build(b.model, 0, gap, about);
>   return b;
> }
> std::uint64_t line_of(const brep::Model& m, std::uint32_t face) {
>   return face < m.faces.size() ? m.faces[face].source.entity_id : 0;
> }
> // `a` at p against `b` at q, the same point of the solid. `faces`: the two are one file's solid,
> // and the nearest face is the same line of that file, or one that is as near. `frame`: where b
> // is, when it is not where a is.
> void compare(const Built& a, Vec3 p, const Built& b, Vec3 q, double rounding, bool faces, Tally& t,
>              const Frame3* frame = nullptr) {
>   const brep::FaceSetSample x = a.set->eval(p);
>   const brep::FaceSetSample y = b.set->eval(q);
>   ++t.points;
>   const double room = x.value.rad() + y.value.rad() + rounding;
>   const double apart = std::fabs(x.value.mid() - y.value.mid());
>   const bool whole = x.lower_ok && x.upper_ok && y.lower_ok && y.upper_ok;
>   t.unlike += whole && apart <= room ? 0 : 1;
>   t.other_side += std::fabs(x.value.mid()) > room && std::fabs(y.value.mid()) > room &&
>                           (x.value.mid() < 0.0) != (y.value.mid() < 0.0)
>                       ? 1
>                       : 0;
>   if (faces) {
>     const std::uint64_t named = line_of(b.model, y.face);
>     const Vec3 nearest = q - y.value.mid() * y.gradient;
>     same_face_or_as_near(
>         line_of(a.model, x.face) == named, frame == nullptr ? nearest : to_world(*frame, nearest),
>         [&](const Vec3& at) { return line_of(a.model, a.set->eval(at).face) == named; }, t);
>   }
>   t.widest = std::max({t.widest, x.value.rad(), y.value.rad()});
>   if (std::isfinite(apart)) t.apart = std::max(t.apart, apart);
> }
> Vec3 in_box(const fg::Box3& box, std::mt19937_64& rng) {
>   const Vec3 size = box.hi - box.lo;
>   return 0.5 * (box.lo + box.hi) +
>          Vec3{0.7 * size.x * any(rng), 0.7 * size.y * any(rng), 0.7 * size.z * any(rng)};
> }
>
> const char* const kRound[] = {"cylinder_seam.stp",       "cylinder_seamless.stp",
>                               "cylinder_cut.stp",        "cylinder_rounded.stp",
>                               "cylinder_cross_hole.stp", "cone_frustum.stp",
>                               "cone_apex.stp",           "cone_bare_apex.stp",
>                               "cone_two_cuts.stp",       "sphere_seam.stp",
>                               "sphere_vertex_loop.stp",  "sphere_bands.stp",
>                               "sphere_cap.stp",          "torus.stp",
>                               "torus_piece.stp",         "bracket.stp"};
>
> brep::Model model_of(const std::string& file) {
>   const fg::io::ImportResult r = import_step(file);
>   EXPECT_EQ(r.parts.size(), 1U) << file;
>   return r.parts.empty() ? brep::Model{} : r.parts[0].model;
> }
>
> }  // namespace
>
> // Mark 75, the reference. 200 motions for each primitive: 100 that put it elsewhere, and 100 that
> // turn it onto itself.
> TEST(SeamFree, APrimitiveAnswersTheSameWhereverItIsPut) {
>   for (const Primitive& p : primitives()) {
>     std::mt19937_64 rng(kSeed);
>     Graph home;
>     const NodeId shape = leaf(home, p.kind, p.sizes, p.name);
>     const auto at_home = fg::compile::compile(home, shape).program;
>     ASSERT_NE(at_home, nullptr) << p.name;
>     Tally elsewhere;
>     Tally onto;
>     for (int i = 0; i < 200; ++i) {
>       const bool own = i % 2 == 1;
>       const Frame3 f = own ? onto_itself(p, rng) : any_place(rng, 1000.0);
>       Graph g = home;
>       const auto moved = fg::compile::compile(g, placed(g, shape, f)).program;
>       ASSERT_NE(moved, nullptr) << p.name;
>       for (const Vec3& q : points_at(*at_home, p.reach, rng, 40)) {
>         const Answer a = fg::eval::evaluate(*at_home, q).sample;
>         // The reference names one face for one point of a shape, also where two are equally
>         // near: here another face is a fault, with no tie allowed.
>         if (!own) {
>           const Answer b = fg::eval::evaluate(*moved, to_world(f, q)).sample;
>           compare(a, b, kMoved, elsewhere);
>           elsewhere.not_there += same_face(a.patch, b.patch) ? 0 : 1;
>           continue;
>         }
>         // The shape is where it was, so the answer at the same point is the same. A box that is
>         // turned half round has another face there: the one that the turn brought.
>         const Answer b = fg::eval::evaluate(*moved, q).sample;
>         compare(a, b, kMoved, onto);
>         const Answer brought =
>             p.onto == Onto::HalfTurn ? fg::eval::evaluate(*at_home, to_local(f, q)).sample : a;
>         onto.not_there += same_face(brought.patch, b.patch) ? 0 : 1;
>       }
>     }
>     expect_none(elsewhere, std::string(p.name) + " put elsewhere");
>     expect_none(onto, std::string(p.name) + " turned onto itself");
>     std::printf(
>         "[ measured ] %-9s put elsewhere: %zu points, unlike %zu, other side %zu, other face %zu, "
>         "largest difference %.3g mm. Turned onto itself: %zu points, unlike %zu, other side %zu, "
>         "other face %zu, largest difference %.3g mm. Widest bound %.3g mm\n",
>         p.name, elsewhere.points, elsewhere.unlike, elsewhere.other_side, elsewhere.not_there,
>         elsewhere.apart, onto.points, onto.unlike, onto.other_side, onto.not_there, onto.apart,
>         std::max(elsewhere.widest, onto.widest));
>   }
> }
>
> // Mark 75, the GPU: each primitive put elsewhere twice and turned onto itself twice, against the
> // reference of the primitive at home.
> TEST(SeamFree, TheGpuAnswersTheSameWhereverAPrimitiveIsPut) {
>   Engines e;
>   std::string no_gpu;
>   fg::eval::EvalOptions quick;
>   quick.within_mm = kAllowed;
>   for (const Primitive& p : primitives()) {
>     std::mt19937_64 rng(kSeed + 1);
>     Graph home;
>     const NodeId shape = leaf(home, p.kind, p.sizes, p.name);
>     const auto at_home = fg::compile::compile(home, shape).program;
>     ASSERT_NE(at_home, nullptr) << p.name;
>     Tally t;
>     for (int i = 0; i < 4; ++i) {
>       const bool own = i % 2 == 1;
>       const Frame3 f = own ? onto_itself(p, rng) : any_place(rng, 1000.0);
>       Graph g = home;
>       const NodeId root = placed(g, shape, f);
>       const ScenePtr scene = loaded(*e.plain, p.name, g, root);
>       ASSERT_NE(scene, nullptr) << p.name;
>       const std::vector<Vec3> local = points_at(*at_home, p.reach, rng, 500);
>       std::vector<Vec3> world = local;
>       if (!own) {
>         for (Vec3& q : world) q = to_world(f, q);
>       }
>       const auto job = e.card->evaluate(scene, world, quick);
>       ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded) << p.name;
>       ASSERT_EQ(job->samples().size(), world.size()) << p.name;
>       if (!job->gpu().used) {
>         no_gpu = job->gpu().why;
>         continue;
>       }
>       t.left += job->gpu().left;
>       for (std::size_t k = 0; k < world.size(); ++k) {
>         const Answer a = fg::eval::evaluate(*at_home, local[k]).sample;
>         const Answer& b = job->samples()[k];
>         compare(a, b, kMoved, t);
>         // A box that is turned half round has another face at the same point, so its faces are
>         // not compared there.
>         if (!own || p.onto != Onto::HalfTurn) {
>           const Vec3 nearest = world[k] - b.value * b.gradient;
>           same_face_or_as_near(
>               same_face(a.patch, b.patch), own ? nearest : to_local(f, nearest),
>               [&](const Vec3& at) {
>                 return same_face(fg::eval::evaluate(*at_home, at).sample.patch, b.patch);
>               },
>               t);
>         }
>         // No wider a bound than was allowed, unless the answer is the processor's own.
>         const Answer there = fg::eval::evaluate(*scene->program, world[k]).sample;
>         t.wide += b.error_bound <= kAllowed + 1e-9 || b.value == there.value ? 0 : 1;
>       }
>     }
>     if (t.points == 0) continue;
>     expect_none(t, std::string(p.name) + " on the GPU");
>     std::printf(
>         "[ measured ] %-9s on the GPU: %zu points, unlike %zu, other side %zu, another face "
>         "equally near %zu, a face that is not there %zu, a wider bound than allowed %zu, left to "
>         "the processor %zu, largest difference %.3g mm, widest bound %.3g mm\n",
>         p.name, t.points, t.unlike, t.other_side, t.other_face, t.not_there, t.wide, t.left,
>         t.apart, t.widest);
>   }
>   if (!no_gpu.empty()) GTEST_SKIP() << no_gpu;
> }
>
> // Mark 76. One set of points has one code and one equation, however its shapes are written and
> // wherever it is put.
> TEST(SeamFree, OneDescriptionForOnePointSet) {
>   std::mt19937_64 rng(kSeed + 2);
>   const Design plain = design(0, rng);
>   const fg::graph::Fingerprint home = fingerprint(plain.g, plain.root);
>   EXPECT_TRUE(home.complete) << home.missing;
>   std::size_t writings = 0;
>   std::size_t other_code = 0;
>   std::size_t other_text = 0;
>   std::string first;
>   const auto same = [&](const fg::graph::Fingerprint& here, const fg::graph::Fingerprint& f,
>                         const std::string& what) {
>     ++writings;
>     other_code += f.code == here.code ? 0 : 1;
>     other_text += f.formula == here.formula ? 0 : 1;
>     if (first.empty() && (f.code != here.code || f.formula != here.formula)) {
>       first = what + ":\n" + here.formula + "against\n" + f.formula;
>     }
>   };
>   for (int i = 0; i < 100; ++i) {
>     for (const int way : {1, 2}) {
>       Design d = design(way, rng);
>       same(home, fingerprint(d.g, d.root), "the design, way " + std::to_string(way));
>       const NodeId there = placed(d.g, d.root, any_place(rng, 1000.0));
>       same(home, fingerprint(d.g, there), "the design moved, way " + std::to_string(way));
>     }
>   }
>   // Each primitive alone, where its own symmetry is all there is.
>   for (const Primitive& p : primitives()) {
>     Graph g;
>     const NodeId shape = leaf(g, p.kind, p.sizes, p.name);
>     const fg::graph::Fingerprint alone = fingerprint(g, shape);
>     for (int i = 0; i < 50; ++i) {
>       Graph turned = g;
>       same(alone, fingerprint(turned, placed(turned, shape, onto_itself(p, rng))),
>            std::string(p.name) + " turned onto itself");
>       Graph moved = g;
>       same(alone, fingerprint(moved, placed(moved, shape, any_place(rng, 1000.0))),
>            std::string(p.name) + " put elsewhere");
>     }
>   }
>   EXPECT_EQ(other_code, 0U) << first;
>   EXPECT_EQ(other_text, 0U) << first;
>   std::cout << "[ measured ] " << writings << " writings and places: another code " << other_code
>             << ", another equation " << other_text << "\n";
> }
>
> // Marks 75 and 76 together: the three ways of writing the design give the answers of the first at
> // the same points, on the processor and on the GPU.
> TEST(SeamFree, ADesignAnswersTheSameHoweverItsShapesAreWritten) {
>   Engines e;
>   std::string no_gpu;
>   fg::eval::EvalOptions quick;
>   quick.within_mm = kAllowed;
>   std::mt19937_64 rng(kSeed + 3);
>   const Design plain = design(0, rng);
>   const auto at_home = fg::compile::compile(plain.g, plain.root).program;
>   ASSERT_NE(at_home, nullptr);
>   const ScenePtr first = loaded(*e.plain, "everything", plain.g, plain.root);
>   ASSERT_NE(first, nullptr);
>   Tally reference;
>   Tally gpu;
>   // The engine can be sure of a distance where the reference states a bound only. So the GPU's
>   // answers for another writing are held against the GPU's answers for the first one, and the
>   // reference's against the reference's.
>   std::size_t surer = 0;
>   std::size_t broken = 0;
>   for (int i = 0; i < 10; ++i) {
>     const Design d = design(1 + i % 2, rng);
>     const ScenePtr scene = loaded(*e.plain, "everything", d.g, d.root);
>     ASSERT_NE(scene, nullptr);
>     const std::vector<Vec3> points = points_at(*at_home, 30.0, rng, 1000);
>     const auto before = e.card->evaluate(first, points, quick);
>     const auto job = e.card->evaluate(scene, points, quick);
>     ASSERT_EQ(before->wait(), fg::api::JobState::Succeeded);
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>     ASSERT_EQ(before->samples().size(), points.size());
>     ASSERT_EQ(job->samples().size(), points.size());
>     const bool on_gpu = before->gpu().used && job->gpu().used;
>     if (!on_gpu) no_gpu = job->gpu().used ? before->gpu().why : job->gpu().why;
>     gpu.left += on_gpu ? job->gpu().left : 0;
>     for (std::size_t k = 0; k < points.size(); ++k) {
>       const Answer a = fg::eval::evaluate(*at_home, points[k]).sample;
>       const Answer b = fg::eval::evaluate(*scene->program, points[k]).sample;
>       compare(a, b, kMoved, reference);
>       if (!on_gpu) continue;
>       const Answer& c = job->samples()[k];
>       compare(before->samples()[k], c, kMoved, gpu);
>       // Where the GPU is sure of a distance and the reference states a bound, the bound holds:
>       // the same side, and no nearer than the bound says.
>       if (c.status < b.status) {
>         ++surer;
>         const double room = b.error_bound + c.error_bound + kMoved;
>         broken +=
>             (c.value < 0.0) == (b.value < 0.0) && std::fabs(c.value) + room >= std::fabs(b.value)
>                 ? 0
>                 : 1;
>       }
>       gpu.wide += c.error_bound <= kAllowed + 1e-9 || c.value == b.value ? 0 : 1;
>     }
>   }
>   expect_none(reference, "the reference");
>   std::printf(
>       "[ measured ] the design written in other ways, reference: %zu points, unlike %zu, "
>       "other side %zu, largest difference %.3g mm, widest bound %.3g mm\n",
>       reference.points, reference.unlike, reference.other_side, reference.apart, reference.widest);
>   if (!no_gpu.empty()) GTEST_SKIP() << no_gpu;
>   expect_none(gpu, "the GPU");
>   EXPECT_EQ(broken, 0U) << "a bound of the reference that the GPU's sure distance breaks";
>   std::printf(
>       "[ measured ] the design written in other ways, GPU against the GPU's answers for the "
>       "first writing: %zu points, unlike %zu, other side %zu, a wider bound than allowed %zu, "
>       "left to the processor %zu, sure of a distance where the reference states a bound %zu "
>       "(that bound broken %zu), largest difference %.3g mm, widest bound %.3g mm\n",
>       gpu.points, gpu.unlike, gpu.other_side, gpu.wide, gpu.left, surer, broken, gpu.apart,
>       gpu.widest);
> }
>
> // Mark 77. A solid from a file, with every seam elsewhere and in another frame: the same code, and
> // the same answers at the same points of the solid. The equation of a solid from a file lists the
> // file's own edges, seam edges among them. So it is the same text when the solid is only moved,
> // and it follows the file where a seam is written: that is counted, and it is no fault.
> TEST(SeamFree, WhereAFileWritesItsSeamsDoesNotMatter) {
>   const int trials = full_tier() ? 20 : 5;
>   for (const char* file : kRound) {
>     std::mt19937_64 rng(kSeed + 4);
>     const Built home = built(model_of(file));
>     ASSERT_FALSE(home.model.solids.empty()) << file;
>     const brep::Fingerprint print = fingerprint(home.model, 0);
>     EXPECT_TRUE(print.complete) << file << ": " << print.missing;
>     const fg::Box3 box = home.set->info().bounds;
>     Tally seams;  // the seams elsewhere, the solid where it was
>     Tally moved;  // and in another frame as well
>     std::size_t turned = 0;
>     std::size_t other_code = 0;
>     std::size_t other_text = 0;    // the solid only moved: the equation has to stay
>     std::size_t follows_file = 0;  // the seams elsewhere: the equation lists the file's edges
>     for (int i = 0; i < trials; ++i) {
>       const Frame3 frame = any_place(rng, 1000.0);
>       const brep::Fingerprint only_moved = fingerprint(in_frame(home.model, 0, frame), 0);
>       other_code += only_moved.code == print.code ? 0 : 1;
>       other_text += only_moved.equation == print.equation ? 0 : 1;
>       const Built elsewhere = built(seams_elsewhere(home.model, rng, turned));
>       const brep::Fingerprint there = fingerprint(elsewhere.model, 0);
>       other_code += there.code == print.code ? 0 : 1;
>       follows_file += there.equation == print.equation ? 0 : 1;
>       const Built far = built(in_frame(elsewhere.model, 0, frame));
>       other_code += fingerprint(far.model, 0).code == print.code ? 0 : 1;
>       for (int k = 0; k < 500; ++k) {
>         const Vec3 p = in_box(box, rng);
>         compare(home, p, elsewhere, p, 0.0, true, seams);
>         compare(home, p, far, to_local(frame, p), kMoved, true, moved, &frame);
>       }
>     }
>     EXPECT_GT(turned, 0U) << file;
>     EXPECT_EQ(other_code, 0U) << file;
>     EXPECT_EQ(other_text, 0U) << file;
>     expect_none(seams, std::string(file) + " with its seams elsewhere");
>     expect_none(moved, std::string(file) + " with its seams elsewhere, in another frame");
>     std::printf(
>         "[ measured ] %-24s %zu frames turned; another code %zu; another equation when only "
>         "moved %zu, and with the seams elsewhere %zu of %d; seams elsewhere: %zu points, unlike "
>         "%zu, other side %zu, another face equally near %zu, a face "
>         "that is not there %zu, largest difference %.3g mm; in another frame as well: unlike %zu, "
>         "other side %zu, another face equally near %zu, a face that is not there %zu, largest "
>         "difference %.3g mm; widest bound %.3g mm\n",
>         file, turned, other_code, other_text, follows_file, trials, seams.points, seams.unlike,
>         seams.other_side, seams.other_face, seams.not_there, seams.apart, moved.unlike,
>         moved.other_side, moved.other_face, moved.not_there, moved.apart,
>         std::max(seams.widest, moved.widest));
>   }
> }
>
> // Mark 77, two files for one solid: with a seam edge and without one.
> TEST(SeamFree, TwoFilesForOneSolidGiveTheSameAnswers) {
>   const std::pair<const char*, const char*> pairs[] = {
>       {"cylinder_seam.stp", "cylinder_seamless.stp"},
>       {"sphere_seam.stp", "sphere_vertex_loop.stp"}};
>   for (const auto& [one, other] : pairs) {
>     std::mt19937_64 rng(kSeed + 5);
>     const Built a = built(model_of(one));
>     const Built b = built(model_of(other));
>     ASSERT_FALSE(a.model.solids.empty()) << one;
>     ASSERT_FALSE(b.model.solids.empty()) << other;
>     // One code. The equation is not compared: it lists the edges of each file, and one of the
>     // two files has a seam edge that the other has not.
>     EXPECT_EQ(fingerprint(a.model, 0).code, fingerprint(b.model, 0).code) << one;
>     Tally t;
>     for (int k = 0; k < 4000; ++k) {
>       const Vec3 p = in_box(a.set->info().bounds, rng);
>       compare(a, p, b, p, 0.0, false, t);
>     }
>     expect_none(t, one);
>     std::printf(
>         "[ measured ] %s and %s: %zu points, unlike %zu, other side %zu, largest "
>         "difference %.3g mm, widest bound %.3g mm\n",
>         one, other, t.points, t.unlike, t.other_side, t.apart, t.widest);
>   }
> }
> ```
<!-- context:end -->

## Connections
- [[Answer_10]] - `contains` [EXTRACTED]
- [[Built]] - `contains` [EXTRACTED]
- [[Design_1]] - `contains` [EXTRACTED]
- [[Engines_2]] - `contains` [EXTRACTED]
- [[Fingerprint_3]] - `imports` [EXTRACTED]
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Onto]] - `contains` [EXTRACTED]
- [[Primitive]] - `contains` [EXTRACTED]
- [[ScenePtr_2]] - `contains` [EXTRACTED]
- [[TEST()_27]] - `contains` [EXTRACTED]
- [[Tally]] - `contains` [EXTRACTED]
- [[about()]] - `contains` [EXTRACTED]
- [[about_z()_1]] - `contains` [EXTRACTED]
- [[any()_2]] - `contains` [EXTRACTED]
- [[any_place()_3]] - `contains` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[built()]] - `contains` [EXTRACTED]
- [[check_7]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compare()]] - `contains` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[design()_1]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[expect_none()]] - `contains` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[half_turn()]] - `contains` [EXTRACTED]
- [[in_box()_1]] - `contains` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[leaf()]] - `contains` [EXTRACTED]
- [[line_of()]] - `contains` [EXTRACTED]
- [[loaded()_2]] - `contains` [EXTRACTED]
- [[map_21]] - `imports` [EXTRACTED]
- [[model_of()_1]] - `contains` [EXTRACTED]
- [[onto_itself()]] - `contains` [EXTRACTED]
- [[patch_id.h]] - `imports` [EXTRACTED]
- [[placed()_4]] - `contains` [EXTRACTED]
- [[points_at()]] - `contains` [EXTRACTED]
- [[primitives()]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[refit()]] - `contains` [EXTRACTED]
- [[same_face()]] - `contains` [EXTRACTED]
- [[same_face_or_as_near()]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[seams_elsewhere()]] - `contains` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[turned_about_own_z()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
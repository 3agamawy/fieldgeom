---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# shell_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/shell_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp) · 547 lines

Recent commits:

- 2026-12-08 · `835fad907` · Reader: solids that touch themselves, corners written twice and loops written the wrong way round

Opening comment:

```cpp
// Shells that are read although they break the plain rule "every edge is used twice, once each
// way" (docs/OPEN_QUESTIONS.md, A10): a surface that touches itself along an edge, and a loop that
// is written the wrong way round. The references share nothing with the code under test: the
// distance to a profile in the plane, and the same model before its loop was turned.
```

> [!abstract]- Full source (547 lines)
> ```cpp
> // Shells that are read although they break the plain rule "every edge is used twice, once each
> // way" (docs/OPEN_QUESTIONS.md, A10): a surface that touches itself along an edge, and a loop that
> // is written the wrong way round. The references share nothing with the code under test: the
> // distance to a profile in the plane, and the same model before its loop was turned.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <cstdio>
> #include <functional>
> #include <limits>
> #include <random>
> #include <string>
> #include <utility>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/face_set.h"
>
> namespace {
>
> using namespace fg::test;
> using fg::Vec3;
> using fg::brep::CoEdge;
> using fg::brep::Face;
> using fg::brep::FaceSet;
> using fg::brep::FaceSetSample;
> using fg::brep::Loop;
> using fg::brep::Model;
> using fg::brep::ShellCheck;
> using fg::brep::SurfaceKind;
>
> constexpr std::uint64_t kShellSeed = 0x5eed'a10a;
>
> // ---------------------------------------------------------------------------- solids from profiles
>
> // One side of a profile in the xy plane, from corner to corner, with the solid on its left.
> struct Side {
>   std::uint32_t from = 0;
>   std::uint32_t to = 0;
>   double radius = 0.0;  // 0: straight
>   Vec3 centre{};
>   bool left = true;  // an arc turns left, around the solid, or right, around a hollow
> };
>
> struct Profile {
>   std::vector<Vec3> corners;
>   std::vector<Side> sides;
>   // The pieces of the plane it bounds. Each is a list of closed chains of sides.
>   std::vector<std::vector<std::vector<std::uint32_t>>> regions;
>   std::function<bool(double, double)> inside;
> };
>
> Vec3 along(Vec3 v) { return v / norm(v); }
>
> fg::Frame3 arc_frame(const Profile& profile, const Side& s) {
>   const Vec3 z{0.0, 0.0, s.left ? 1.0 : -1.0};
>   const Vec3 x = along(profile.corners[s.from] - s.centre);
>   return {s.centre, x, cross(z, x), z};
> }
> double sweep_of(const Profile& profile, const Side& s) {
>   if (s.from == s.to) {
>     return 2 * kPi;
>   }
>   const fg::Frame3 f = arc_frame(profile, s);
>   const Vec3 d = profile.corners[s.to] - s.centre;
>   const double angle = std::atan2(dot(d, f.y), dot(d, f.x));
>   return angle > 0.0 ? angle : angle + 2 * kPi;
> }
>
> // The distance from (x, y) to the profile, negative inside.
> double in_plane(const Profile& profile, double x, double y) {
>   const Vec3 p{x, y, 0.0};
>   double best = std::numeric_limits<double>::infinity();
>   for (const Side& s : profile.sides) {
>     const Vec3 a = profile.corners[s.from];
>     const Vec3 b = profile.corners[s.to];
>     best = std::min({best, norm(p - a), norm(p - b)});
>     if (s.radius == 0.0) {
>       const double t = dot(p - a, b - a) / dot(b - a, b - a);
>       if (t > 0.0 && t < 1.0) {
>         best = std::min(best, norm(p - a - t * (b - a)));
>       }
>       continue;
>     }
>     const fg::Frame3 f = arc_frame(profile, s);
>     double angle = std::atan2(dot(p - s.centre, f.y), dot(p - s.centre, f.x));
>     angle += angle < 0.0 ? 2 * kPi : 0.0;
>     if (angle <= sweep_of(profile, s)) {
>       best = std::min(best, std::fabs(norm(p - s.centre) - s.radius));
>     }
>   }
>   return profile.inside(x, y) ? -best : best;
> }
>
> // The distance to the profile drawn out from z0 to z1, negative inside.
> double drawn_out(const Profile& profile, double z0, double z1, Vec3 p) {
>   const double flat = in_plane(profile, p.x, p.y);
>   const double up = std::max(z0 - p.z, p.z - z1);
>   return flat <= 0.0 && up <= 0.0 ? std::max(flat, up)
>                                   : std::hypot(std::max(flat, 0.0), std::max(up, 0.0));
> }
>
> // Adds the faces of a profile drawn out from z0 to z1 to the first shell of `m`. A corner that
> // several sides share gives one upright edge, so a profile that touches itself at a corner gives a
> // solid that touches itself along an edge. Returns the number of the first upright edge.
> std::uint32_t draw_out(Model& m, const Profile& profile, double z0, double z1) {
>   m.solids.resize(1);
>   m.solids[0].shells.resize(1);
>   const auto v = static_cast<std::uint32_t>(m.vertices.size());
>   const auto n = static_cast<std::uint32_t>(profile.corners.size());
>   const auto upright = static_cast<std::uint32_t>(m.edges.size());
>   const auto rim = upright + n;  // the lower edge of side i is rim + 2 i, the upper one follows
>   const auto edge = [&](fg::brep::CurveKind kind, const fg::Frame3& frame, double radius,
>                         std::uint32_t v0, std::uint32_t v1, double t1) {
>     fg::brep::Curve c;
>     c.kind = kind;
>     c.frame = frame;
>     c.params = {radius, 0.0};
>     fg::brep::Edge e;
>     e.curve = static_cast<std::uint32_t>(m.curves.size());
>     e.v0 = v0;
>     e.v1 = v1;
>     e.t1 = t1;
>     m.curves.push_back(c);
>     m.edges.push_back(e);
>   };
>   const auto face = [&](SurfaceKind kind, const fg::Frame3& frame, double radius, bool same,
>                         std::vector<Loop> loops) {
>     fg::brep::Surface s;
>     s.kind = kind;
>     s.frame = frame;
>     s.params = {radius, 0.0, 0.0, 0.0};
>     Face f;
>     f.surface = static_cast<std::uint32_t>(m.surfaces.size());
>     f.same_sense = same;
>     f.loops = std::move(loops);
>     m.solids[0].shells[0].faces.push_back(static_cast<std::uint32_t>(m.faces.size()));
>     m.surfaces.push_back(s);
>     m.faces.push_back(std::move(f));
>   };
>   const Vec3 Z{0.0, 0.0, 1.0};
>   for (const double z : {z0, z1}) {
>     for (const Vec3& c : profile.corners) {
>       fg::brep::Vertex vertex;
>       vertex.point = c + z * Z;
>       m.vertices.push_back(vertex);
>     }
>   }
>   for (std::uint32_t i = 0; i < n; ++i) {
>     edge(fg::brep::CurveKind::Line, {m.vertices[v + i].point, Z, {1, 0, 0}, {0, 1, 0}}, 0.0, v + i,
>          v + i + n, z1 - z0);
>   }
>   for (const Side& s : profile.sides) {
>     for (const std::uint32_t up : {0U, n}) {
>       const Vec3 a = m.vertices[v + s.from + up].point;
>       const Vec3 b = m.vertices[v + s.to + up].point;
>       if (s.radius == 0.0) {
>         const Vec3 x = along(b - a);
>         edge(fg::brep::CurveKind::Line, {a, x, cross(Z, x), Z}, 0.0, v + s.from + up, v + s.to + up,
>              norm(b - a));
>       } else {
>         fg::Frame3 f = arc_frame(profile, s);
>         f.origin.z = a.z;
>         edge(fg::brep::CurveKind::Circle, f, s.radius, v + s.from + up, v + s.to + up,
>              sweep_of(profile, s));
>       }
>     }
>   }
>   for (std::uint32_t i = 0; i < profile.sides.size(); ++i) {
>     const Side& s = profile.sides[i];
>     Loop loop;
>     loop.coedges = {{rim + 2 * i, false},
>                     {upright + s.to, false},
>                     {rim + 2 * i + 1, true},
>                     {upright + s.from, true}};
>     if (s.radius == 0.0) {
>       const Vec3 x = along(profile.corners[s.to] - profile.corners[s.from]);
>       face(SurfaceKind::Plane, {profile.corners[s.from], x, Z, cross(x, Z)}, 0.0, true, {loop});
>     } else {
>       face(SurfaceKind::Cylinder, {s.centre, {1, 0, 0}, {0, 1, 0}, Z}, s.radius, s.left, {loop});
>     }
>   }
>   for (const auto& region : profile.regions) {
>     std::vector<Loop> floor;
>     std::vector<Loop> roof;
>     for (const std::vector<std::uint32_t>& chain : region) {
>       Loop down;
>       Loop up;
>       for (std::size_t i = 0; i < chain.size(); ++i) {
>         up.coedges.push_back({rim + 2 * chain[i] + 1, false});
>         down.coedges.push_back({rim + 2 * chain[chain.size() - 1 - i], true});
>       }
>       floor.push_back(down);
>       roof.push_back(up);
>     }
>     face(SurfaceKind::Plane, {{0, 0, z0}, {0, 1, 0}, {1, 0, 0}, {0, 0, -1}}, 0.0, true, floor);
>     face(SurfaceKind::Plane, {{0, 0, z1}, {1, 0, 0}, {0, 1, 0}, Z}, 0.0, true, roof);
>   }
>   return upright;
> }
>
> bool in_box(double x, double y, double x0, double y0, double x1, double y1) {
>   return x > x0 && x < x1 && y > y0 && y < y1;
> }
> bool in_disc(double x, double y, double cx, double cy, double r) {
>   return std::hypot(x - cx, y - cy) < r;
> }
>
> struct Touching {
>   const char* name;
>   Profile profile;
>   Vec3 at;  // where the profile touches itself
> };
>
> std::vector<Touching> touching() {
>   std::vector<Touching> out;
>   // Two square bars, corner to corner: four flat faces around the edge.
>   out.push_back(
>       {"two square bars",
>        {{{0, 0, 0}, {8, 0, 0}, {8, 6, 0}, {0, 6, 0}, {15, 6, 0}, {15, 13, 0}, {8, 13, 0}},
>         {{0, 1}, {1, 2}, {2, 3}, {3, 0}, {2, 4}, {4, 5}, {5, 6}, {6, 2}},
>         {{{0, 1, 2, 3}}, {{4, 5, 6, 7}}},
>         [](double x, double y) { return in_box(x, y, 0, 0, 8, 6) || in_box(x, y, 8, 6, 15, 13); }},
>        {8, 6, 0}});
>   // A round bar on a slab. The slab's side is cut in two there, and the bar has its seam there.
>   out.push_back(
>       {"a round bar on a slab",
>        {{{0, 0, 0}, {20, 0, 0}, {20, 5, 0}, {9, 5, 0}, {0, 5, 0}},
>         {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}, {3, 3, 4.0, {9, 9, 0}, true}},
>         {{{0, 1, 2, 3, 4}}, {{5}}},
>         [](double x, double y) { return in_box(x, y, 0, 0, 20, 5) || in_disc(x, y, 9, 9, 4); }},
>        {9, 5, 0}});
>   // A slab with a hole that just reaches its side: no wall is left along a line.
>   out.push_back(
>       {"a hole that touches the side",
>        {{{0, 0, 0}, {20, 0, 0}, {20, 12, 0}, {9, 12, 0}, {0, 12, 0}},
>         {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}, {3, 3, 4.0, {9, 8, 0}, false}},
>         {{{0, 1, 2, 3, 4}, {5}}},
>         [](double x, double y) { return in_box(x, y, 0, 0, 20, 12) && !in_disc(x, y, 9, 8, 4); }},
>        {9, 12, 0}});
>   // Two round bars side by side, each with its seam where they touch: two faces, each twice.
>   out.push_back(
>       {"two round bars",
>        {{{0, 0, 0}},
>         {{0, 0, 5.0, {-5, 0, 0}, true}, {0, 0, 3.0, {3, 0, 0}, true}},
>         {{{0}}, {{1}}},
>         [](double x, double y) { return in_disc(x, y, -5, 0, 5) || in_disc(x, y, 3, 0, 3); }},
>        {0, 0, 0}});
>   // Two round bars, each in two halves that meet where they touch: four different round faces.
>   out.push_back(
>       {"two round bars in halves",
>        {{{0, 0, 0}, {-10, 0, 0}, {6, 0, 0}},
>         {{0, 1, 5.0, {-5, 0, 0}, true},
>          {1, 0, 5.0, {-5, 0, 0}, true},
>          {0, 2, 3.0, {3, 0, 0}, true},
>          {2, 0, 3.0, {3, 0, 0}, true}},
>         {{{0, 1}}, {{2, 3}}},
>         [](double x, double y) { return in_disc(x, y, -5, 0, 5) || in_disc(x, y, 3, 0, 3); }},
>        {0, 0, 0}});
>   return out;
> }
>
> // Compares a solid with its exact distance, all around it and at every scale near the line from
> // `a` to `b`, where it touches itself.
> void expect_distance(const char* name, const FaceSet& set, Vec3 a, Vec3 b,
>                      const std::function<double(Vec3)>& distance, std::mt19937_64& rng) {
>   const int count = full_tier() ? 100000 : 4000;
>   const fg::Box3 box = set.info().bounds;
>   const Vec3 size = box.hi - box.lo;
>   int failures = 0;
>   int open = 0;
>   int near_rays = 0;
>   for (int i = 0; i < count; ++i) {
>     Vec3 p{box.lo.x + size.x * between(rng, -0.5, 1.5), box.lo.y + size.y * between(rng, -0.5, 1.5),
>            box.lo.z + size.z * between(rng, -0.5, 1.5)};
>     const bool near = i % 2 == 0;
>     if (near) {
>       const double off = std::pow(10.0, between(rng, -6.0, 0.5));
>       p = a + between(rng, -0.1, 1.1) * (b - a) + off * random_point(rng, 1.0);
>     }
>     const double truth = distance(p);
>     const FaceSetSample s = set.eval(p);
>     const bool contains = s.value.lo() <= truth + 1e-9 && s.value.hi() >= truth - 1e-9;
>     if ((!s.lower_ok || !s.upper_ok || !contains) && ++failures <= 5) {
>       ADD_FAILURE() << name << " at (" << p.x << ", " << p.y << ", " << p.z << "): value ["
>                     << s.value.lo() << ", " << s.value.hi() << "] " << s.lower_ok << s.upper_ok
>                     << ", true " << truth;
>     }
>     const bool certain = s.value.lo() > 0.0 || s.value.hi() < 0.0;
>     open += !certain && std::fabs(truth) > 1e-8 ? 1 : 0;
>     near_rays += near && s.sign_by == fg::brep::SignBy::Rays ? 1 : 0;
>   }
>   EXPECT_EQ(failures, 0) << name;
>   EXPECT_EQ(open, 0) << name;
>   std::printf("[ measured ] %s: %d points, %d without a side, %d of %d near the line by rays\n",
>               name, count, open, near_rays, count / 2);
> }
>
> // ------------------------------------------------------------------ a surface that touches itself
>
> TEST(Shell, ASolidThatTouchesItselfAlongAnEdgeIsRead) {
>   std::mt19937_64 rng(kShellSeed);
>   for (const Touching& t : touching()) {
>     SCOPED_TRACE(t.name);
>     Model m;
>     draw_out(m, t.profile, -2.0, 9.0);
>     fg::Diagnostics found;
>     const fg::brep::ModelCheck checked = fg::brep::check(m, 1e-9, found);
>     const ShellCheck& shell = checked.solids.at(0).shells.at(0);
>     EXPECT_TRUE(shell.closed);
>     EXPECT_TRUE(m.solids[0].shells[0].closed);
>     EXPECT_EQ(shell.shared_edges, 1U);
>     EXPECT_EQ(shell.nonmanifold_edges, 0U);
>     EXPECT_EQ(shell.genus, -1);
>     EXPECT_EQ(found.total(fg::Severity::Error), 0U);
>     EXPECT_EQ(found.count("brep.shared_edge"), 1U);
>     EXPECT_EQ(found.count("brep.euler"), 0U);
>     ASSERT_LE(checked.measured_tolerance, 1e-9);
>     fg::Diagnostics built;
>     const auto set = FaceSet::build(m, 0, checked.measured_tolerance, built);
>     EXPECT_EQ(built.items().size(), 0U);
>     EXPECT_TRUE(set->info().closed);
>     EXPECT_EQ(set->info().exact, set->info().faces);
>     EXPECT_FALSE(set->info().inside_out);
>     expect_distance(
>         t.name, *set, t.at - Vec3{0, 0, 2}, t.at + Vec3{0, 0, 9},
>         [&](Vec3 p) { return drawn_out(t.profile, -2.0, 9.0, p); }, rng);
>   }
> }
>
> // The line where the two touch may end inside a face. That face then has it as a loop of its own,
> // there and back, which bounds nothing.
> TEST(Shell, ASlitInsideAFaceBoundsNothing) {
>   std::mt19937_64 rng(kShellSeed + 1);
>   const Profile slab{{{0, 0, 0}, {20, 0, 0}, {20, 5, 0}, {0, 5, 0}},
>                      {{0, 1}, {1, 2}, {2, 3}, {3, 0}},
>                      {{{0, 1, 2, 3}}},
>                      [](double x, double y) { return in_box(x, y, 0, 0, 20, 5); }};
>   const Profile bar{{{9, 5, 0}, {9, 13, 0}},
>                     {{0, 1, 4.0, {9, 9, 0}, true}, {1, 0, 4.0, {9, 9, 0}, true}},
>                     {{{0, 1}}},
>                     [](double x, double y) { return in_disc(x, y, 9, 9, 4); }};
>   Model m;
>   draw_out(m, slab, 0.0, 20.0);
>   const std::uint32_t line = draw_out(m, bar, 4.0, 13.0);
>   Loop slit;
>   slit.coedges = {{line, false}, {line, true}};
>   m.faces[2].loops.push_back(slit);  // the slab's side at y = 5
>   fg::Diagnostics found;
>   const fg::brep::ModelCheck checked = fg::brep::check(m, 1e-9, found);
>   EXPECT_TRUE(checked.solids.at(0).shells.at(0).closed);
>   EXPECT_EQ(checked.solids.at(0).shells.at(0).shared_edges, 1U);
>   fg::Diagnostics built;
>   const auto set = FaceSet::build(m, 0, checked.measured_tolerance, built);
>   EXPECT_EQ(built.items().size(), 0U);
>   EXPECT_EQ(set->info().exact, set->info().faces);
>   expect_distance(
>       "a slit", *set, {9, 5, 4}, {9, 5, 13},
>       [&](Vec3 p) {
>         const double a = drawn_out(slab, 0.0, 20.0, p);
>         const double b = drawn_out(bar, 4.0, 13.0, p);
>         return std::min(a, b);
>       },
>       rng);
> }
>
> // Where a solid touches itself a file may write one corner twice, as two vertices at one place. The
> // loops then go from the one to the other. It is the same solid.
> TEST(Shell, ACornerWrittenTwiceIsOneCorner) {
>   for (const Touching& t : touching()) {
>     SCOPED_TRACE(t.name);
>     Model right;
>     draw_out(right, t.profile, -2.0, 9.0);
>     Model m = right;
>     // Every second edge that ends at the corner gets a vertex of its own there.
>     const auto corner = static_cast<std::uint32_t>(
>         std::find_if(m.vertices.begin(), m.vertices.end(),
>                      [&](const auto& v) {
>                        return norm(v.point - t.at + Vec3{0, 0, 2}) < 1e-9;
>                      }) -
>         m.vertices.begin());
>     const auto twin = static_cast<std::uint32_t>(m.vertices.size());
>     ASSERT_LT(corner, twin);
>     m.vertices.push_back(fg::brep::Vertex(m.vertices[corner]));
>     int ends = 0;
>     for (fg::brep::Edge& e : m.edges) {
>       for (std::uint32_t* v : {&e.v0, &e.v1}) {
>         if (*v == corner && ends++ % 2 == 1) {
>           *v = twin;
>         }
>       }
>     }
>     ASSERT_GE(ends, 3);
>     fg::Diagnostics quiet;
>     const double tolerance = fg::brep::check(right, 1e-9, quiet).measured_tolerance;
>     fg::Diagnostics found;
>     const fg::brep::ModelCheck checked = fg::brep::check(m, 1e-9, found);
>     EXPECT_TRUE(checked.solids.at(0).shells.at(0).closed);
>     EXPECT_EQ(found.total(fg::Severity::Error), 0U);
>     EXPECT_EQ(found.count("brep.coincident_vertices"), 1U);
>     EXPECT_EQ(FaceSet::build(m, 0, tolerance, quiet)->info().id,
>               FaceSet::build(right, 0, tolerance, quiet)->info().id);
>     // A thousandth of a millimetre apart they are two corners, and the loop has a gap.
>     m = right;
>     m.vertices.push_back(fg::brep::Vertex(m.vertices[corner]));
>     m.vertices[twin].point.x += 1e-3;
>     ends = 0;
>     for (fg::brep::Edge& e : m.edges) {
>       for (std::uint32_t* v : {&e.v0, &e.v1}) {
>         if (*v == corner && ends++ % 2 == 1) {
>           *v = twin;
>         }
>       }
>     }
>     EXPECT_FALSE(fg::brep::check(m, 1e-9, quiet).solids.at(0).shells.at(0).closed);
>   }
> }
>
> // Four uses that do not pair up, or three, are no touching surface: something is wrong there.
> TEST(Shell, AnEdgeWhoseUsesDoNotPairUpIsStillRefused) {
>   const std::vector<Touching> all = touching();
>   Model m;
>   draw_out(m, all[0].profile, -2.0, 9.0);
>   // Turn one of the four faces around the edge: its three other edges now disagree as well.
>   for (CoEdge& ce : m.faces[4].loops[0].coedges) {
>     ce.reversed = !ce.reversed;
>   }
>   std::reverse(m.faces[4].loops[0].coedges.begin(), m.faces[4].loops[0].coedges.end());
>   fg::Diagnostics found;
>   const fg::brep::ModelCheck checked = fg::brep::check(m, 1e-9, found);
>   const ShellCheck& shell = checked.solids.at(0).shells.at(0);
>   EXPECT_FALSE(shell.closed);
>   EXPECT_EQ(shell.shared_edges, 0U);
>   EXPECT_EQ(shell.nonmanifold_edges, 1U);
>   EXPECT_EQ(shell.misoriented_edges, 3U);
>   EXPECT_EQ(shell.turned_loops, 0U);
> }
>
> // ------------------------------------------------------------- a loop written the wrong way round
>
> void turn(Loop& loop) {
>   std::reverse(loop.coedges.begin(), loop.coedges.end());
>   for (CoEdge& ce : loop.coedges) {
>     ce.reversed = !ce.reversed;
>   }
> }
>
> bool same(const Model& a, const Model& b) {
>   for (std::size_t f = 0; f < a.faces.size(); ++f) {
>     for (std::size_t l = 0; l < a.faces[f].loops.size(); ++l) {
>       const std::vector<CoEdge>& x = a.faces[f].loops[l].coedges;
>       const std::vector<CoEdge>& y = b.faces[f].loops[l].coedges;
>       for (std::size_t i = 0; i < x.size(); ++i) {
>         if (x[i].edge != y[i].edge || x[i].reversed != y[i].reversed) {
>           return false;
>         }
>       }
>     }
>   }
>   return true;
> }
>
> // A loop on a ring or a ball bounds two pieces of it, and only its direction says which of them is
> // the face. When every face around it says the other direction, they are believed.
> TEST(Shell, ALoopThatRunsAgainstAllItsNeighboursIsTurned) {
>   int turned = 0;
>   for (const char* file : {"torus_piece.stp", "cylinder_rounded.stp", "sphere_cap.stp"}) {
>     const fg::io::ImportResult read = import_step(file);
>     const Model& right = read.parts.at(0).model;
>     const double tolerance = read.parts[0].check.solids.at(0).measured_tolerance;
>     fg::Diagnostics quiet;
>     const auto expected = FaceSet::build(right, 0, tolerance, quiet);
>     for (std::size_t f = 0; f < right.faces.size(); ++f) {
>       const SurfaceKind kind = right.surfaces[right.faces[f].surface].kind;
>       if (kind != SurfaceKind::Torus && kind != SurfaceKind::Sphere) {
>         continue;
>       }
>       for (std::size_t l = 0; l < right.faces[f].loops.size(); ++l) {
>         SCOPED_TRACE(std::string(file) + ", face " + std::to_string(f) + ", loop " +
>                      std::to_string(l));
>         Model m = right;
>         turn(m.faces[f].loops[l]);
>         ASSERT_FALSE(same(m, right));
>         fg::Diagnostics found;
>         const fg::brep::ModelCheck checked = fg::brep::check(m, -1.0, found);
>         const ShellCheck& shell = checked.solids.at(0).shells.at(0);
>         EXPECT_TRUE(shell.closed);
>         EXPECT_EQ(shell.turned_loops, 1U);
>         EXPECT_EQ(found.count("brep.loop_turned"), 1U);
>         EXPECT_EQ(found.total(fg::Severity::Warning), 1U);
>         EXPECT_EQ(found.total(fg::Severity::Error), 0U);
>         EXPECT_TRUE(same(m, right));
>         fg::Diagnostics built;
>         EXPECT_EQ(FaceSet::build(m, 0, tolerance, built)->info().id, expected->info().id);
>         ++turned;
>       }
>     }
>   }
>   EXPECT_GE(turned, 3);
> }
>
> // On a plane, a cylinder or a cone only one side of a loop is a face. A loop there that disagrees
> // with its neighbours says that something else is wrong, and nothing is changed.
> TEST(Shell, ALoopOnAPlaneOrACylinderIsNeverTurned) {
>   for (const char* file : {"box.stp", "cylinder_seam.stp", "cone_frustum.stp", "torus_piece.stp"}) {
>     const Model right = import_step(file).parts.at(0).model;
>     for (std::size_t f = 0; f < right.faces.size(); ++f) {
>       const SurfaceKind kind = right.surfaces[right.faces[f].surface].kind;
>       if (kind == SurfaceKind::Torus) {
>         continue;
>       }
>       SCOPED_TRACE(std::string(file) + ", face " + std::to_string(f));
>       Model m = right;
>       turn(m.faces[f].loops[0]);
>       const Model before = m;
>       fg::Diagnostics found;
>       const fg::brep::ModelCheck checked = fg::brep::check(m, -1.0, found);
>       const ShellCheck& shell = checked.solids.at(0).shells.at(0);
>       EXPECT_FALSE(shell.closed);
>       EXPECT_EQ(shell.turned_loops, 0U);
>       EXPECT_GE(shell.misoriented_edges, 1U);
>       EXPECT_TRUE(same(m, before));
>     }
>   }
> }
>
> // Where the faces on both sides of the disagreement could be the wrong one, nobody can tell.
> TEST(Shell, ALoopBetweenLoopsThatCouldAllTurnIsLeftAlone) {
>   const Model right = import_step("sphere_bands.stp").parts.at(0).model;
>   ASSERT_GE(right.faces.size(), 2U);
>   for (std::size_t f = 0; f < right.faces.size(); ++f) {
>     Model m = right;
>     for (Loop& loop : m.faces[f].loops) {
>       turn(loop);
>     }
>     const Model before = m;
>     fg::Diagnostics found;
>     const fg::brep::ModelCheck checked = fg::brep::check(m, -1.0, found);
>     EXPECT_FALSE(checked.solids.at(0).shells.at(0).closed);
>     EXPECT_EQ(checked.solids.at(0).shells.at(0).turned_loops, 0U);
>     EXPECT_TRUE(same(m, before));
>   }
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Profile_1]] - `contains` [EXTRACTED]
- [[Side_3]] - `contains` [EXTRACTED]
- [[TEST()_13]] - `contains` [EXTRACTED]
- [[Touching]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[along()_1]] - `contains` [EXTRACTED]
- [[arc_frame()]] - `contains` [EXTRACTED]
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[draw_out()]] - `contains` [EXTRACTED]
- [[drawn_out()]] - `contains` [EXTRACTED]
- [[expect_distance()]] - `contains` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[in_box()]] - `contains` [EXTRACTED]
- [[in_disc()]] - `contains` [EXTRACTED]
- [[in_plane()_1]] - `contains` [EXTRACTED]
- [[limits_2]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[same()_1]] - `contains` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[sweep_of()]] - `contains` [EXTRACTED]
- [[touching()]] - `contains` [EXTRACTED]
- [[turn()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
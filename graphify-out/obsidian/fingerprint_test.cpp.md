---
source_file: "tests/fingerprint_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# fingerprint_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/fingerprint_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp) · 604 lines

Recent commits:

- 2026-12-09 · `22baa4db7` · face set: search every solid for a surface through itself, the old way kept
- 2026-12-09 · `9511bdf3d` · The fingerprint covers freeform faces (viewer fixes, item 6)
- 2026-12-07 · `eefd9f548` · The fingerprint of a part: its field equation and a code

Opening comment:

```cpp
// Tests for the fingerprint of a part (docs/DECISIONS.md, U30). The four marks agreed on
// 2026-12-07:
// 1. moved or turned, a part keeps its fingerprint, 2. a change of 0.001 mm gives another one, and
// so does a mirrored part, 3. the equation gives the distances of the engine within 0.001 mm,
// 4. a part with faces that have no equation is marked as incomplete.
```

> [!abstract]- Full source (604 lines)
> ```cpp
> // Tests for the fingerprint of a part (docs/DECISIONS.md, U30). The four marks agreed on
> // 2026-12-07:
> // 1. moved or turned, a part keeps its fingerprint, 2. a change of 0.001 mm gives another one, and
> // so does a mirrored part, 3. the equation gives the distances of the engine within 0.001 mm,
> // 4. a part with faces that have no equation is marked as incomplete.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <iostream>
> #include <iterator>
> #include <random>
> #include <set>
> #include <string>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/brep/fingerprint.h"
>
> namespace {
>
> using fg::Frame3;
> using fg::Vec3;
> using fg::brep::Fingerprint;
> using fg::brep::fingerprint;
> using fg::brep::Model;
> namespace brep = fg::brep;
> using namespace fg::test;
>
> constexpr std::uint64_t kSeed = 0x5eed'f196;
> constexpr double kChange = 0.001;
>
> const char* const kComplete[] = {"box.stp",
>                                  "box_void.stp",
>                                  "bracket.stp",
>                                  "cone_apex.stp",
>                                  "cone_bare_apex.stp",
>                                  "cone_frustum.stp",
>                                  "cone_two_cuts.stp",
>                                  "cylinder_cross_hole.stp",
>                                  "cylinder_cut.stp",
>                                  "cylinder_rounded.stp",
>                                  "cylinder_seam.stp",
>                                  "cylinder_seamless.stp",
>                                  "sphere_bands.stp",
>                                  "sphere_cap.stp",
>                                  "sphere_seam.stp",
>                                  "sphere_vertex_loop.stp",
>                                  "torus.stp",
>                                  "torus_piece.stp",
>                                  "wedge.stp"};
>
> Model model_of(const std::string& file) {
>   const fg::io::ImportResult r = import_step(file);
>   EXPECT_EQ(r.parts.size(), 1U) << file;
>   return r.parts.empty() ? Model{} : r.parts[0].model;
> }
> std::string code_of(const std::string& file) { return fingerprint(model_of(file), 0).code; }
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
>
> // Mark 1. The code never changes. The text has six digits after the point, and the last of them may
> // change when a number lies right between two.
> TEST(Fingerprint, AMovedOrTurnedPartKeepsIt) {
>   std::mt19937_64 rng(kSeed);
>   std::size_t moves = 0;
>   std::size_t other_text = 0;
>   for (const char* file : kComplete) {
>     const Model m = model_of(file);
>     const Fingerprint here = fingerprint(m, 0);
>     EXPECT_TRUE(here.complete) << file << ": " << here.missing;
>     EXPECT_LT(fg::orthonormality_error(here.frame), 1e-14) << file;
>     for (int i = 0; i < (full_tier() ? 200 : 20); ++i) {
>       const Fingerprint there = fingerprint(in_frame(m, 0, any_place(rng, 1000.0)), 0);
>       EXPECT_EQ(here.code, there.code) << file;
>       other_text += here.equation != there.equation ? 1 : 0;
>       ++moves;
>     }
>   }
>   std::cout << "[ measured ] " << moves << " moves of " << std::size(kComplete)
>             << " parts: the same code. Another last digit in " << other_text << " texts\n";
>   EXPECT_LE(other_text, moves / 100);
> }
>
> // A part that another program moved and saved again: its numbers are rounded. The code holds only
> // while no number lies that close to the middle between two steps, so it is a share and no promise.
> TEST(Fingerprint, ItHoldsForMostPartsWhoseNumbersWereRounded) {
>   for (const double grid : {1e-9, 1e-8, 1e-7, 1e-6, 1e-5}) {
>     std::mt19937_64 rng(kSeed);
>     std::size_t tried = 0;
>     std::size_t same = 0;
>     for (const char* file : kComplete) {
>       const Model m = model_of(file);
>       const std::string code = fingerprint(m, 0).code;
>       for (int i = 0; i < 20; ++i) {
>         Model there = in_frame(m, 0, any_place(rng, 100.0));
>         const auto cut = [grid](Vec3& p) {
>           p = {std::round(p.x / grid) * grid, std::round(p.y / grid) * grid,
>                std::round(p.z / grid) * grid};
>         };
>         for (brep::Vertex& v : there.vertices) cut(v.point);
>         for (brep::Curve& c : there.curves) cut(c.frame.origin);
>         for (brep::Surface& s : there.surfaces) cut(s.frame.origin);
>         same += fingerprint(there, 0).code == code ? 1 : 0;
>         ++tried;
>       }
>     }
>     std::cout << "[ measured ] positions rounded to " << grid << " mm: the same code for " << same
>               << " of " << tried << "\n";
>     if (grid <= 1e-8) {
>       EXPECT_GE(same, tried - tried / 100);
>     }
>   }
> }
>
> // The same part in another unit, in another order or with its seam elsewhere.
> TEST(Fingerprint, TheWayOfWritingDoesNotMatter) {
>   EXPECT_EQ(code_of("box.stp"), code_of("box_metre.stp"));
>   EXPECT_EQ(code_of("cylinder_seam.stp"), code_of("cylinder_seamless.stp"));
>   EXPECT_EQ(code_of("sphere_seam.stp"), code_of("sphere_vertex_loop.stp"));
>   Model m = model_of("bracket.stp");
>   const std::string code = fingerprint(m, 0).code;
>   std::reverse(m.solids[0].shells[0].faces.begin(), m.solids[0].shells[0].faces.end());
>   for (brep::Face& f : m.faces) {
>     std::reverse(f.loops.begin(), f.loops.end());
>     for (brep::Loop& l : f.loops) {
>       if (!l.coedges.empty())
>         std::rotate(l.coedges.begin(), l.coedges.begin() + 1, l.coedges.end());
>     }
>   }
>   EXPECT_EQ(fingerprint(m, 0).code, code);
> }
>
> TEST(Fingerprint, DifferentPartsHaveDifferentOnes) {
>   std::set<std::string> codes;
>   for (const char* file : kComplete) codes.insert(code_of(file));
>   // Three pairs are the same shape written in two ways, and two of them count as one part. The bare
>   // apex of a cone is a third way to write a cone.
>   EXPECT_EQ(codes.size(), std::size(kComplete) - 2 -
>                               (code_of("cone_apex.stp") == code_of("cone_bare_apex.stp") ? 1 : 0));
> }
>
> // Moves everything that lies on one side of a plane: the part gets longer.
> Model stretched(Model m, Vec3 way, double at, double by) {
>   const auto move = [&](Vec3& p) { p = dot(p, way) > at ? p + by * way : p; };
>   for (brep::Vertex& v : m.vertices) move(v.point);
>   for (brep::Curve& c : m.curves) move(c.frame.origin);
>   for (brep::Surface& s : m.surfaces) move(s.frame.origin);
>   for (brep::BSplineCurve& b : m.splines) std::for_each(b.points.begin(), b.points.end(), move);
>   return m;
> }
>
> // Mark 2, as a whole: a dimension of the part is 0.001 mm larger or smaller.
> TEST(Fingerprint, APartThatIsAThousandthLongerHasAnotherOne) {
>   struct Case {
>     const char* file;
>     Vec3 way;
>     double at;  // what lies beyond this moves
>   };
>   const Vec3 x{1, 0, 0};
>   const Vec3 y{0, 1, 0};
>   const Vec3 z{0, 0, 1};
>   // A round part has only its length to stretch: across the axis it would need another radius.
>   const Case cases[] = {{"box.stp", x, 20.0},
>                         {"box.stp", y, 15.0},
>                         {"box.stp", z, 6.0},
>                         {"bracket.stp", x, 35.0},  // the long leg
>                         {"bracket.stp", y, 20.0},  // the width
>                         {"bracket.stp", z, 30.0},  // the short leg
>                         {"bracket.stp", x, 20.0},  // the long leg with its hole
>                         {"wedge.stp", y, 10.0},
>                         {"cylinder_seamless.stp", z, 10.0},
>                         {"cylinder_cut.stp", z, 10.0},
>                         {"cylinder_rounded.stp", z, 14.0},
>                         {"cylinder_cross_hole.stp", z, 9.0},
>                         {"cone_frustum.stp", z, 10.0}};
>   for (const Case& c : cases) {
>     const Model m = model_of(c.file);
>     const std::string code = fingerprint(m, 0).code;
>     for (const double by : {kChange, -kChange}) {
>       EXPECT_NE(fingerprint(stretched(m, c.way, c.at, by), 0).code, code)
>           << c.file << " along (" << c.way.x << c.way.y << c.way.z << ") from " << c.at;
>     }
>   }
> }
>
> // Mark 2, number by number: every radius, every distance, every direction, every corner.
> TEST(Fingerprint, EveryNumberOfThePartCounts) {
>   std::size_t changes = 0;
>   std::size_t missed = 0;
>   std::mt19937_64 rng(kSeed + 1);
>   for (const char* file : kComplete) {
>     const Model m = model_of(file);
>     const std::string code = fingerprint(m, 0).code;
>     const auto expect_other = [&](const Model& changed, const std::string& what) {
>       ++changes;
>       if (fingerprint(changed, 0).code != code) return;
>       if (++missed <= 10) ADD_FAILURE() << file << ": the same code after a change of " << what;
>     };
>     for (std::size_t i = 0; i < m.surfaces.size(); ++i) {
>       const std::string name = "surface " + std::to_string(i);
>       const brep::SurfaceKind kind = m.surfaces[i].kind;
>       Model c = m;
>       // Along the normal of a plane, across an axis, anywhere for a ball.
>       c.surfaces[i].frame.origin =
>           c.surfaces[i].frame.origin +
>           kChange *
>               (kind == brep::SurfaceKind::Plane ? m.surfaces[i].frame.z : m.surfaces[i].frame.x);
>       // The only face of a ball or a ring is the part: it has been moved, not changed.
>       if (m.faces.size() > 1) expect_other(c, name + ", place");
>       if (kind == brep::SurfaceKind::Plane) continue;
>       c = m;
>       c.surfaces[i].params[0] += kChange;
>       expect_other(c, name + ", radius");
>       if (kind != brep::SurfaceKind::Torus) continue;
>       c = m;
>       c.surfaces[i].params[1] += kChange;
>       expect_other(c, name + ", second radius");
>     }
>     for (std::size_t i = 0; i < m.edges.size(); ++i) {
>       const brep::Curve& k = m.curves[m.edges[i].curve];
>       int uses = 0;  // by one face: a seam
>       for (const brep::Face& f : m.faces) {
>         int here = 0;
>         for (const brep::Loop& l : f.loops) {
>           for (const brep::CoEdge& e : l.coedges) here += e.edge == i ? 1 : 0;
>         }
>         uses = std::max(uses, here);
>       }
>       if (uses != 1) continue;
>       const std::string name = "edge " + std::to_string(i);
>       if (m.edges[i].v0 != m.edges[i].v1) {
>         for (const std::uint32_t v : {m.edges[i].v0, m.edges[i].v1}) {
>           Model c = m;
>           Vec3 way{any(rng), any(rng), any(rng)};
>           way = way / norm(way);
>           c.vertices[v].point = c.vertices[v].point + kChange * way;
>           expect_other(c, name + ", corner");
>         }
>       }
>       if (k.kind == brep::CurveKind::Circle || k.kind == brep::CurveKind::Ellipse) {
>         Model c = m;
>         c.curves[m.edges[i].curve].params[0] += kChange;
>         expect_other(c, name + ", radius");
>       }
>       if (k.kind == brep::CurveKind::BSpline) {
>         Model c = m;
>         std::vector<Vec3>& points = c.splines[k.spline].points;
>         points[points.size() / 2].x += kChange;
>         expect_other(c, name + ", spline");
>       }
>     }
>   }
>   std::cout << "[ measured ] " << changes << " changes of 0.001 mm, " << missed << " missed\n";
> }
>
> // A mirrored solid, still with its material inside.
> Model mirrored(Model m) {
>   const auto flip = [](Vec3& v) { v.x = -v.x; };
>   const auto flip_frame =
>       [&](Frame3& f) {  // y is turned round as well: the frame stays right-handed
>         flip(f.origin);
>         flip(f.x);
>         flip(f.z);
>         f.y = cross(f.z, f.x);
>       };
>   for (brep::Vertex& v : m.vertices) flip(v.point);
>   for (brep::Surface& s : m.surfaces) flip_frame(s.frame);
>   for (brep::Curve& c : m.curves) {
>     if (c.kind == brep::CurveKind::Line) {
>       flip_frame(c.frame);
>       continue;
>     }
>     // The curve has to run through the mirrored points at the same parameters.
>     flip(c.frame.origin);
>     flip(c.frame.x);
>     flip(c.frame.y);
>     c.frame.z = cross(c.frame.x, c.frame.y);
>   }
>   for (brep::BSplineCurve& b : m.splines) std::for_each(b.points.begin(), b.points.end(), flip);
>   // A loop has the face on its left again when it runs the other way.
>   for (brep::Face& f : m.faces) {
>     for (brep::Loop& l : f.loops) {
>       std::reverse(l.coedges.begin(), l.coedges.end());
>       for (brep::CoEdge& c : l.coedges) c.reversed = !c.reversed;
>     }
>   }
>   return m;
> }
>
> TEST(Fingerprint, AMirroredPartHasAnotherOneUnlessItIsTheSamePart) {
>   // These have a plane of symmetry: mirrored, they are the same part turned round.
>   for (const char* file :
>        {"box.stp", "box_void.stp", "bracket.stp", "cylinder_cut.stp", "cylinder_rounded.stp",
>         "cylinder_cross_hole.stp", "cone_frustum.stp", "torus.stp", "wedge.stp"}) {
>     const Model m = model_of(file);
>     Model other = mirrored(m);
>     fg::Diagnostics found;
>     const brep::ModelCheck check = brep::check(other, -1.0, found);
>     EXPECT_FALSE(found.has_errors()) << file;
>     EXPECT_LT(check.measured_tolerance, 1e-3) << file;
>     EXPECT_EQ(fingerprint(other, 0).code, fingerprint(m, 0).code) << file;
>   }
>   // With one hole of the bracket off the middle there is a left one and a right one.
>   Model left = model_of("bracket.stp");
>   const std::string straight = fingerprint(left, 0).code;
>   const Vec3 hole{26.0, 12.0, 0.0};
>   const auto on_hole = [&](Vec3 p) { return std::hypot(p.x - hole.x, p.y - hole.y) < 4.1; };
>   for (brep::Vertex& v : left.vertices) v.point.y += on_hole(v.point) ? 2.0 : 0.0;
>   for (brep::Curve& c : left.curves) c.frame.origin.y += on_hole(c.frame.origin) ? 2.0 : 0.0;
>   for (brep::Surface& s : left.surfaces) {
>     const bool round = s.kind == brep::SurfaceKind::Cylinder;
>     s.frame.origin.y += round && on_hole(s.frame.origin) ? 2.0 : 0.0;
>   }
>   const std::string one = fingerprint(left, 0).code;
>   EXPECT_NE(one, straight);
>   EXPECT_NE(fingerprint(mirrored(left), 0).code, one);
>   EXPECT_EQ(fingerprint(mirrored(mirrored(left)), 0).code, one);
> }
>
> // Mark 3. Nothing but the text goes into the second solid.
> TEST(Fingerprint, TheEquationGivesTheDistancesOfTheEngine) {
>   std::size_t points = 0;
>   double worst = 0.0;
>   for (const char* file : kComplete) {
>     const fg::io::ImportResult r = import_step(file);
>     const Model& m = r.parts[0].model;
>     fg::Diagnostics found;
>     const auto engine =
>         brep::FaceSet::build(m, 0, r.parts[0].check.solids[0].measured_tolerance, found);
>     const Fingerprint print = fingerprint(m, 0);
>     Model read;
>     std::string why;
>     ASSERT_TRUE(read_equation(print.equation, read, why)) << file << ": " << why;
>     fg::Diagnostics about;
>     const brep::ModelCheck check = brep::check(read, -1.0, about);
>     EXPECT_FALSE(about.has_errors()) << file;
>     // The equation holds places to 1e-6 mm and directions to 1e-9. Where two faces of a part
>     // fold onto each other exactly (wedge.stp), that rounding makes them pass through each other
>     // by up to that much, and the overlap check on every solid (plans/P6.md, item 4) finds it:
>     // the equation of the wedge is then read as one body, the part from the file is not. So the
>     // distances are compared with the check as it was when this mark was set, freeform solids
>     // only, and what the check on every solid says is held apart below.
>     brep::FaceSetOptions before;
>     before.overlap = brep::OverlapCheck::Freeform;
>     const auto equation =
>         brep::FaceSet::build(read, 0, check.solids[0].measured_tolerance, about, before);
>     fg::Diagnostics all;
>     const bool crossing =
>         brep::FaceSet::build(read, 0, check.solids[0].measured_tolerance, all)->info().crossing;
>     EXPECT_EQ(crossing, std::string(file) == "wedge.stp") << file;
>     EXPECT_FALSE(engine->info().crossing) << file;
>     // Read back and written again it is the same part.
>     EXPECT_EQ(fingerprint(read, 0).code, print.code) << file;
>     const fg::Box3 box = engine->info().bounds;
>     const Vec3 size = box.hi - box.lo;
>     std::mt19937_64 rng(kSeed + 2);
>     for (int i = 0; i < (full_tier() ? 20000 : 1000); ++i) {
>       const Vec3 p =
>           0.5 * (box.lo + box.hi) +
>           Vec3{0.8 * size.x * any(rng), 0.8 * size.y * any(rng), 0.8 * size.z * any(rng)};
>       const brep::FaceSetSample a = engine->eval(p);
>       const brep::FaceSetSample b = equation->eval(to_local(print.frame, p));
>       ASSERT_TRUE(a.lower_ok && a.upper_ok && b.lower_ok && b.upper_ok) << file;
>       worst = std::max(worst, std::fabs(a.value.mid() - b.value.mid()));
>       ++points;
>     }
>     EXPECT_LE(worst, 1e-3) << file;
>   }
>   std::cout << "[ measured ] the equation against the engine at " << points
>             << " points: largest difference " << worst << " mm\n";
> }
>
> // Mark 4. A B-spline curve without its points, one with a negative weight, a face that is not
> // there.
> TEST(Fingerprint, APartThatIsNotAllThereSaysSo) {
>   for (const char* file :
>        {"sphere_bands_no_points.stp", "sphere_bands_negative_weight.stp", "box_missing_face.stp"}) {
>     const Model m = model_of(file);
>     const Fingerprint print = fingerprint(m, 0);
>     EXPECT_FALSE(print.complete) << file;
>     EXPECT_FALSE(print.missing.empty()) << file;
>     EXPECT_TRUE(print.code.starts_with("FG1-PART-")) << file;
>     EXPECT_NE(print.equation.find("status INCOMPLETE: "), std::string::npos) << file;
>     Model read;
>     std::string why;
>     EXPECT_FALSE(read_equation(print.equation, read, why)) << file;
>     std::mt19937_64 rng(kSeed + 3);
>     EXPECT_EQ(fingerprint(in_frame(m, 0, any_place(rng, 100.0)), 0).code, print.code) << file;
>   }
> }
>
> // plans/VIEWER_FIXES.md, item 6: freeform faces are in the equation and in the code. A B-spline
> // surface, the same with B-spline edges, and a surface of revolution.
> const char* const kFreeform[] = {"box_bspline.stp", "bracket_bspline.stp", "cylinder_swept.stp"};
>
> TEST(Fingerprint, APartWithFreeformFacesHasAFullOneThatMovesWithIt) {
>   std::mt19937_64 rng(kSeed + 5);
>   for (const char* file : kFreeform) {
>     const Model m = model_of(file);
>     const Fingerprint here = fingerprint(m, 0);
>     EXPECT_TRUE(here.complete) << file << ": " << here.missing;
>     EXPECT_TRUE(here.code.starts_with("FG1-") && !here.code.starts_with("FG1-PART-"))
>         << file << ": " << here.code;
>     EXPECT_NE(here.equation.find("status complete\n"), std::string::npos) << file;
>     for (int i = 0; i < 20; ++i) {
>       EXPECT_EQ(fingerprint(in_frame(m, 0, any_place(rng, 1000.0)), 0).code, here.code) << file;
>     }
>   }
> }
>
> // One control point of a freeform surface or of the curve it sweeps, 0.001 mm away.
> TEST(Fingerprint, EveryControlPointOfAFreeformFaceCounts) {
>   std::size_t changes = 0;
>   std::size_t missed = 0;
>   std::mt19937_64 rng(kSeed + 6);
>   const auto moved = [&](std::vector<Vec3>& points, std::size_t k) {
>     Vec3 way{any(rng), any(rng), any(rng)};
>     points[k] = points[k] + (kChange / norm(way)) * way;
>   };
>   for (const char* file : kFreeform) {
>     const Model m = model_of(file);
>     for (std::uint32_t solid = 0; solid < m.solids.size(); ++solid) {
>       const std::string code = fingerprint(m, solid).code;
>       const auto expect_other = [&](const Model& changed, const std::string& what) {
>         ++changes;
>         if (fingerprint(changed, solid).code != code) return;
>         if (++missed <= 10) ADD_FAILURE() << file << ": the same code after a change of " << what;
>       };
>       std::set<std::uint32_t> mine;
>       for (const brep::Shell& shell : m.solids[solid].shells) {
>         for (const std::uint32_t f : shell.faces) mine.insert(m.faces[f].surface);
>       }
>       for (const std::uint32_t i : mine) {
>         const brep::Surface& s = m.surfaces[i];
>         const std::string name = "surface " + std::to_string(i) + ", point ";
>         if (s.kind == brep::SurfaceKind::BSpline) {
>           for (std::size_t k = 0; k < m.spline_surfaces[s.spline].points.size(); ++k) {
>             Model c = m;
>             moved(c.spline_surfaces[s.spline].points, k);
>             expect_other(c, name + std::to_string(k));
>           }
>         } else if (s.kind == brep::SurfaceKind::Revolution ||
>                    s.kind == brep::SurfaceKind::Extrusion) {
>           const brep::Curve& k = m.curves[s.curve];
>           if (k.kind == brep::CurveKind::BSpline) {
>             for (std::size_t j = 0; j < m.splines[k.spline].points.size(); ++j) {
>               Model c = m;
>               moved(c.splines[k.spline].points, j);
>               expect_other(c, name + std::to_string(j) + " of its curve");
>             }
>           } else {
>             // Away from the axis of a revolution, across the way of an extrusion.
>             Vec3 way = s.kind == brep::SurfaceKind::Revolution ? k.frame.origin - s.frame.origin
>                        : k.kind == brep::CurveKind::Line       ? cross(s.frame.z, k.frame.x)
>                                                                : k.frame.x;
>             way = way - dot(way, s.frame.z) * s.frame.z;
>             if (!(norm(way) > 1e-9)) continue;
>             Model c = m;
>             c.curves[s.curve].frame.origin = k.frame.origin + (kChange / norm(way)) * way;
>             expect_other(c, "surface " + std::to_string(i) + ", the place of its curve");
>           }
>         }
>       }
>     }
>   }
>   std::cout << "[ measured ] " << changes << " control points moved by 0.001 mm, " << missed
>             << " missed\n";
>   EXPECT_GT(changes, 0U);
> }
>
> // Where round its axis the curve of a revolution lies, and where along its way the curve of an
> // extrusion lies, says nothing about the shape.
> TEST(Fingerprint, WhereASweptCurveIsWrittenDoesNotMatter) {
>   const Model m = model_of("cylinder_swept.stp");
>   std::size_t tried = 0;
>   for (std::uint32_t solid = 0; solid < m.solids.size(); ++solid) {
>     const std::string code = fingerprint(m, solid).code;
>     Model c = m;
>     for (const brep::Shell& shell : m.solids[solid].shells) {
>       for (const std::uint32_t f : shell.faces) {
>         const brep::Surface& s = m.surfaces[m.faces[f].surface];
>         brep::Curve& k = c.curves[s.curve];
>         if (s.kind == brep::SurfaceKind::Revolution) {
>           // 37 degrees round z, which is the axis here.
>           const double a = 37.0 * 3.14159265358979323846 / 180.0;
>           const auto turn = [&](Vec3 v) {
>             return Vec3{std::cos(a) * v.x - std::sin(a) * v.y,
>                         std::sin(a) * v.x + std::cos(a) * v.y, v.z};
>           };
>           ASSERT_LT(norm(cross(s.frame.z, Vec3{0, 0, 1})), 1e-12);
>           ASSERT_LT(norm(cross(s.frame.origin, Vec3{0, 0, 1})), 1e-12);
>           k.frame = Frame3{turn(k.frame.origin), turn(k.frame.x), turn(k.frame.y), turn(k.frame.z)};
>           ++tried;
>         } else if (s.kind == brep::SurfaceKind::Extrusion) {
>           k.frame.origin = k.frame.origin + 3.0 * s.frame.z;
>           ++tried;
>         }
>       }
>     }
>     EXPECT_EQ(fingerprint(c, solid).code, code) << "solid " << solid;
>   }
>   EXPECT_EQ(tried, 2U);
> }
>
> // Mark 3 for freeform faces. The text gives every place to 0.000001 mm, so the solid it describes
> // lies that close to the engine's: the two answers, each with its stated bound and that much more,
> // must overlap.
> TEST(Fingerprint, TheEquationOfAFreeformPartGivesTheDistancesOfTheEngine) {
>   constexpr double kText = 1e-6;
>   std::size_t points = 0;
>   std::size_t same_code = 0;
>   double worst = 0.0;
>   double widest = 0.0;
>   for (const char* file : kFreeform) {
>     const fg::io::ImportResult r = import_step(file);
>     const Model& m = r.parts[0].model;
>     fg::Diagnostics found;
>     const auto engine =
>         brep::FaceSet::build(m, 0, r.parts[0].check.solids[0].measured_tolerance, found);
>     const Fingerprint print = fingerprint(m, 0);
>     Model read;
>     std::string why;
>     ASSERT_TRUE(read_equation(print.equation, read, why)) << file << ": " << why;
>     fg::Diagnostics about;
>     const brep::ModelCheck check = brep::check(read, -1.0, about);
>     EXPECT_FALSE(about.has_errors()) << file;
>     const auto equation = brep::FaceSet::build(read, 0, check.solids[0].measured_tolerance, about);
>     same_code += fingerprint(read, 0).code == print.code ? 1 : 0;
>     const fg::Box3 box = engine->info().bounds;
>     const Vec3 size = box.hi - box.lo;
>     std::mt19937_64 rng(kSeed + 7);
>     for (int i = 0; i < 1000; ++i) {
>       const Vec3 p =
>           0.5 * (box.lo + box.hi) +
>           Vec3{0.8 * size.x * any(rng), 0.8 * size.y * any(rng), 0.8 * size.z * any(rng)};
>       const brep::FaceSetSample a = engine->eval(p);
>       const brep::FaceSetSample b = equation->eval(to_local(print.frame, p));
>       ASSERT_TRUE(a.lower_ok && a.upper_ok && b.lower_ok && b.upper_ok) << file;
>       EXPECT_LE(a.value.lo(), b.value.hi() + kText) << file;
>       EXPECT_LE(b.value.lo() - kText, a.value.hi()) << file;
>       worst = std::max(worst, std::fabs(a.value.mid() - b.value.mid()));
>       widest = std::max({widest, a.value.rad(), b.value.rad()});
>       ++points;
>     }
>   }
>   std::cout << "[ measured ] freeform: the equation against the engine at " << points
>             << " points: largest difference " << worst << " mm, widest half bound " << widest
>             << " mm. Read back, " << same_code << " of " << std::size(kFreeform)
>             << " give the same code\n";
> }
>
> // A damaged text is refused or gives some other solid. It never does anything worse.
> TEST(Fingerprint, ADamagedTextDoesNoHarm) {
>   std::mt19937_64 rng(kSeed + 4);
>   std::size_t refused = 0;
>   std::size_t tried = 0;
>   for (const char* file : {"bracket.stp", "sphere_bands.stp", "cylinder_cut.stp", "torus.stp",
>                            "box_bspline.stp", "cylinder_swept.stp"}) {
>     const std::string text = fingerprint(model_of(file), 0).equation;
>     for (int i = 0; i < 2000; ++i) {
>       std::string bad = text;
>       const std::size_t at = rng() % bad.size();
>       switch (rng() % 4) {
>         case 0:
>           bad.resize(at);
>           break;
>         case 1:
>           bad.erase(at, 1 + rng() % 20);
>           break;
>         case 2:
>           bad[at] = "0123456789-+|:=(),EVF \n"[rng() % 23];
>           break;
>         default:
>           bad.insert(at, bad.substr(rng() % bad.size(), rng() % 40));
>       }
>       Model read;
>       std::string why;
>       const bool good = read_equation(bad, read, why);
>       EXPECT_NE(good, !why.empty());
>       refused += good ? 0 : 1;
>       ++tried;
>       if (good && i % 10 == 0) {
>         fg::Diagnostics about;
>         brep::check(read, -1.0, about);
>         fingerprint(read, 0);
>       }
>     }
>   }
>   std::cout << "[ measured ] " << refused << " of " << tried << " damaged texts refused\n";
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Fingerprint_3]] - `imports` [EXTRACTED]
- [[TEST()_8]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[any()]] - `contains` [EXTRACTED]
- [[any_place()_1]] - `contains` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[check_7]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[code_of()_1]] - `contains` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[iterator]] - `imports` [EXTRACTED]
- [[mirrored()]] - `contains` [EXTRACTED]
- [[model_of()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[set_12]] - `imports` [EXTRACTED]
- [[stretched()]] - `contains` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
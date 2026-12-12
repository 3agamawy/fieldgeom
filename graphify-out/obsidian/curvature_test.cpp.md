---
source_file: "tests/curvature_test.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# curvature_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/curvature_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curvature_test.cpp) · 339 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Curvature at a point of the surface (docs/specs/PHASE_1_5.md, step #10, marks 107, 108 and
// 110): the closed forms against the radii the test shapes were made with, the second
// derivatives of a freeform face against surfaces that are a cylinder, a sphere and a torus
// exactly, and the faces of imported files against differences of the field's own gradient.
```

> [!abstract]- Full source (339 lines)
> ```cpp
> // Curvature at a point of the surface (docs/specs/PHASE_1_5.md, step #10, marks 107, 108 and
> // 110): the closed forms against the radii the test shapes were made with, the second
> // derivatives of a freeform face against surfaces that are a cylinder, a sphere and a torus
> // exactly, and the faces of imported files against differences of the field's own gradient.
> #include <gtest/gtest.h>
>
> #include <cmath>
> #include <iostream>
> #include <memory>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/brep/curvature.h"
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/brep/patch.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/query/curvature.h"
> #include "fieldgeom/query/query.h"
>
> namespace {
>
> using fg::Vec3;
> using fg::graph::Graph;
> using fg::graph::Kind;
> using fg::graph::NodeId;
> using fg::query::Curvature;
> using fg::query::CurvatureBy;
>
> std::shared_ptr<const fg::compile::Program> made(const Graph& g, NodeId root) {
>   const fg::compile::Compiled c = fg::compile::compile(g, root);
>   EXPECT_NE(c.program, nullptr);
>   return c.program;
> }
>
> double relative(double got, double want) {
>   return want == 0.0 ? std::abs(got) : std::abs(got - want) / std::abs(want);
> }
>
> struct Worst {
>   double error = 0.0;
>   int answers = 0;
>   void take(const Curvature& c, double k1, double k2, const char* what) {
>     EXPECT_TRUE(c.found) << what << ": " << c.why;
>     if (!c.found) return;
>     EXPECT_EQ(c.by, CurvatureBy::ClosedForm) << what;
>     EXPECT_EQ(c.evaluations, 1U) << what;
>     const double e = std::max(relative(c.k1, k1), relative(c.k2, k2));
>     EXPECT_LE(e, 1e-12) << what << ": k1 " << c.k1 << " for " << k1 << ", k2 " << c.k2 << " for "
>                         << k2;
>     // The directions lie along the surface and are square to each other.
>     EXPECT_NEAR(dot(c.d1, c.normal), 0.0, 1e-12) << what;
>     EXPECT_NEAR(dot(c.d2, c.normal), 0.0, 1e-12) << what;
>     EXPECT_NEAR(dot(c.d1, c.d2), 0.0, 1e-12) << what;
>     EXPECT_NEAR(norm(c.d1), 1.0, 1e-12) << what;
>     error = std::max(error, e);
>     ++answers;
>   }
> };
>
> // Mark 107.
> TEST(Curvature, TheClosedFormsGiveTheRadiiTheShapesWereMadeWith) {
>   Worst worst;
>   {
>     Graph g;
>     const auto p = made(g, g.add(Kind::Sphere, {}, {20.0}));
>     worst.take(fg::query::curvature(*p, {6.0, 8.0, 0.0}), 0.1, 0.1, "a ball");
>   }
>   {
>     // A plate with a hole of 10 and a boss of 8 standing on it.
>     Graph g;
>     const NodeId plate = g.add(Kind::Box, {}, {60.0, 40.0, 6.0});
>     const NodeId drill = g.add(Kind::Cylinder, {}, {10.0, 20.0});
>     const NodeId cut = g.add(Kind::Difference, {plate, drill}, {});
>     const NodeId pin = g.add(Kind::Cylinder, {}, {8.0, 10.0});
>     const NodeId stood = g.add(Kind::Transform, {pin}, {20.0, 0.0, 5.0});
>     const auto p = made(g, g.add(Kind::Union, {cut, stood}, {}));
>     // The wall of the hole is hollow around the hole and straight along it.
>     const Curvature hole = fg::query::curvature(*p, {3.0, 4.0, 1.0});
>     worst.take(hole, 0.0, -0.2, "the wall of a hole");
>     if (hole.found) {
>       EXPECT_NEAR(std::abs(hole.d1.z), 1.0, 1e-12) << "the straight way runs along the hole";
>       EXPECT_NEAR(dot(hole.normal, Vec3{-0.6, -0.8, 0.0}), 1.0, 1e-12)
>           << "out of the material is towards the axis of the hole";
>     }
>     worst.take(fg::query::curvature(*p, {24.0, 0.0, 7.0}), 0.25, 0.0, "the side of a boss");
>     worst.take(fg::query::curvature(*p, {-20.0, 10.0, 3.0}), 0.0, 0.0, "the top of the plate");
>   }
>   {
>     // A cone from a radius of 6 at z = -5 to a radius of 2 at z = 5.
>     Graph g;
>     const auto p = made(g, g.add(Kind::Cone, {}, {12.0, 4.0, 10.0}));
>     const double cosine = 1.0 / std::sqrt(1.0 + 0.4 * 0.4);
>     worst.take(fg::query::curvature(*p, {4.8, 0.0, -2.0}), cosine / 4.8, 0.0, "a cone, low");
>     worst.take(fg::query::curvature(*p, {0.0, 2.8, 3.0}), cosine / 2.8, 0.0, "a cone, high");
>   }
>   {
>     // A ring: centre circle of radius 20, tube of radius 6.
>     Graph g;
>     const auto p = made(g, g.add(Kind::Torus, {}, {40.0, 12.0}));
>     worst.take(fg::query::curvature(*p, {26.0, 0.0, 0.0}), 1.0 / 6.0, 1.0 / 26.0,
>                "a ring, outside");
>     worst.take(fg::query::curvature(*p, {0.0, 14.0, 0.0}), 1.0 / 6.0, -1.0 / 14.0,
>                "a ring, inside");
>     worst.take(fg::query::curvature(*p, {20.0, 0.0, 6.0}), 1.0 / 6.0, 0.0, "a ring, on top");
>   }
>   {
>     // A ball cut out of a block: hollow both ways.
>     Graph g;
>     const NodeId block = g.add(Kind::Box, {}, {40.0, 40.0, 20.0});
>     const NodeId ball = g.add(Kind::Sphere, {}, {16.0});
>     const NodeId placed = g.add(Kind::Transform, {ball}, {0.0, 0.0, 10.0});
>     const auto p = made(g, g.add(Kind::Difference, {block, placed}, {}));
>     worst.take(fg::query::curvature(*p, {0.0, 0.0, 2.0}), -0.125, -0.125, "a round pocket");
>   }
>   {
>     // A ball of radius 5 grown by 2: the surface is a ball of radius 7.
>     Graph g;
>     const NodeId ball = g.add(Kind::Sphere, {}, {10.0});
>     const auto p = made(g, g.add(Kind::Offset, {ball}, {2.0}));
>     worst.take(fg::query::curvature(*p, {0.0, 7.0, 0.0}), 1.0 / 7.0, 1.0 / 7.0, "a grown ball");
>   }
>   std::cout << "[ measured ] closed forms: " << worst.answers << " answers, largest relative error "
>             << worst.error << "\n";
> }
>
> // On the round that an offset puts on an edge no face has a formula: the piece's own gradient is
> // asked four times. A point that is not on the surface gets no answer.
> TEST(Curvature, TheRoundOfAnOffsetIsMeasuredByDifferences) {
>   {
>     // A box of 20 grown by 2: its edges become quarter cylinders of radius 2.
>     Graph g;
>     const NodeId box = g.add(Kind::Box, {}, {20.0, 20.0, 20.0});
>     const auto p = made(g, g.add(Kind::Offset, {box}, {2.0}));
>     const double s = std::sqrt(0.5);
>     const Curvature c = fg::query::curvature(*p, {10.0 + 2.0 * s, 10.0 + 2.0 * s, 3.0});
>     ASSERT_TRUE(c.found) << c.why;
>     EXPECT_EQ(c.by, CurvatureBy::Differences);
>     EXPECT_EQ(c.evaluations, 4U);
>     EXPECT_LE(relative(c.k1, 0.5), 1e-6) << c.k1;
>     EXPECT_NEAR(c.k2, 0.0, 1e-6);
>     const Curvature flat = fg::query::curvature(*p, {12.0, 1.0, 3.0});
>     ASSERT_TRUE(flat.found) << flat.why;
>     EXPECT_EQ(flat.by, CurvatureBy::ClosedForm);
>     EXPECT_EQ(flat.k1, 0.0);
>     EXPECT_EQ(flat.k2, 0.0);
>   }
>   {
>     Graph g;
>     const auto p = made(g, g.add(Kind::Sphere, {}, {20.0}));
>     const Curvature away = fg::query::curvature(*p, {30.0, 0.0, 0.0});
>     EXPECT_FALSE(away.found);
>     EXPECT_EQ(away.why, "the point is not on the surface");
>   }
> }
>
> // ----------------------------------------------------------------------------- freeform faces
> // A quarter of a circle as a rational curve of degree 2: three points with these weights.
> const double kHalf = std::sqrt(0.5);
> const double kArcX[3] = {1.0, 1.0, 0.0};
> const double kArcY[3] = {0.0, 1.0, 1.0};
> const double kArcW[3] = {1.0, kHalf, 1.0};
>
> // A surface turned about z: the curve (rho[j], z[j]) with weights w[j], a quarter of the way round.
> fg::brep::PatchSurface turned(const std::vector<double>& rho, const std::vector<double>& z,
>                               const std::vector<double>& w, std::uint32_t degree) {
>   fg::brep::Model m;
>   fg::brep::BSplineSurface s;
>   s.degree_u = 2;
>   s.degree_v = degree;
>   s.rows = 3;
>   for (int i = 0; i < 3; ++i) {
>     for (std::size_t j = 0; j < rho.size(); ++j) {
>       s.points.push_back({rho[j] * kArcX[i], rho[j] * kArcY[i], z[j]});
>       s.weights.push_back(kArcW[i] * w[j]);
>     }
>   }
>   s.knots_u = {0.0, 0.0, 0.0, 1.0, 1.0, 1.0};
>   s.knots_v.assign(degree + 1, 0.0);
>   s.knots_v.insert(s.knots_v.end(), degree + 1, 1.0);
>   m.spline_surfaces.push_back(s);
>   fg::brep::Surface surface;
>   surface.kind = fg::brep::SurfaceKind::BSpline;
>   surface.spline = 0;
>   m.surfaces.push_back(surface);
>   fg::brep::Face face;
>   face.surface = 0;
>   m.faces.push_back(face);
>   fg::brep::PatchSurface out;
>   const char* why = fg::brep::patches_of(m, m.faces[0], out);
>   EXPECT_EQ(why, nullptr) << (why == nullptr ? "" : why);
>   return out;
> }
>
> // Mark 108.
> TEST(Curvature, TheSecondDerivativesOfAFreeformFaceGiveACylinderASphereAndATorus) {
>   double worst = 0.0;
>   const double us[3] = {0.13, 0.5, 0.82};
>   const double vs[3] = {0.21, 0.55, 0.9};
>   const auto check = [&](const fg::brep::PatchSurface& s, const char* what, const auto& truth) {
>     for (const double u : us) {
>       for (const double v : vs) {
>         const Vec3 at = fg::brep::point_at(s, u, v).at;
>         Vec3 out;
>         double k1 = 0.0;
>         double k2 = 0.0;
>         truth(at, out, k1, k2);
>         const fg::brep::SurfaceCurvature c = fg::brep::curvature(s, u, v, out);
>         ASSERT_TRUE(c.found) << what << ": " << c.why;
>         EXPECT_FALSE(c.closed_form);
>         const double e = std::max(relative(c.k1, k1), relative(c.k2, k2));
>         EXPECT_LE(e, 1e-6) << what << " at " << u << ", " << v << ": " << c.k1 << " and " << c.k2;
>         EXPECT_NEAR(dot(c.normal, out), 1.0, 1e-9) << what;
>         worst = std::max(worst, e);
>       }
>     }
>   };
>   // A cylinder of radius 7 from z = 0 to 10.
>   check(turned({7.0, 7.0}, {0.0, 10.0}, {1.0, 1.0}, 1), "cylinder",
>         [](const Vec3& at, Vec3& out, double& k1, double& k2) {
>           out = Vec3{at.x, at.y, 0.0} / 7.0;
>           k1 = 1.0 / 7.0;
>           k2 = 0.0;
>         });
>   // An eighth of a sphere of radius 9: the curve runs from the equator to the pole.
>   check(turned({9.0, 9.0, 0.0}, {0.0, 9.0, 9.0}, {1.0, kHalf, 1.0}, 2), "sphere",
>         [](const Vec3& at, Vec3& out, double& k1, double& k2) {
>           out = at / norm(at);
>           k1 = 1.0 / 9.0;
>           k2 = 1.0 / 9.0;
>         });
>   // The outer upper quarter of a torus: ring of radius 20, tube of radius 6.
>   check(turned({26.0, 26.0, 20.0}, {0.0, 6.0, 6.0}, {1.0, kHalf, 1.0}, 2), "torus, outside",
>         [](const Vec3& at, Vec3& out, double& k1, double& k2) {
>           const double rho = std::sqrt(at.x * at.x + at.y * at.y);
>           const Vec3 e{at.x / rho, at.y / rho, 0.0};
>           out = (at - 20.0 * e) / 6.0;
>           k1 = 1.0 / 6.0;
>           k2 = (rho - 20.0) / 6.0 / rho;
>         });
>   // The inner upper quarter: hollow around the axis.
>   check(turned({20.0, 14.0, 14.0}, {6.0, 6.0, 0.0}, {1.0, kHalf, 1.0}, 2), "torus, inside",
>         [](const Vec3& at, Vec3& out, double& k1, double& k2) {
>           const double rho = std::sqrt(at.x * at.x + at.y * at.y);
>           const Vec3 e{at.x / rho, at.y / rho, 0.0};
>           out = (at - 20.0 * e) / 6.0;
>           k1 = 1.0 / 6.0;
>           k2 = (rho - 20.0) / 6.0 / rho;
>         });
>   std::cout << "[ measured ] second derivatives: largest relative error " << worst << "\n";
> }
>
> // -------------------------------------------------------------------------------- imported files
> // The reference: differences of the whole field's gradient across the point, which uses neither
> // the face's formula nor the record.
> bool by_the_field(const fg::compile::Program& program, const Vec3& on, const Vec3& n, double& k1,
>                   double& k2) {
>   const Vec3 other = std::abs(n.x) < 0.6 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0};
>   Vec3 t[2];
>   t[0] = cross(n, other);
>   t[0] = t[0] / norm(t[0]);
>   t[1] = cross(n, t[0]);
>   const double h = 1e-4;
>   double a[2][2];
>   for (int j = 0; j < 2; ++j) {
>     const fg::eval::Detail plus = fg::eval::evaluate(program, on + h * t[j]);
>     const fg::eval::Detail minus = fg::eval::evaluate(program, on - h * t[j]);
>     if (plus.sample.patch.bits != minus.sample.patch.bits) return false;  // an edge is near
>     const Vec3 turn = plus.sample.gradient - minus.sample.gradient;
>     for (int i = 0; i < 2; ++i) a[i][j] = dot(t[i], turn) / (2.0 * h);
>   }
>   const double b = 0.5 * (a[0][1] + a[1][0]);
>   const double mean = 0.5 * (a[0][0] + a[1][1]);
>   const double half = 0.5 * (a[0][0] - a[1][1]);
>   const double spread = std::sqrt(half * half + b * b);
>   k1 = mean + spread;
>   k2 = mean - spread;
>   return true;
> }
>
> TEST(Curvature, TheFacesOfImportedFilesAgreeWithTheFieldsOwnGradient) {
>   const char* const files[] = {"cylinder_seam.stp", "sphere_seam.stp",      "torus.stp",
>                                "cone_frustum.stp",  "cylinder_rounded.stp", "bracket.stp",
>                                "cylinder_swept.stp"};
>   const auto engine = fg::api::Engine::create();
>   int answers = 0;
>   int closed = 0;
>   int second = 0;
>   int refused = 0;
>   double worst = 0.0;
>   for (const char* file : files) {
>     const auto job = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/" + file);
>     ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded) << file;
>     const auto program = job->scene()->program;
>     if (program == nullptr) continue;  // no solid in the file: nothing to ask
>     const fg::Box3& b = program->bounds;
>     const Vec3 centre = 0.5 * (b.lo + b.hi);
>     const double reach = norm(b.hi - b.lo);
>     for (int i = 0; i < 40; ++i) {
>       // Directions all round, none along an axis.
>       const double a = 0.37 + 2.399963 * i;
>       const double z = -0.93 + 1.86 * (i + 0.5) / 40.0;
>       const double r = std::sqrt(1.0 - z * z);
>       const Vec3 way{-r * std::cos(a), -r * std::sin(a), -z};
>       const Vec3 aim = centre + (0.23 * reach * std::sin(1.7 * i)) * Vec3{0.3, -0.5, 0.4};
>       const fg::query::RayHit hit =
>           fg::query::ray_cast(*program, aim - reach * way, way, 3.0 * reach);
>       if (!hit.hit || !hit.certain) continue;
>       double k1 = 0.0;
>       double k2 = 0.0;
>       const Curvature c = fg::query::curvature(*program, hit.point);
>       if (!c.found) {
>         ++refused;
>         continue;
>       }
>       if (!by_the_field(*program, c.point, c.normal, k1, k2)) continue;
>       ++answers;
>       closed += c.by == CurvatureBy::ClosedForm ? 1 : 0;
>       second += c.by == CurvatureBy::SecondDerivatives ? 1 : 0;
>       EXPECT_EQ(c.evaluations, c.by == CurvatureBy::Differences ? 4U : 1U) << file;
>       // Absolute, against the size of the part: a flat direction has no relative error.
>       const double scale = 1.0 / reach;
>       const double e = std::max(std::abs(c.k1 - k1), std::abs(c.k2 - k2)) /
>                        (std::abs(k1) + std::abs(k2) + scale);
>       EXPECT_LE(e, 1e-5) << file << " ray " << i << ": " << c.k1 << ", " << c.k2 << " against "
>                          << k1 << ", " << k2 << " by " << to_string(c.by);
>       worst = std::max(worst, e);
>     }
>   }
>   EXPECT_GE(answers, 60);
>   EXPECT_GE(closed, 40);
>   std::cout << "[ measured ] imported faces: " << answers << " answers (" << closed
>             << " closed form, " << second << " second derivatives), " << refused
>             << " refused, largest difference " << worst << "\n";
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Memory_5]] - `imports` [EXTRACTED]
- [[TEST()_34]] - `contains` [EXTRACTED]
- [[Worst]] - `contains` [EXTRACTED]
- [[brepcurvature.h]] - `imports` [EXTRACTED]
- [[by_the_field()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[made()_1]] - `contains` [EXTRACTED]
- [[model_37]] - `imports` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[querycurvature.h]] - `imports` [EXTRACTED]
- [[relative()]] - `contains` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[turned()_3]] - `contains` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
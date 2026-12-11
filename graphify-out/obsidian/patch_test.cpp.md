---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# patch_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/patch_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp) · 1,266 lines

Recent commits:

- 2026-12-09 · `22baa4db7` · face set: search every solid for a surface through itself, the old way kept
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-08 · `71b6088db` · A solid whose surface passes through itself is read as one body
- 2026-12-08 · `f60007bb9` · Freeform faces: no side from a normal that is only rounding
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances

Opening comment:

```cpp
// Freeform faces (brep/patch.h). Three references, none of which shares anything with the code
// under test:
//   surfaces written out by the definition of the B-spline basis functions,
//   the nearest of very many points of a surface, for the distance,
//   the same solids with their planes, cylinders, cones, spheres and tori, which are exact.
```

> [!abstract]- Full source (1,266 lines)
> ```cpp
> // Freeform faces (brep/patch.h). Three references, none of which shares anything with the code
> // under test:
> //   surfaces written out by the definition of the B-spline basis functions,
> //   the nearest of very many points of a surface, for the distance,
> //   the same solids with their planes, cylinders, cones, spheres and tori, which are exact.
> #include "fieldgeom/brep/patch.h"
>
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <cstdio>
> #include <cstring>
> #include <functional>
> #include <iostream>
> #include <memory>
> #include <random>
> #include <string>
> #include <thread>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/brep/brick_tree.h"
> #include "fieldgeom/brep/bricks.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/gpu/brick_engine.h"
> #include "patch_pieces.h"
>
> namespace {
>
> namespace brick = fg::brep::brick;
> using namespace fg::test;
> using fg::Vec3;
> using fg::brep::BSplineSurface;
> using fg::brep::Control;
> using fg::brep::Face;
> using fg::brep::FaceSet;
> using fg::brep::FaceSetSample;
> using fg::brep::Model;
> using fg::brep::PatchFace;
> using fg::brep::PatchFoot;
> using fg::brep::PatchSurface;
> using fg::brep::Surface;
> using fg::brep::SurfaceKind;
>
> constexpr std::uint64_t kPatchSeed = 0x5eed3f01;
>
> double draw(std::mt19937_64& rng, double lo, double hi) {
>   return lo + (hi - lo) * static_cast<double>(rng() >> 11) * 0x1p-53;
> }
>
> // The basis function number i of degree p, by its definition.
> double basis(const std::vector<double>& k, std::size_t i, std::uint32_t p, double t, double last) {
>   if (p == 0) {
>     return (k[i] <= t && t < k[i + 1]) || (t == last && k[i] < t && t == k[i + 1]) ? 1.0 : 0.0;
>   }
>   double out = 0.0;
>   if (k[i + p] > k[i]) {
>     out += (t - k[i]) / (k[i + p] - k[i]) * basis(k, i, p - 1, t, last);
>   }
>   if (k[i + p + 1] > k[i + 1]) {
>     out += (k[i + p + 1] - t) / (k[i + p + 1] - k[i + 1]) * basis(k, i + 1, p - 1, t, last);
>   }
>   return out;
> }
>
> Vec3 by_definition(const BSplineSurface& s, double u, double v) {
>   const std::size_t columns = s.points.size() / s.rows;
>   Vec3 sum;
>   double weight = 0.0;
>   for (std::size_t i = 0; i < s.rows; ++i) {
>     const double bu = basis(s.knots_u, i, s.degree_u, u, s.knots_u[s.rows]);
>     for (std::size_t j = 0; j < columns && bu != 0.0; ++j) {
>       const double w = (s.weights.empty() ? 1.0 : s.weights[i * columns + j]) * bu *
>                        basis(s.knots_v, j, s.degree_v, v, s.knots_v[columns]);
>       sum = sum + w * s.points[i * columns + j];
>       weight += w;
>     }
>   }
>   return sum / weight;
> }
>
> // Knots that start and end `degree + 1` deep, or that run on past the range.
> std::vector<double> some_knots(std::mt19937_64& rng, std::size_t count, std::uint32_t degree,
>                                bool clamped) {
>   std::vector<double> out(count + degree + 1);
>   double at = draw(rng, -2.0, 2.0);
>   for (std::size_t i = 0; i < out.size(); ++i) {
>     const bool hold = clamped && (i <= degree || i > count);
>     const bool twice = i > degree + 1 && i < count && degree > 1 && rng() % 4 == 0;
>     if (i > 0 && !hold && !twice) {
>       at += draw(rng, 0.3, 1.5);
>     }
>     out[i] = at;
>   }
>   return out;
> }
>
> // A wavy sheet of about 20 x 20 mm.
> BSplineSurface sheet(std::mt19937_64& rng, std::uint32_t du, std::uint32_t dv, std::size_t rows,
>                      std::size_t columns, bool rational, double height, bool clamped = true) {
>   BSplineSurface s;
>   s.degree_u = du;
>   s.degree_v = dv;
>   s.rows = static_cast<std::uint32_t>(rows);
>   for (std::size_t i = 0; i < rows; ++i) {
>     for (std::size_t j = 0; j < columns; ++j) {
>       const double x = 20.0 * static_cast<double>(i) / static_cast<double>(rows - 1);
>       const double y = 20.0 * static_cast<double>(j) / static_cast<double>(columns - 1);
>       s.points.push_back(
>           {x + draw(rng, -1.0, 1.0), y + draw(rng, -1.0, 1.0), draw(rng, -height, height)});
>       if (rational) {
>         s.weights.push_back(draw(rng, 0.4, 1.6));
>       }
>     }
>   }
>   s.knots_u = some_knots(rng, rows, du, clamped);
>   s.knots_v = some_knots(rng, columns, dv, clamped);
>   return s;
> }
>
> // A model whose only face is the whole surface.
> Model alone(const BSplineSurface& s) {
>   Model m;
>   m.spline_surfaces.push_back(s);
>   Surface surface;
>   surface.kind = SurfaceKind::BSpline;
>   surface.spline = 0;
>   m.surfaces.push_back(surface);
>   Face face;
>   face.surface = 0;
>   m.faces.push_back(face);
>   return m;
> }
>
> TEST(Patch, ASurfaceInPatchesIsTheSurfaceOfTheDefinition) {
>   std::mt19937_64 rng(kPatchSeed);
>   for (int round = 0; round < 40; ++round) {
>     const auto du = static_cast<std::uint32_t>(1 + round % 5);
>     const auto dv = static_cast<std::uint32_t>(1 + round / 5 % 7);
>     const BSplineSurface s = sheet(rng, du, dv, du + 1 + rng() % 5, dv + 1 + rng() % 5,
>                                    round % 2 == 1, 6.0, round % 3 != 0);
>     const Model m = alone(s);
>     PatchSurface patches;
>     ASSERT_EQ(fg::brep::patches_of(m, m.faces[0], patches), nullptr);
>     for (int i = 0; i < 100; ++i) {
>       const double u = draw(rng, patches.ku.front(), patches.ku.back());
>       const double v = draw(rng, patches.kv.front(), patches.kv.back());
>       const fg::brep::SurfacePoint q = point_at(patches, u, v);
>       ASSERT_LE(fg::norm(q.at - by_definition(s, u, v)), 1e-11);
>       // The derivatives against steps of 1e-5.
>       const double h = 1e-5 * (patches.ku.back() - patches.ku.front());
>       const double u0 = std::clamp(u, patches.ku.front() + h, patches.ku.back() - h);
>       double in = 0.0;
>       bool crosses = false;  // a knot between the two places: the second derivative may jump
>       for (const double k : patches.ku) {
>         crosses = crosses || std::fabs(k - u0) <= h;
>       }
>       if (!crosses) {
>         const Vec3 step =
>             (point_at(patches, u0 + h, v).at - point_at(patches, u0 - h, v).at) / (2.0 * h);
>         in = fg::norm(step - point_at(patches, u0, v).u);
>         ASSERT_LE(in, 1e-4 * (1.0 + fg::norm(step)));
>       }
>     }
>   }
> }
>
> // The distance from p to the surface by brute force: the nearest of a grid of points, walked
> // downhill from the best few with ever smaller steps.
> double brute(const PatchSurface& s, const std::vector<Vec3>& grid, int n, const Vec3& p) {
>   std::vector<std::size_t> best(grid.size());
>   for (std::size_t i = 0; i < best.size(); ++i) {
>     best[i] = i;
>   }
>   const auto far = [&](std::size_t i) { return dot(grid[i] - p, grid[i] - p); };
>   std::partial_sort(best.begin(), best.begin() + 12, best.end(),
>                     [&](std::size_t a, std::size_t b) { return far(a) < far(b); });
>   double least = 1e300;
>   const double lo[2] = {s.ku.front(), s.kv.front()};
>   const double hi[2] = {s.ku.back(), s.kv.back()};
>   for (int k = 0; k < 12; ++k) {
>     double at[2] = {lo[0] + (hi[0] - lo[0]) * static_cast<double>(best[k] / (n + 1)) / n,
>                     lo[1] + (hi[1] - lo[1]) * static_cast<double>(best[k] % (n + 1)) / n};
>     double here = far(best[k]);
>     for (double step = 1.0 / n; step > 1e-9;) {
>       bool moved = false;
>       for (int way = 0; way < 8; ++way) {
>         static constexpr int kWay[8][2] = {{1, 0}, {-1, 0}, {0, 1},  {0, -1},
>                                            {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};
>         const double u = std::clamp(at[0] + kWay[way][0] * step * (hi[0] - lo[0]), lo[0], hi[0]);
>         const double v = std::clamp(at[1] + kWay[way][1] * step * (hi[1] - lo[1]), lo[1], hi[1]);
>         const Vec3 d = point_at(s, u, v).at - p;
>         if (dot(d, d) < here) {
>           here = dot(d, d);
>           at[0] = u;
>           at[1] = v;
>           moved = true;
>         }
>       }
>       step = moved ? step : 0.5 * step;
>     }
>     least = std::min(least, here);
>   }
>   return std::sqrt(least);
> }
>
> TEST(Patch, TheNearestPointOfASheetAgreesWithBruteForce) {
>   std::mt19937_64 rng(kPatchSeed + 1);
>   const int sheets = full_tier() ? 60 : 12;
>   const int points = full_tier() ? 400 : 100;
>   double widest = 0.0;
>   double worst = 0.0;
>   int asked = 0;
>   int stuck = 0;
>   for (int round = 0; round < sheets; ++round) {
>     const std::uint32_t degrees[6][2] = {{1, 1}, {3, 3}, {2, 5}, {3, 1}, {6, 8}, {4, 4}};
>     const std::uint32_t* d = degrees[round % 6];
>     const double height = round % 4 == 3 ? 12.0 : 4.0;
>     const BSplineSurface s =
>         sheet(rng, d[0], d[1], d[0] + 1 + rng() % 4, d[1] + 1 + rng() % 4, round % 2 == 1, height);
>     const Model m = alone(s);
>     PatchSurface patches;
>     ASSERT_EQ(fg::brep::patches_of(m, m.faces[0], patches), nullptr);
>     PatchFace face;
>     ASSERT_EQ(face.build(patches, 1.0, {}, 0.0), nullptr);
>     const int n = 60;
>     std::vector<Vec3> grid;
>     for (int i = 0; i <= n; ++i) {
>       for (int j = 0; j <= n; ++j) {
>         grid.push_back(
>             point_at(patches, patches.ku.front() + (patches.ku.back() - patches.ku.front()) * i / n,
>                      patches.kv.front() + (patches.kv.back() - patches.kv.front()) * j / n)
>                 .at);
>       }
>     }
>     for (int i = 0; i < points; ++i) {
>       Vec3 p{draw(rng, -8.0, 28.0), draw(rng, -8.0, 28.0), draw(rng, -16.0, 16.0)};
>       if (i % 4 == 0) {  // close to the surface
>         p = grid[rng() % grid.size()] + draw(rng, -0.01, 0.01) * Vec3{0.3, 0.2, 0.93};
>       }
>       const PatchFoot foot = face.nearest(p, 1e300);
>       const double slow = brute(patches, grid, n, p);
>       ++asked;
>       ASSERT_LE(foot.lo, slow + 1e-10) << "sheet " << round << " point " << i;
>       ASSERT_LE(foot.hi, slow + fg::brep::kPatchGap + 1e-10) << "sheet " << round << " point " << i;
>       // The place found is on the surface, and that far away. (Now and then the brute force ends in
>       // the wrong hollow, and the place found is nearer.)
>       ASSERT_LE(fg::norm(point_at(patches, foot.u, foot.v).at - foot.at), 1e-10);
>       ASSERT_TRUE(foot.u >= patches.ku.front() && foot.u <= patches.ku.back());
>       ASSERT_TRUE(foot.v >= patches.kv.front() && foot.v <= patches.kv.back());
>       ASSERT_NEAR(fg::norm(foot.at - p), foot.hi, 1e-10);
>       stuck += foot.hi < slow - 1e-6 ? 1 : 0;
>       widest = std::max(widest, foot.hi - foot.lo);
>       worst = std::max(worst, foot.hi - slow);
>     }
>   }
>   std::printf(
>       "[ measured ] %d points on %d sheets: widest answer %.3g mm, found at most %.3g mm "
>       "farther than brute force, which missed the nearest place at %d\n",
>       asked, sheets, widest, worst, stuck);
>   EXPECT_LE(widest, 1e-4);
>   EXPECT_LE(1000 * stuck, asked);
> }
>
> // A face whose parameter crawls at one end and races at the other, as on a blend, wants many pieces
> // before their second derivatives change little. When it is small against its solid it gets about
> // as many as its share, and those still make up all of it.
> TEST(Patch, ASmallFaceGetsFewPiecesHoweverItsParameterRuns) {
>   BSplineSurface s;
>   s.degree_u = 3;
>   s.degree_v = 3;
>   s.rows = 4;
>   const double along[4] = {0.0, 0.002, 0.004, 4.0};
>   for (int i = 0; i < 4; ++i) {
>     for (int j = 0; j < 4; ++j) {
>       const bool inner = (i == 1 || i == 2) && (j == 1 || j == 2);
>       s.points.push_back({along[i], 4.0 * j / 3.0, inner ? 1.5 : 0.0});
>     }
>   }
>   s.knots_u = {0, 0, 0, 0, 1, 1, 1, 1};
>   s.knots_v = {0, 0, 0, 0, 1, 1, 1, 1};
>   const Model m = alone(s);
>   PatchSurface patches;
>   ASSERT_EQ(fg::brep::patches_of(m, m.faces[0], patches), nullptr);
>   PatchFace face;
>   ASSERT_EQ(face.build(patches, 1.0, {}, 0.0), nullptr);
>   const double size = std::hypot(4.0, 4.0, 1.5);
>   fg::brep::Pieces large;
>   fg::brep::Pieces small;
>   fg::brep::cut_into_pieces(face, 1.0, {}, size, large);
>   fg::brep::cut_into_pieces(face, 1.0, {}, 1000.0 * size, small);
>   const auto area = [](const fg::brep::Pieces& p) {
>     double sum = 0.0;
>     for (const auto& one : p.all) {
>       sum += static_cast<double>(one.uv[1]) * static_cast<double>(one.uv[3]);
>     }
>     return sum;
>   };
>   std::printf("[ measured ] the face alone: %zu pieces; in a solid 1000 times its size: %zu\n",
>               large.all.size(), small.all.size());
>   EXPECT_TRUE(large.rest.empty());
>   EXPECT_TRUE(small.rest.empty());
>   EXPECT_LE(small.all.size(), 1025U);
>   EXPECT_GT(large.all.size(), small.all.size());
>   EXPECT_NEAR(area(small), area(large), 1e-5 * area(large));
> }
>
> // ----------------------------------------------------------------- a solid without an exact twin
>
> constexpr double kWide = 20.0;
> constexpr double kDeep = -6.0;
>
> // A block, 20 x 20 mm, from z = -6 up to a wavy B-spline surface. The control points are placed so
> // that x = 20 u and y = 20 v, which makes the side of any point a matter of one height.
> Model wavy_block(std::mt19937_64& rng, std::uint32_t degree, double wave, bool turned) {
>   Model m;
>   BSplineSurface top;
>   top.degree_u = top.degree_v = degree;
>   top.rows = degree + 4;
>   top.knots_u.assign(degree + 1, 0.0);
>   for (const double k : {0.2, 0.5, 0.7}) {
>     top.knots_u.push_back(k);
>   }
>   top.knots_u.insert(top.knots_u.end(), degree + 1, 1.0);
>   top.knots_v = top.knots_u;
>   const auto place = [&](std::uint32_t i) {  // where the function t has its control value i
>     double sum = 0.0;
>     for (std::uint32_t k = 1; k <= degree; ++k) {
>       sum += top.knots_u[i + k];
>     }
>     return kWide * sum / degree;
>   };
>   for (std::uint32_t i = 0; i < top.rows; ++i) {
>     for (std::uint32_t j = 0; j < top.rows; ++j) {
>       top.points.push_back({place(i), place(j), draw(rng, -wave, wave)});
>     }
>   }
>   const std::uint32_t n = top.rows;
>   m.spline_surfaces.push_back(top);
>   // The corners: 0 to 3 around the bottom, 4 to 7 around the top above them.
>   const double corner[4][2] = {{0.0, 0.0}, {kWide, 0.0}, {kWide, kWide}, {0.0, kWide}};
>   const std::uint32_t at[4] = {0, (n - 1) * n, n * n - 1, n - 1};
>   for (int k = 0; k < 8; ++k) {
>     fg::brep::Vertex v;
>     v.point = {corner[k % 4][0], corner[k % 4][1], k < 4 ? kDeep : top.points[at[k % 4]].z};
>     m.vertices.push_back(v);
>   }
>   const auto edge = [&](fg::brep::Curve c, std::uint32_t v0, std::uint32_t v1, double t1) {
>     fg::brep::Edge e;
>     e.curve = static_cast<std::uint32_t>(m.curves.size());
>     e.v0 = v0;
>     e.v1 = v1;
>     e.t1 = t1;
>     m.curves.push_back(c);
>     m.edges.push_back(e);
>   };
>   const auto line = [&](std::uint32_t v0, std::uint32_t v1) {
>     const Vec3 d = m.vertices[v1].point - m.vertices[v0].point;
>     const double len = fg::norm(d);
>     fg::brep::Curve c;
>     c.kind = fg::brep::CurveKind::Line;
>     const Vec3 x = d / len;
>     const Vec3 y = std::abs(x.z) > 0.5 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 0.0, 1.0};
>     c.frame = {m.vertices[v0].point, x, y, cross(x, y)};
>     edge(c, v0, v1, len);
>   };
>   // Edges 0 to 3 around the bottom, 4 to 7 up, 8 to 11 around the top.
>   for (std::uint32_t k = 0; k < 4; ++k) {
>     line(k, (k + 1) % 4);
>   }
>   for (std::uint32_t k = 0; k < 4; ++k) {
>     line(k, k + 4);
>   }
>   for (std::uint32_t k = 0; k < 4; ++k) {
>     fg::brep::BSplineCurve rim;
>     rim.degree = degree;
>     for (std::uint32_t i = 0; i < n; ++i) {
>       const std::uint32_t j = n - 1 - i;
>       rim.points.push_back(top.points[k == 0   ? i * n
>                                       : k == 1 ? (n - 1) * n + i
>                                       : k == 2 ? j * n + n - 1
>                                                : j]);
>     }
>     rim.knots = top.knots_u;
>     if (k >= 2) {
>       for (std::size_t i = 0; i < rim.knots.size(); ++i) {
>         rim.knots[i] = 1.0 - top.knots_u[top.knots_u.size() - 1 - i];
>       }
>     }
>     fg::brep::Curve c;
>     c.kind = fg::brep::CurveKind::BSpline;
>     c.spline = static_cast<std::uint32_t>(m.splines.size());
>     m.splines.push_back(rim);
>     edge(c, k + 4, (k + 1) % 4 + 4, 1.0);
>   }
>   const auto face = [&](const Surface& s, bool same, std::vector<fg::brep::CoEdge> loop) {
>     Face f;
>     f.surface = static_cast<std::uint32_t>(m.surfaces.size());
>     f.same_sense = same;
>     f.loops.push_back({std::move(loop), fg::brep::kNoIndex});
>     m.surfaces.push_back(s);
>     m.faces.push_back(f);
>   };
>   Surface flat;
>   flat.kind = SurfaceKind::Plane;
>   flat.frame = {{0.0, 0.0, kDeep}, {0.0, 1.0, 0.0}, {1.0, 0.0, 0.0}, {0.0, 0.0, -1.0}};
>   face(flat, true, {{3, true}, {2, true}, {1, true}, {0, true}});
>   for (std::uint32_t k = 0; k < 4; ++k) {
>     const Vec3 along = m.curves[k].frame.x;
>     flat.frame = {m.vertices[k].point, along, {0.0, 0.0, 1.0}, cross(along, Vec3{0.0, 0.0, 1.0})};
>     face(flat, true, {{k, false}, {(k + 1) % 4 + 4, false}, {k + 8, true}, {k + 4, true}});
>   }
>   if (turned) {
>     // The same surface with u and v changed over, so that its normal points down.
>     BSplineSurface& t = m.spline_surfaces[0];
>     for (std::uint32_t i = 0; i < n; ++i) {
>       for (std::uint32_t j = 0; j < n; ++j) {
>         t.points[i * n + j] = top.points[j * n + i];
>       }
>     }
>   }
>   Surface wavy;
>   wavy.kind = SurfaceKind::BSpline;
>   wavy.spline = 0;
>   face(wavy, !turned, {{8, false}, {9, false}, {10, false}, {11, false}});
>   m.solids.resize(1);
>   m.solids[0].shells.resize(1);
>   m.solids[0].shells[0].faces = {0, 1, 2, 3, 4, 5};
>   return m;
> }
>
> TEST(Patch, ASolidWithAWavyTopAgreesWithBruteForce) {
>   std::mt19937_64 rng(kPatchSeed + 3);
>   const int blocks = full_tier() ? 24 : 6;
>   const int points = full_tier() ? 2000 : 300;
>   int asked = 0;
>   int open = 0;
>   double widest = 0.0;
>   for (int round = 0; round < blocks; ++round) {
>     SCOPED_TRACE(round);
>     const auto degree = static_cast<std::uint32_t>(2 + round % 3);
>     Model m = wavy_block(rng, degree, round % 2 == 0 ? 2.0 : 5.0, round % 4 >= 2);
>     fg::Diagnostics diagnostics;
>     const fg::brep::ModelCheck checked = fg::brep::check(m, 1e-9, diagnostics);
>     ASSERT_TRUE(m.solids[0].shells[0].closed);
>     ASSERT_LE(checked.measured_tolerance, 1e-9);
>     const auto set = FaceSet::build(m, 0, checked.measured_tolerance, diagnostics);
>     ASSERT_EQ(diagnostics.items().size(), 0U) << diagnostics.items()[0].message;
>     ASSERT_EQ(set->info().freeform, 1U);
>     PatchSurface top;
>     ASSERT_EQ(fg::brep::patches_of(m, m.faces[5], top), nullptr);
>     const auto height = [&](double x, double y) {
>       const bool turned = round % 4 >= 2;
>       return by_definition(m.spline_surfaces[0], (turned ? y : x) / kWide, (turned ? x : y) / kWide)
>           .z;
>     };
>     const int n = 60;
>     std::vector<Vec3> grid;
>     for (int i = 0; i <= n; ++i) {
>       for (int j = 0; j <= n; ++j) {
>         grid.push_back(point_at(top, static_cast<double>(i) / n, static_cast<double>(j) / n).at);
>       }
>     }
>     for (int i = 0; i < points; ++i) {
>       Vec3 p{draw(rng, -5.0, 25.0), draw(rng, -5.0, 25.0), draw(rng, -10.0, 10.0)};
>       if (i % 4 == 0) {
>         p = grid[rng() % grid.size()] + draw(rng, -0.01, 0.01) * Vec3{0.1, 0.2, 0.97};
>       }
>       // The top by brute force. A wall or the bottom counts where p stands square to it. The way
>       // to the rest of their outline ends on the top or on one of the straight edges.
>       double slow = brute(top, grid, n, p);
>       const double x = std::clamp(p.x, 0.0, kWide);
>       const double y = std::clamp(p.y, 0.0, kWide);
>       slow = std::min(slow, fg::norm(p - Vec3{x, y, kDeep}));
>       for (const double side : {0.0, kWide}) {
>         const double low_x = std::clamp(p.z, kDeep, height(side, y));
>         const double low_y = std::clamp(p.z, kDeep, height(x, side));
>         slow = std::min(slow, fg::norm(p - Vec3{side, y, low_x}));
>         slow = std::min(slow, fg::norm(p - Vec3{x, side, low_y}));
>       }
>       const bool in = p.x == x && p.y == y && p.z > kDeep && p.z < height(x, y);
>       const double truth = in ? -slow : slow;
>       const FaceSetSample s = set->eval(p);
>       ASSERT_TRUE(s.lower_ok && s.upper_ok)
>           << p.x << " " << p.y << " " << p.z << ": " << s.value.lo() << " " << s.value.hi()
>           << " clear " << s.clear << " face " << s.face << " bound only " << set->info().bound_only
>           << " true " << truth;
>       ASSERT_LE(s.value.lo(), truth + 1e-9) << p.x << " " << p.y << " " << p.z;
>       ASSERT_GE(s.value.hi(), truth - 1e-9) << p.x << " " << p.y << " " << p.z;
>       const bool certain = s.value.lo() > 0.0 || s.value.hi() < 0.0;
>       open += !certain && slow > 1e-4 ? 1 : 0;
>       widest = std::max(widest, certain ? s.value.hi() - s.value.lo() : 0.0);
>       ++asked;
>     }
>   }
>   std::printf(
>       "[ measured ] %d points on %d blocks with a wavy top: side open at %d, widest answer "
>       "%.3g mm\n",
>       asked, blocks, open, widest);
>   EXPECT_EQ(open, 0);
>   EXPECT_LE(widest, 1e-3);
> }
>
> // The crossings of a ray with a wavy surface, against the places where the ray passes through its
> // height, looked for in many small steps.
> TEST(Patch, TheCrossingsOfARayAreCountedAndCertain) {
>   std::mt19937_64 rng(kPatchSeed + 5);
>   const int blocks = full_tier() ? 24 : 6;
>   const int rays = full_tier() ? 4000 : 400;
>   int asked = 0;
>   int unsure = 0;
>   int many = 0;
>   for (int round = 0; round < blocks; ++round) {
>     SCOPED_TRACE(round);
>     const auto degree = static_cast<std::uint32_t>(2 + round % 3);
>     const bool turned = round % 4 >= 2;
>     const Model m = wavy_block(rng, degree, round % 2 == 0 ? 2.0 : 8.0, turned);
>     PatchSurface top;
>     ASSERT_EQ(fg::brep::patches_of(m, m.faces[5], top), nullptr);
>     PatchFace face;
>     ASSERT_EQ(face.build(top, turned ? -1.0 : 1.0, {}, 0.0), nullptr);
>     const auto above = [&](Vec3 q) {
>       const double u = std::clamp((turned ? q.y : q.x) / kWide, 0.0, 1.0);
>       const double v = std::clamp((turned ? q.x : q.y) / kWide, 0.0, 1.0);
>       return q.z - by_definition(m.spline_surfaces[0], u, v).z;
>     };
>     for (int i = 0; i < rays; ++i) {
>       // From anywhere, through a place over the surface. Half of the rays are shallow.
>       const Vec3 p{draw(rng, -10.0, 30.0), draw(rng, -10.0, 30.0), draw(rng, -10.0, 10.0)};
>       const Vec3 to{draw(rng, 1.0, 19.0), draw(rng, 1.0, 19.0), draw(rng, -2.0, 2.0)};
>       Vec3 way = to - p;
>       way.z *= i % 2 == 0 ? 1.0 : 0.1;
>       way = way / fg::norm(way);
>       // The part of the ray that is over the surface.
>       double t0 = 0.0;
>       double t1 = 100.0;
>       for (const auto& [at, w] : {std::pair{p.x, way.x}, std::pair{p.y, way.y}}) {
>         t0 = std::max(t0, std::min((0.0 - at) / w, (kWide - at) / w));
>         t1 = std::min(t1, std::max((0.0 - at) / w, (kWide - at) / w));
>       }
>       std::vector<std::pair<double, int>> slow;  // where, and +1 when it goes up
>       bool close = false;                        // two crossings may hide in one step
>       if (t0 < t1) {
>         const int steps = 600;
>         double before = above(p + t0 * way);
>         double slope = 0.0;
>         for (int k = 1; k <= steps; ++k) {
>           const double here = above(p + (t0 + (t1 - t0) * k / steps) * way);
>           close = close || (slope * (here - before) < 0.0 && std::fabs(here) < 1e-2);
>           slope = here - before;
>           if ((here > 0.0) != (before > 0.0)) {
>             slow.emplace_back(t0 + (t1 - t0) * (k - 0.5) / steps, here > 0.0 ? 1 : -1);
>           }
>           before = here;
>         }
>       }
>       ++asked;
>       std::vector<fg::brep::PatchCrossing> found;
>       if (!face.crossings(p, way, 1e-9, found)) {
>         ++unsure;
>         continue;
>       }
>       if (close) {
>         continue;
>       }
>       std::sort(found.begin(), found.end(), [](const auto& a, const auto& b) { return a.t < b.t; });
>       ASSERT_EQ(found.size(), slow.size()) << i;
>       many += found.size() >= 2 ? 1 : 0;
>       for (std::size_t k = 0; k < found.size(); ++k) {
>         ASSERT_NEAR(found[k].t, slow[k].first, (t1 - t0) / 600) << i;
>         ASSERT_NEAR(above(found[k].at), 0.0, 1e-9) << i;
>         // The surface's own normal points up, or down when u and v are changed over.
>         ASSERT_EQ(found[k].side, turned ? -slow[k].second : slow[k].second) << i;
>       }
>     }
>   }
>   std::printf(
>       "[ measured ] %d rays against wavy surfaces: %d not certain, %d with two or more "
>       "crossings\n",
>       asked, unsure, many);
>   EXPECT_LE(50 * unsure, asked);
>   EXPECT_GE(many, asked / 50);
> }
>
> // A dome turned from an arc that meets the axis at a slant: its top has a small dimple, or a small
> // tip. The surface shrinks to a point there and has no normal of its own. From inside, the bottom
> // of the dimple is the nearest place for everything near the axis.
> TEST(Patch, TheTopOfADomeDoesNotGuessASide) {
>   std::mt19937_64 rng(kPatchSeed + 8);
>   const int points = full_tier() ? 20000 : 1500;
>   int asked = 0;
>   for (const double off : {0.7, 0.05, -0.05, -0.7}) {
>     for (const bool moved : {false, true}) {
>       SCOPED_TRACE(off);
>       const double radius = 5.7;
>       const double rim = off + radius;
>       const double high = std::sqrt(radius * radius - off * off);
>       const Vec3 at = moved ? Vec3{31.7, -12.3, 44.1} : Vec3{};
>       Model m;
>       fg::brep::Curve circle;
>       circle.kind = fg::brep::CurveKind::Circle;
>       circle.frame.origin = at;
>       circle.params[0] = rim;
>       fg::brep::Curve arc = circle;
>       arc.frame = {at + Vec3{off, 0.0, 0.0}, Vec3{1.0, 0.0, 0.0}, Vec3{0.0, 0.0, 1.0},
>                    Vec3{0.0, -1.0, 0.0}};
>       arc.params[0] = radius;
>       m.curves = {circle, arc};
>       m.vertices.resize(2);
>       m.vertices[0].point = at + Vec3{rim, 0.0, 0.0};
>       m.vertices[1].point = at + Vec3{0.0, 0.0, high};
>       m.edges.resize(2);
>       m.edges[0].curve = 0;
>       m.edges[0].v0 = m.edges[0].v1 = 0;
>       m.edges[0].t1 = 2.0 * kPi;
>       m.edges[1].curve = 1;
>       m.edges[1].v0 = 0;
>       m.edges[1].v1 = 1;
>       m.edges[1].t1 = std::atan2(high, -off);
>       m.surfaces.resize(2);
>       m.surfaces[0].kind = SurfaceKind::Revolution;
>       m.surfaces[0].frame.origin = at;
>       m.surfaces[0].curve = 1;
>       m.surfaces[1].kind = SurfaceKind::Plane;
>       m.surfaces[1].frame = {at, Vec3{1.0, 0.0, 0.0}, Vec3{0.0, -1.0, 0.0}, Vec3{0.0, 0.0, -1.0}};
>       m.faces.resize(2);
>       m.faces[0].surface = 0;
>       m.faces[0].loops.resize(1);
>       m.faces[0].loops[0].coedges = {{0, false}, {1, false}, {1, true}};
>       m.faces[1].surface = 1;
>       m.faces[1].loops.resize(1);
>       m.faces[1].loops[0].coedges = {{0, true}};
>       m.solids.resize(1);
>       m.solids[0].shells.resize(1);
>       m.solids[0].shells[0].faces = {0, 1};
>       fg::Diagnostics diagnostics;
>       const fg::brep::ModelCheck checked = fg::brep::check(m, 1e-9, diagnostics);
>       ASSERT_TRUE(m.solids[0].shells[0].closed);
>       const auto set = FaceSet::build(m, 0, checked.measured_tolerance, diagnostics);
>       ASSERT_EQ(set->info().exact, 2U);
>       EXPECT_EQ(diagnostics.items().size(), 0U) << diagnostics.items()[0].message;
>       EXPECT_FALSE(set->info().crossing);
>       for (int i = 0; i < points; ++i) {
>         const double across = i % 3 == 0 ? 0.0 : draw(rng, 0.0, 1.2);
>         const double turn = draw(rng, 0.0, 2.0 * kPi);
>         const double z = draw(rng, 0.1, high + 3.0);
>         const double to_arc = std::hypot(across - off, z) - radius;
>         const FaceSetSample s =
>             set->eval(at + Vec3{across * std::cos(turn), across * std::sin(turn), z});
>         ++asked;
>         if (std::fabs(to_arc) < 1e-3) {
>           continue;
>         }
>         ASSERT_TRUE(s.lower_ok && s.upper_ok) << across << " " << z;
>         ASSERT_EQ(s.value.lo() > 0.0, to_arc > 0.0) << across << " " << z;
>         ASSERT_EQ(s.value.hi() < 0.0, to_arc < 0.0) << across << " " << z;
>       }
>     }
>   }
>   std::printf("[ measured ] %d points around the axis of 8 domes\n", asked);
> }
>
> // ------------------------------------------------------------ surfaces that pass through
> // themselves
>
> // What a solid is compared with when its surface passes through itself: how many times the surface
> // goes around a point, and the boundary of the body as very many points. The body is where the
> // surface goes around at least once.
> struct Body {
>   std::function<int(Vec3)> around;
>   std::vector<Vec3> boundary;
>   double cover = 0.0;       // every place of the boundary has one of the points within this
>   std::vector<Vec3> inner;  // places of the surface that lie inside the body
> };
>
> double to_points(const std::vector<Vec3>& points, Vec3 p) {
>   double best = 1e300;
>   for (const Vec3& q : points) {
>     best = std::min(best, dot(p - q, p - q));
>   }
>   return std::sqrt(best);
> }
>
> void expect_body(const char* name, const FaceSet& set, const Body& body, bool pockets,
>                  std::mt19937_64& rng) {
>   const int count = full_tier() ? 20000 : 1500;
>   const fg::Box3 box = set.info().bounds;
>   const Vec3 size = box.hi - box.lo;
>   int two_sided = 0;
>   int one_sided = 0;
>   int none = 0;
>   int failures = 0;
>   const auto fail = [&](const char* what, Vec3 p, const FaceSetSample& s) {
>     if (++failures <= 5) {
>       ADD_FAILURE() << name << ": " << what << " at (" << p.x << ", " << p.y << ", " << p.z
>                     << "): value [" << s.value.lo() << ", " << s.value.hi() << "] " << s.lower_ok
>                     << s.upper_ok << ", the surface goes around it " << body.around(p)
>                     << " times, the boundary is " << to_points(body.boundary, p) << " away";
>     }
>   };
>   for (int i = 0; i < count; ++i) {
>     const Vec3 p{box.lo.x + size.x * draw(rng, -0.2, 1.2), box.lo.y + size.y * draw(rng, -0.2, 1.2),
>                  box.lo.z + size.z * draw(rng, -0.2, 1.2)};
>     const FaceSetSample s = set.eval(p);
>     const int around = body.around(p);
>     const double far = to_points(body.boundary, p);
>     if (around < 0) {
>       // Wrapped the wrong way round: no side is right.
>       none += 1;
>       if ((s.lower_ok || s.upper_ok) && s.clear > 1e-3) {
>         fail("a side", p, s);
>       }
>       continue;
>     }
>     if (s.clear > 1e-6 &&
>         !(around > 0 ? s.upper_ok && s.value.hi() < 0.0 : s.lower_ok && s.value.lo() > 0.0)) {
>       fail("not the right side", p, s);
>     }
>     const double lo = around > 0 ? -s.value.hi() : s.value.lo();
>     const double hi = around > 0 ? -s.value.lo() : s.value.hi();
>     if (lo > far + 1e-9) {
>       fail("farther than the boundary", p, s);
>     }
>     if (s.lower_ok && s.upper_ok) {
>       ++two_sided;
>       if (hi < far - body.cover) {
>         fail("nearer than the boundary", p, s);
>       }
>     } else {
>       ++one_sided;
>       if (around == 0 && !pockets) {
>         fail("outside, and no full answer", p, s);
>       }
>       if (s.has_closest) {
>         fail("a nearest point that is not on the boundary", p, s);
>       }
>     }
>   }
>   // On the surface: a full answer where it is the boundary, and an end above where it is inside.
>   int on = 0;
>   for (int i = 0; i < 200; ++i) {
>     const FaceSetSample s = set.eval(body.boundary[rng() % body.boundary.size()]);
>     on += s.lower_ok && s.upper_ok && s.value.lo() > -1e-5 && s.value.hi() < 1e-5 ? 1 : 0;
>     if (!body.inner.empty()) {
>       const Vec3 q = body.inner[rng() % body.inner.size()];
>       const FaceSetSample in = set.eval(q);
>       if (in.lower_ok || in.has_closest || !in.upper_ok || in.value.hi() > 1e-5) {
>         fail("a surface inside the body", q, in);
>       }
>     }
>   }
>   EXPECT_GE(on, 190) << name;  // an edge of the body has no one side on either side of it
>   EXPECT_EQ(failures, 0) << name;
>   EXPECT_GT(two_sided, pockets ? 0 : count / 2) << name;  // a pocket may be most of the box
>   std::printf(
>       "[ measured ] %s: %d points, %d with a full answer, %d at least so far, %d where the surface "
>       "is inside out\n",
>       name, count, two_sided, one_sided, none);
> }
>
> // The block's wavy top dips through its bottom. Below the bottom the surface is inside out.
> TEST(Patch, ATopThatDipsThroughTheBottomLeavesAPocketWithoutASide) {
>   std::mt19937_64 rng(kPatchSeed + 4);
>   for (const double dip : {-30.0, -60.0, -200.0}) {
>     SCOPED_TRACE(dip);
>     Model m = wavy_block(rng, 3, 1.0, false);
>     BSplineSurface& top = m.spline_surfaces[0];
>     top.points[top.rows * 3 + 3].z = dip;
>     fg::Diagnostics diagnostics;
>     const fg::brep::ModelCheck checked = fg::brep::check(m, 1e-9, diagnostics);
>     ASSERT_TRUE(m.solids[0].shells[0].closed);
>     const auto set = FaceSet::build(m, 0, checked.measured_tolerance, diagnostics);
>     EXPECT_TRUE(set->info().crossing);
>     EXPECT_TRUE(set->info().closed);
>     EXPECT_EQ(diagnostics.total(fg::Severity::Error), 0U);
>     ASSERT_GE(diagnostics.items().size(), 1U);
>     EXPECT_EQ(diagnostics.items().back().code, "face_set.crossing");
>     const auto height = [&](double x, double y) {
>       return by_definition(m.spline_surfaces[0], x / kWide, y / kWide).z;
>     };
>     Body body;
>     body.around = [&](Vec3 p) {
>       if (p.x < 0.0 || p.x > kWide || p.y < 0.0 || p.y > kWide) {
>         return 0;
>       }
>       const double z = height(p.x, p.y);
>       return p.z > kDeep && p.z < z ? 1 : (p.z < kDeep && p.z > z ? -1 : 0);
>     };
>     // The top where it is above the bottom, the bottom under it, and the walls between them. Where
>     // the top is steep its points are far apart, so there are more of them.
>     const int n = 160;
>     double before = 0.0;
>     for (int i = 0; i <= n; ++i) {
>       for (int j = 0; j <= n; ++j) {
>         const double x = kWide * i / n;
>         const double y = kWide * j / n;
>         const double z = height(x, y);
>         if (z > kDeep) {
>           body.boundary.push_back({x, y, kDeep});
>           const int steps =
>               1 + (i > 0 && j > 0 ? static_cast<int>(8.0 * std::fabs(z - before)) : 0);
>           for (int k = 0; k < steps; ++k) {
>             const double back = y - kWide / n * k / steps;
>             if (height(x, back) > kDeep) {
>               body.boundary.push_back({x, back, height(x, back)});
>             }
>           }
>           if (i == 0 || j == 0 || i == n || j == n) {
>             for (double up = kDeep; up < z; up += kWide / n) {
>               body.boundary.push_back({x, y, up});
>             }
>           }
>         }
>         before = z;
>       }
>     }
>     body.cover = dip < -100.0 ? 1.0 : 0.5;
>     expect_body("a top that dips through the bottom", *set, body, true, rng);
>   }
> }
>
> // The box of box.stp and a copy of it moved by `by`, in one shell: exact faces only.
> Model two_boxes(const Vec3& by) {
>   Model m = import_step("box.stp").parts.at(0).model;
>   const Model other = m;
>   const auto ns = static_cast<std::uint32_t>(m.surfaces.size());
>   const auto nc = static_cast<std::uint32_t>(m.curves.size());
>   const auto nv = static_cast<std::uint32_t>(m.vertices.size());
>   const auto ne = static_cast<std::uint32_t>(m.edges.size());
>   for (Surface s : other.surfaces) {
>     s.frame.origin = s.frame.origin + by;
>     m.surfaces.push_back(s);
>   }
>   for (fg::brep::Curve c : other.curves) {
>     c.frame.origin = c.frame.origin + by;
>     m.curves.push_back(c);
>   }
>   for (fg::brep::Vertex v : other.vertices) {
>     v.point = v.point + by;
>     m.vertices.push_back(v);
>   }
>   for (fg::brep::Edge e : other.edges) {
>     e.curve += nc;
>     e.v0 += nv;
>     e.v1 += nv;
>     m.edges.push_back(e);
>   }
>   for (const std::uint32_t k : other.solids.at(0).shells.at(0).faces) {
>     Face f = other.faces[k];
>     f.surface += ns;
>     for (fg::brep::Loop& loop : f.loops) {
>       for (fg::brep::CoEdge& ce : loop.coedges) ce.edge += ne;
>       if (loop.vertex != fg::brep::kNoIndex) loop.vertex += nv;
>     }
>     m.solids[0].shells[0].faces.push_back(static_cast<std::uint32_t>(m.faces.size()));
>     m.faces.push_back(f);
>   }
>   return m;
> }
>
> // The overlap check on every solid (plans/P6.md, item 4): solids with exact faces alone that
> // overlap or touch themselves are found when every solid is checked, as the default does, and
> // not when only solids with freeform faces are, the way before.
> TEST(Patch, ExactSolidsThatOverlapOrTouchThemselvesAreFoundWhenEverySolidIsChecked) {
>   const struct {
>     const char* name;
>     Vec3 by;
>   } cases[] = {{"overlapping by half", {20.0, 10.0, 4.0}},
>                {"overlapping by a sliver", {39.9, 0.0, 0.0}},
>                {"touching along part of a face", {40.0, 15.0, 0.0}}};
>   for (const auto& c : cases) {
>     SCOPED_TRACE(c.name);
>     Model m = two_boxes(c.by);
>     fg::Diagnostics diagnostics;
>     const fg::brep::ModelCheck checked = fg::brep::check(m, 1e-9, diagnostics);
>     ASSERT_TRUE(m.solids[0].shells[0].closed);
>     fg::brep::FaceSetOptions freeform;
>     freeform.overlap = fg::brep::OverlapCheck::Freeform;
>     const auto before = FaceSet::build(m, 0, checked.measured_tolerance, diagnostics, freeform);
>     EXPECT_FALSE(before->info().crossing);
>     const auto all = FaceSet::build(m, 0, checked.measured_tolerance, diagnostics);
>     EXPECT_TRUE(all->info().crossing);
>     EXPECT_EQ(diagnostics.items().back().code, "face_set.crossing");
>   }
>   // One box alone, and the box moved apart from itself, are no crossing.
>   for (const Vec3 by : {Vec3{0.0, 0.0, 100.0}}) {
>     Model m = two_boxes(by);
>     fg::Diagnostics diagnostics;
>     const fg::brep::ModelCheck checked = fg::brep::check(m, 1e-9, diagnostics);
>     EXPECT_FALSE(FaceSet::build(m, 0, checked.measured_tolerance, diagnostics)->info().crossing);
>   }
>   const Model one = import_step("box.stp").parts.at(0).model;
>   fg::Diagnostics diagnostics;
>   EXPECT_FALSE(FaceSet::build(one, 0, 1e-9, diagnostics)->info().crossing);
> }
>
> // Two pieces in one shell that overlap, as the turns of a tight coil do. They are one body.
> TEST(Patch, PiecesThatOverlapAreOneBody) {
>   std::mt19937_64 rng(kPatchSeed + 6);
>   const int rounds = full_tier() ? 6 : 2;
>   for (int round = 0; round < rounds; ++round) {
>     SCOPED_TRACE(round);
>     // The second block stands in the first one, moved by this much.
>     const Vec3 by{draw(rng, 6.0, 12.0), draw(rng, -9.0, -5.0), draw(rng, -1.5, 1.5)};
>     Model m = wavy_block(rng, 3, 2.0, round % 2 == 1);
>     Model other = wavy_block(rng, 2, 2.0, false);
>     const BSplineSurface tops[2] = {m.spline_surfaces[0], other.spline_surfaces[0]};
>     const bool turned = round % 2 == 1;
>     for (Vec3& q : other.spline_surfaces[0].points) {
>       q = q + by;
>     }
>     for (Vec3& q : other.splines[0].points) {
>       q = q + by;
>     }
>     for (std::size_t k = 1; k < other.splines.size(); ++k) {
>       for (Vec3& q : other.splines[k].points) {
>         q = q + by;
>       }
>     }
>     for (Surface& s : other.surfaces) {
>       s.frame.origin = s.frame.origin + by;
>       s.spline = s.kind == SurfaceKind::BSpline ? 1 : s.spline;
>       m.surfaces.push_back(s);
>     }
>     const auto from = [](const auto& list, std::size_t own) {
>       return static_cast<std::uint32_t>(list.size() - own);
>     };
>     for (fg::brep::Curve& c : other.curves) {
>       c.frame.origin = c.frame.origin + by;
>       c.spline += c.kind == fg::brep::CurveKind::BSpline ? from(m.splines, 0) : 0U;
>       m.curves.push_back(c);
>     }
>     m.splines.insert(m.splines.end(), other.splines.begin(), other.splines.end());
>     m.spline_surfaces.push_back(other.spline_surfaces[0]);
>     const std::uint32_t curves = from(m.curves, other.curves.size());
>     const std::uint32_t vertices = from(m.vertices, 0);
>     const std::uint32_t edges = from(m.edges, 0);
>     for (fg::brep::Vertex& v : other.vertices) {
>       v.point = v.point + by;
>       m.vertices.push_back(v);
>     }
>     for (fg::brep::Edge& e : other.edges) {
>       e.curve += curves;
>       e.v0 += vertices;
>       e.v1 += vertices;
>       m.edges.push_back(e);
>     }
>     const std::uint32_t surfaces = from(m.surfaces, other.surfaces.size());
>     for (Face& f : other.faces) {
>       f.surface += surfaces;
>       for (fg::brep::CoEdge& ce : f.loops[0].coedges) {
>         ce.edge += edges;
>       }
>       m.solids[0].shells[0].faces.push_back(static_cast<std::uint32_t>(m.faces.size()));
>       m.faces.push_back(f);
>     }
>     fg::Diagnostics diagnostics;
>     const fg::brep::ModelCheck checked = fg::brep::check(m, 1e-9, diagnostics);
>     ASSERT_TRUE(m.solids[0].shells[0].closed);
>     ASSERT_LE(checked.measured_tolerance, 1e-9);
>     const auto set = FaceSet::build(m, 0, checked.measured_tolerance, diagnostics);
>     EXPECT_TRUE(set->info().crossing);
>     EXPECT_TRUE(set->info().closed);
>     EXPECT_EQ(set->info().exact, set->info().faces);
>     EXPECT_EQ(diagnostics.total(fg::Severity::Error), 0U);
>
>     const auto height = [&](int k, double x, double y) {
>       const bool over = k == 0 && turned;
>       return by_definition(tops[k], (over ? y : x) / kWide, (over ? x : y) / kWide).z;
>     };
>     const auto in = [&](int k, Vec3 p) {
>       p = k == 1 ? p - by : p;
>       return p.x > 0.0 && p.x < kWide && p.y > 0.0 && p.y < kWide && p.z > kDeep &&
>              p.z < height(k, p.x, p.y);
>     };
>     Body body;
>     body.around = [&](Vec3 p) { return (in(0, p) ? 1 : 0) + (in(1, p) ? 1 : 0); };
>     const int n = 120;
>     for (const int k : {0, 1}) {
>       const auto add = [&](double x, double y, double z) {
>         const Vec3 q = Vec3{x, y, z} + (k == 1 ? by : Vec3{});
>         (in(1 - k, q) ? body.inner : body.boundary).push_back(q);
>       };
>       for (int i = 0; i <= n; ++i) {
>         for (int j = 0; j <= n; ++j) {
>           const double x = kWide * i / n;
>           const double y = kWide * j / n;
>           const double z = height(k, x, y);
>           add(x, y, kDeep);
>           add(x, y, z);
>           if (i == 0 || j == 0 || i == n || j == n) {
>             for (double up = kDeep; up < z; up += kWide / n) {
>               add(x, y, up);
>             }
>           }
>         }
>       }
>     }
>     body.cover = 0.5;
>     expect_body("two blocks that overlap", *set, body, false, rng);
>   }
> }
>
> // ------------------------------------------------------------------- solids with an exact twin
>
> enum class As { Swept, Splines };
>
> // Writes a surface again as a freeform one. Planes become B-spline surfaces whose parameters run
> // unevenly. With As::Splines, the swept surfaces are written as B-spline surfaces as well.
> void rewrite(Model& m, Face& face, As as, std::mt19937_64& rng) {
>   const Surface old = m.surfaces[face.surface];
>   const fg::Frame3& f = old.frame;
>   Surface s;
>   s.source = old.source;
>   fg::brep::Curve c;
>   if (old.kind == SurfaceKind::Plane) {
>     double far = 1.0;
>     for (const fg::brep::Loop& loop : face.loops) {
>       for (const fg::brep::CoEdge& ce : loop.coedges) {
>         for (int k = 0; k <= 16; ++k) {
>           const fg::brep::Edge& e = m.edges[ce.edge];
>           Vec3 p;
>           if (point_on(m, e, e.t0 + (e.t1 - e.t0) * k / 16, p)) {
>             far = std::max(far, fg::norm(p - f.origin));
>           }
>         }
>       }
>     }
>     const std::uint32_t degree = as == As::Swept ? 1 : 3;
>     BSplineSurface b;
>     b.degree_u = b.degree_v = degree;
>     b.rows = degree + 1;
>     const double uneven = degree == 3 ? draw(rng, -0.1, 0.1) : 0.0;
>     for (std::uint32_t i = 0; i <= degree; ++i) {
>       for (std::uint32_t j = 0; j <= degree; ++j) {
>         const double x = 2.0 * i / degree - 1.0 + (i == 1 && degree == 3 ? uneven : 0.0);
>         const double y = 2.0 * j / degree - 1.0 + (j == 1 && i == 2 ? uneven : 0.0);
>         b.points.push_back(f.origin + (1.1 * far * x) * f.x + (1.1 * far * y) * f.y);
>       }
>     }
>     b.knots_u.assign(degree + 1, 0.0);
>     b.knots_u.resize(2 * degree + 2, 1.0);
>     b.knots_v = b.knots_u;
>     s.kind = SurfaceKind::BSpline;
>     s.spline = static_cast<std::uint32_t>(m.spline_surfaces.size());
>     m.spline_surfaces.push_back(b);
>     face.surface = static_cast<std::uint32_t>(m.surfaces.size());
>     m.surfaces.push_back(s);
>     return;
>   }
>   s.kind = SurfaceKind::Revolution;
>   s.frame = f;
>   if (old.kind == SurfaceKind::Cylinder) {
>     if (rng() % 2 == 0) {
>       s.kind = SurfaceKind::Extrusion;
>       c.kind = fg::brep::CurveKind::Circle;
>       c.frame = f;
>       c.params[0] = old.params[0];
>     } else {
>       c.kind = fg::brep::CurveKind::Line;
>       c.frame = {f.origin + old.params[0] * f.x, f.z, f.x, f.y};
>     }
>   } else if (old.kind == SurfaceKind::Cone) {
>     c.kind = fg::brep::CurveKind::Line;
>     const Vec3 way = std::sin(old.params[1]) * f.x + std::cos(old.params[1]) * f.z;
>     c.frame = {f.origin + old.params[0] * f.x, way, f.y, cross(way, f.y)};
>   } else if (old.kind == SurfaceKind::Torus) {
>     c.kind = fg::brep::CurveKind::Circle;
>     c.frame = {f.origin + old.params[0] * f.x, f.x, f.z, -f.y};
>     c.params[0] = old.params[1];
>   } else {
>     // Half a circle from the south pole to the north pole.
>     c.kind = fg::brep::CurveKind::BSpline;
>     c.spline = static_cast<std::uint32_t>(m.splines.size());
>     const double r = old.params[0];
>     fg::brep::BSplineCurve half;
>     half.degree = 2;
>     half.points = {f.origin - r * f.z, f.origin - r * f.z + r * f.x, f.origin + r * f.x,
>                    f.origin + r * f.x + r * f.z, f.origin + r * f.z};
>     half.weights = {1.0, std::sqrt(0.5), 1.0, std::sqrt(0.5), 1.0};
>     half.knots = {0.0, 0.0, 0.0, 1.0, 1.0, 2.0, 2.0, 2.0};
>     m.splines.push_back(half);
>   }
>   s.curve = static_cast<std::uint32_t>(m.curves.size());
>   m.curves.push_back(c);
>   face.surface = static_cast<std::uint32_t>(m.surfaces.size());
>   m.surfaces.push_back(s);
>   if (as == As::Swept) {
>     return;
>   }
>   PatchSurface p;
>   ASSERT_EQ(fg::brep::patches_of(m, face, p), nullptr);
>   BSplineSurface b;
>   b.degree_u = static_cast<std::uint32_t>(p.du);
>   b.degree_v = static_cast<std::uint32_t>(p.dv);
>   const std::size_t nu = p.ku.size() - 1;
>   const std::size_t nv = p.kv.size() - 1;
>   const std::size_t du = b.degree_u;
>   const std::size_t dv = b.degree_v;
>   b.rows = static_cast<std::uint32_t>(nu * du + 1);
>   for (std::size_t i = 0; i <= nu * du; ++i) {
>     for (std::size_t j = 0; j <= nv * dv; ++j) {
>       const std::size_t a = std::min(i / du, nu - 1);
>       const std::size_t d = std::min(j / dv, nv - 1);
>       const Control& q =
>           p.points[(a * nv + d) * (du + 1) * (dv + 1) + (i - a * du) * (dv + 1) + (j - d * dv)];
>       b.points.push_back({q.x / q.w, q.y / q.w, q.z / q.w});
>       b.weights.push_back(q.w);
>     }
>   }
>   const auto knots = [](const std::vector<double>& cuts, std::size_t degree) {
>     std::vector<double> out{cuts.front()};
>     for (const double k : cuts) {
>       out.insert(out.end(), degree, k);
>     }
>     out.push_back(cuts.back());
>     return out;
>   };
>   b.knots_u = knots(p.ku, du);
>   b.knots_v = knots(p.kv, dv);
>   Surface spline;
>   spline.kind = SurfaceKind::BSpline;
>   spline.spline = static_cast<std::uint32_t>(m.spline_surfaces.size());
>   spline.source = old.source;
>   m.spline_surfaces.push_back(b);
>   m.surfaces.back() = spline;
> }
>
> // The bricks of a solid with freeform faces, held against its exact twin: every answer they certify
> // is within its bound of the twin's. The GPU builds the same bricks and gives the same bits.
> void expect_bricks(const std::string& name, const std::shared_ptr<const FaceSet>& set,
>                    const FaceSet& exact, const std::vector<Vec3>& points) {
>   fg::brep::BrickOptions options;
>   options.threads = std::max(1U, std::thread::hardware_concurrency());
>   const auto bricks = build_bricks(set, options);
>   ASSERT_NE(bricks, nullptr);
>   std::vector<brick::Answer> got(points.size());
>   evaluate(*bricks, points, got, options.threads);
>   std::size_t left = 0;
>   std::size_t beyond = 0;  // outside the cube of the bricks
>   std::size_t wrong = 0;
>   double used = 0.0;
>   double widest = 0.0;
>   for (std::size_t i = 0; i < points.size(); ++i) {
>     const brick::Answer& a = got[i];
>     if (a.state != brick::kCertified) {
>       ++(a.state == brick::kAskReference && a.face == brick::kOutsideCube ? beyond : left);
>       continue;
>     }
>     const fg::Interval d = exact.eval(points[i]).value;
>     const double value = a.value;
>     const double off = std::max({0.0, d.lo() - value, value - d.hi()});
>     widest = std::max(widest, static_cast<double>(a.bound));
>     used = std::max(used, off / (a.bound + bricks->slack));
>     if (off > a.bound + bricks->slack && ++wrong <= 5) {
>       ADD_FAILURE() << "at " << points[i].x << " " << points[i].y << " " << points[i].z
>                     << ": bricks " << value << " +- " << a.bound << ", exact " << d.mid();
>     }
>   }
>   EXPECT_LE(widest, 1e-3);
>   std::cout << "[ measured ] bricks of " << name << ": " << bricks->tables->pieces.size()
>             << " pieces, " << bricks->cells.size() << " cells, "
>             << 100.0 * static_cast<double>(left) / static_cast<double>(points.size() - beyond)
>             << "% left to the reference, used " << used << " of the bound\n";
>   std::string why;
>   double seconds = 0.0;
>   const auto card = fg::gpu::BrickEngine::build(*bricks->tables, seconds, why);
>   if (card == nullptr) {
>     return;  // no GPU here
>   }
>   fg::brep::Bricks there;
>   ASSERT_TRUE(card->copy(there, why)) << why;
>   const auto same = [](const auto& a, const auto& b) {
>     return a.size() == b.size() && std::memcmp(a.data(), b.data(), a.size() * sizeof(a[0])) == 0;
>   };
>   EXPECT_TRUE(same(bricks->cells, there.cells) && same(bricks->words, there.words));
>   std::vector<brick::Answer> back(points.size());
>   fg::gpu::BrickTimes times;
>   ASSERT_TRUE(card->evaluate(points, back, times, why)) << why;
>   EXPECT_TRUE(same(got, back));
> }
>
> class FreeformTwin : public testing::TestWithParam<const char*> {};
>
> // A solid is written again with freeform surfaces, all of them or half of them, and must give the
> // same distances as with its exact ones.
> TEST_P(FreeformTwin, GivesTheDistancesOfTheExactSolid) {
>   const fg::io::ImportResult r = import_step(GetParam());
>   ASSERT_EQ(r.parts.size(), 1U);
>   const double tolerance = r.parts[0].check.solids.at(0).measured_tolerance;
>   fg::Diagnostics quiet;
>   const auto exact = FaceSet::build(r.parts[0].model, 0, tolerance, quiet);
>   const fg::Box3 bounds = exact->info().bounds;
>   const Vec3 size = bounds.hi - bounds.lo;
>   const int points = full_tier() ? 20000 : 1500;
>   for (const As as : {As::Swept, As::Splines}) {
>     for (const bool half : {false, true}) {
>       SCOPED_TRACE((as == As::Swept ? "swept" : "splines") + std::string(half ? ", half" : ""));
>       std::mt19937_64 rng(kPatchSeed + 7);
>       Model m = r.parts[0].model;
>       for (std::size_t i = 0; i < m.faces.size(); ++i) {
>         if (!half || i % 2 == 0) {
>           rewrite(m, m.faces[i], as, rng);
>         }
>       }
>       fg::Diagnostics diagnostics;
>       const auto set = FaceSet::build(m, 0, tolerance, diagnostics);
>       for (const fg::Diagnostic& d : diagnostics.items()) {
>         ADD_FAILURE() << d.message;
>       }
>       ASSERT_EQ(set->info().exact, set->info().faces);
>       ASSERT_GT(set->info().freeform, 0U);
>       int open = 0;
>       int other_bits = 0;
>       double widest = 0.0;
>       std::vector<Vec3> asked;
>       for (int i = 0; i < points; ++i) {
>         Vec3 p{draw(rng, bounds.lo.x - 0.3 * size.x, bounds.hi.x + 0.3 * size.x),
>                draw(rng, bounds.lo.y - 0.3 * size.y, bounds.hi.y + 0.3 * size.y),
>                draw(rng, bounds.lo.z - 0.3 * size.z, bounds.hi.z + 0.3 * size.z)};
>         if (i % 3 == 0) {  // next to the surface
>           const FaceSetSample s = exact->eval(p);
>           p = s.closest.mid() + draw(rng, -0.02, 0.02) * s.gradient;
>         }
>         asked.push_back(p);
>         const FaceSetSample a = exact->eval(p);
>         const FaceSetSample b = set->eval(p);
>         ASSERT_TRUE(b.lower_ok && b.upper_ok);
>         // Both contain the true distance, so they must meet.
>         ASSERT_LE(b.value.lo(), a.value.hi() + 1e-9)
>             << p.x << " " << p.y << " " << p.z << " exact " << a.value.mid();
>         ASSERT_GE(b.value.hi(), a.value.lo() - 1e-9)
>             << p.x << " " << p.y << " " << p.z << " exact " << a.value.mid();
>         const double wide = b.value.hi() - b.value.lo();
>         const bool certain = b.value.lo() > 0.0 || b.value.hi() < 0.0;
>         open += !certain && (a.value.lo() > 1e-3 || a.value.hi() < -1e-3) ? 1 : 0;
>         widest = std::max(widest, certain ? wide - 4.0 * tolerance : 0.0);
>         const FaceSetSample slow = i % 8 == 0 ? set->eval(p, {false}) : b;
>         other_bits += slow.value == b.value && slow.face == b.face ? 0 : 1;
>       }
>       std::printf("[ measured ] %s, %s%s: side open at %d of %d points, widest answer %.3g mm\n",
>                   GetParam(), as == As::Swept ? "swept" : "splines", half ? ", half" : "", open,
>                   points, widest);
>       EXPECT_EQ(open, 0);
>       EXPECT_EQ(other_bits, 0);
>       EXPECT_LE(widest, 1e-3);
>       expect_bricks(GetParam(), set, *exact, asked);
>     }
>   }
> }
>
> INSTANTIATE_TEST_SUITE_P(Files, FreeformTwin,
>                          testing::Values("box.stp", "cylinder_seam.stp", "cylinder_seamless.stp",
>                                          "sphere_seam.stp", "sphere_vertex_loop.stp", "torus.stp",
>                                          "cone_frustum.stp", "cone_apex.stp", "cone_bare_apex.stp",
>                                          "cylinder_cut.stp", "cylinder_rounded.stp", "bracket.stp",
>                                          "box_void.stp", "wedge.stp", "sphere_cap.stp",
>                                          "cylinder_cross_hole.stp"),
>                          [](const testing::TestParamInfo<const char*>& info) {
>                            std::string name = info.param;
>                            name.resize(name.size() - 4);
>                            return name;
>                          });
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[As]] - `contains` [EXTRACTED]
- [[Body]] - `contains` [EXTRACTED]
- [[FreeformTwin]] - `contains` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[TEST()_25]] - `contains` [EXTRACTED]
- [[TEST_P()_2]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[alone()]] - `contains` [EXTRACTED]
- [[basis()_1]] - `contains` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_tree.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[brute()]] - `contains` [EXTRACTED]
- [[by_definition()_1]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[draw()_1]] - `contains` [EXTRACTED]
- [[expect_body()]] - `contains` [EXTRACTED]
- [[expect_bricks()]] - `contains` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[patch_pieces.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[rewrite()]] - `contains` [EXTRACTED]
- [[sheet()]] - `contains` [EXTRACTED]
- [[some_knots()]] - `contains` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[to_points()]] - `contains` [EXTRACTED]
- [[two_boxes()]] - `contains` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]
- [[wavy_block()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
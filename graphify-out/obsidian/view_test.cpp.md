---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# view_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/view_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp) · 704 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// The two new ways to form the surface (docs/specs/PHASE_1_5.md, step #8, marks 95 to 100): the
// direct view, judged pixel by pixel against rays that the reference follows, and the cache of
// surface points, judged against the field.
```

> [!abstract]- Full source (704 lines)
> ```cpp
> // The two new ways to form the surface (docs/specs/PHASE_1_5.md, step #8, marks 95 to 100): the
> // direct view, judged pixel by pixel against rays that the reference follows, and the cache of
> // surface points, judged against the field.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <iostream>
> #include <map>
> #include <memory>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/query/query.h"
> #include "fieldgeom/view/camera.h"
> #include "fieldgeom/view/cells.h"
> #include "fieldgeom/view/direct.h"
> #include "fieldgeom/view/witness.h"
>
> namespace {
>
> using fg::Vec3;
> using fg::graph::Graph;
> using fg::graph::Kind;
> using fg::graph::NodeId;
> namespace view = fg::view;
>
> struct Part {
>   std::string name;
>   std::shared_ptr<const fg::compile::Program> program;
>   std::unique_ptr<fg::eval::Evaluator> evaluator;
> };
>
> Part made(std::string name, const Graph& g, NodeId root) {
>   Part p;
>   p.name = std::move(name);
>   fg::compile::Compiled c = fg::compile::compile(g, root);
>   EXPECT_NE(c.program, nullptr) << p.name;
>   p.program = c.program;
>   if (p.program != nullptr) p.evaluator = fg::eval::make_reference_evaluator(p.program);
>   return p;
> }
>
> // A plate of 60 x 40 x 6 with a hole of 10 through it, its axis at (x, 0).
> Part plate(double x) {
>   Graph g;
>   const NodeId box = g.add(Kind::Box, {}, {60.0, 40.0, 6.0}, "plate");
>   const NodeId tool = g.add(Kind::Cylinder, {}, {10.0, 20.0}, "hole");
>   const NodeId placed = g.add(Kind::Transform, {tool}, {x, 0.0, 0.0});
>   return made("plate, hole at " + std::to_string(x), g, g.add(Kind::Difference, {box, placed}, {}));
> }
>
> // A block with a round pocket, a cone on top and a ball beside it.
> Part block() {
>   Graph g;
>   const NodeId box = g.add(Kind::Box, {}, {40.0, 30.0, 20.0});
>   const NodeId ball = g.add(Kind::Sphere, {}, {16.0});
>   const NodeId pocket = g.add(Kind::Transform, {ball}, {8.0, 0.0, 10.0});
>   const NodeId cut = g.add(Kind::Difference, {box, pocket}, {});
>   const NodeId cone = g.add(Kind::Cone, {}, {12.0, 4.0, 10.0});
>   const NodeId on_top = g.add(Kind::Transform, {cone}, {-10.0, 0.0, 15.0});
>   const NodeId pin = g.add(Kind::Capsule, {}, {6.0, 14.0});
>   const NodeId beside = g.add(Kind::Transform, {pin}, {0.0, 22.0, 0.0});
>   return made("block", g, g.add(Kind::Union, {cut, on_top, beside}, {}));
> }
>
> // A torus has no spans in closed form here: every ray is followed step by step.
> Part ring() {
>   Graph g;
>   const NodeId torus = g.add(Kind::Torus, {}, {40.0, 12.0});
>   const NodeId box = g.add(Kind::Box, {}, {20.0, 20.0, 8.0});
>   return made("ring", g, g.add(Kind::Union, {torus, box}, {}));
> }
>
> Part from_file(const std::string& file) {
>   const auto engine = fg::api::Engine::create();
>   const auto job = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/" + file);
>   EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded) << file;
>   Part p;
>   p.name = file;
>   p.program = job->scene()->program;
>   EXPECT_NE(p.program, nullptr) << file;
>   if (p.program != nullptr) p.evaluator = fg::eval::make_reference_evaluator(p.program);
>   return p;
> }
>
> std::vector<view::Camera> cameras(const fg::compile::Program& program, std::uint32_t width,
>                                   std::uint32_t rows) {
>   const fg::Box3& b = program.bounds;
>   const Vec3 centre = 0.5 * (b.lo + b.hi);
>   const double reach = norm(b.hi - b.lo);
>   std::vector<view::Camera> out;
>   const Vec3 from[] = {{0.3, -0.5, 0.8}, {1.0, 0.2, 0.15}, {-0.6, 0.7, -0.4}};
>   for (const Vec3& way : from) {
>     view::Camera c;
>     c.target = centre;
>     c.eye = centre + (1.5 * reach / norm(way)) * way;
>     c.height = 1.05 * reach;
>     c.width = width;
>     c.rows = rows;
>     out.push_back(c);
>   }
>   view::Camera near = out.front();
>   near.perspective = true;
>   near.height = 0.8;  // of the picture one millimetre in front of the eye
>   out.push_back(near);
>   return out;
> }
>
> struct Counts {
>   std::uint64_t pixels = 0;
>   std::uint64_t missed = 0;   // the reference hits for certain, the view shows nothing
>   std::uint64_t made_up = 0;  // the reference misses for certain, the view certifies a hit
>   std::uint64_t too_far = 0;  // certified, and certainly farther from the surface than stated
>   std::uint64_t off = 0;      // certified by both, and the view stopped behind the reference
>   std::uint64_t certified = 0;
>   std::uint64_t not_proven = 0;
>   std::uint64_t open = 0;
> };
>
> void judge(const Part& part, const view::Camera& camera, const view::DirectView& picture,
>            Counts& counts) {
>   ASSERT_EQ(picture.hit.size(), std::size_t{camera.width} * camera.rows) << picture.note;
>   const double far = 4.0 * norm(part.program->bounds.hi - part.program->bounds.lo);
>   for (std::uint32_t row = 0; row < camera.rows; ++row) {
>     for (std::uint32_t column = 0; column < camera.width; ++column) {
>       const std::size_t n = std::size_t{row} * camera.width + column;
>       const view::Ray ray = view::ray(camera, column + 0.5, row + 0.5);
>       const fg::query::RayHit truth = fg::query::ray_cast(*part.program, ray.origin, ray.way, far);
>       const view::Hit shown = picture.hit[n];
>       ++counts.pixels;
>       counts.certified += shown == view::Hit::Certified;
>       counts.not_proven += shown == view::Hit::NotProven;
>       counts.open += shown == view::Hit::Open;
>       if (truth.certain && truth.hit && shown == view::Hit::None) ++counts.missed;
>       if (truth.certain && !truth.hit && shown == view::Hit::Certified) ++counts.made_up;
>       if (shown != view::Hit::Certified) continue;
>       const Vec3 at = ray.origin + picture.t[n] * ray.way;
>       const fg::eval::Detail there = fg::eval::evaluate(*part.program, at);
>       const double least = there.distance.lo() > 0.0   ? there.distance.lo()
>                            : there.distance.hi() < 0.0 ? -there.distance.hi()
>                                                        : 0.0;
>       if (least > picture.within[n] + 1e-9) ++counts.too_far;
>       // The view may stop before the reference does: where a line grazes a wall, a point that
>       // is proven to lie within its stated bound of the surface comes before the line's own
>       // crossing, and `too_far` above has checked that bound. It may never stop behind it:
>       // that would be a wall the view went through.
>       if (truth.certain && truth.hit && !truth.started_inside &&
>           picture.t[n] - truth.t > picture.tolerance + truth.within + 1e-9) {
>         ++counts.off;
>       }
>     }
>   }
> }
>
> TEST(DirectView, MissesNoWallAndCertifiesOnlyWhatIsProven) {
>   std::vector<Part> parts;
>   parts.push_back(plate(10.0));
>   parts.push_back(plate(27.0));  // the hole breaks out of the plate's end
>   parts.push_back(block());
>   parts.push_back(ring());
>   parts.push_back(from_file("box.stp"));
>   parts.push_back(from_file("cylinder_seam.stp"));
>   parts.push_back(from_file("torus.stp"));
>   for (const Part& part : parts) {
>     ASSERT_NE(part.program, nullptr);
>     view::CellOptions coarse;
>     coarse.size = view::cell_size(*part.program, {}) * 4.0;
>     const view::SurfaceCells cells =
>         view::surface_cells(*part.program, *part.evaluator, coarse, fg::null_job_context());
>     ASSERT_FALSE(cells.cells.empty()) << part.name << ": " << cells.note;
>     const view::Occupancy grid = view::occupancy(cells);
>     for (const bool spans : {true, false}) {
>       if (spans && !view::has_spans(*part.program)) continue;
>       Counts counts;
>       std::uint64_t asked = 0;
>       std::uint64_t by_spans = 0;
>       for (const view::Camera& camera : cameras(*part.program, 40, 30)) {
>         view::DirectOptions options;
>         options.spans = spans;
>         const view::DirectView picture = view::direct_view(*part.program, *part.evaluator, grid,
>                                                            camera, options, fg::null_job_context());
>         asked += picture.asked;
>         by_spans += picture.by_spans;
>         judge(part, camera, picture, counts);
>       }
>       std::cout << "[ view ] " << part.name << (spans ? ", spans" : ", steps") << ": "
>                 << counts.pixels << " pixels, " << counts.certified << " certified, "
>                 << counts.not_proven << " not proven, " << counts.open << " open, " << asked
>                 << " points asked, " << by_spans << " hits by spans\n";
>       EXPECT_EQ(counts.missed, 0U) << part.name;
>       EXPECT_EQ(counts.made_up, 0U) << part.name;
>       EXPECT_EQ(counts.too_far, 0U) << part.name;
>       EXPECT_EQ(counts.off, 0U) << part.name;
>       EXPECT_GT(counts.certified, counts.pixels / 20) << part.name;
>       if (spans) EXPECT_GT(by_spans, 0U) << part.name;
>     }
>   }
> }
>
> TEST(DirectView, AThinPlateInACoarseCellIsNeverSkipped) {
>   Graph g;
>   const NodeId sheet = g.add(Kind::Box, {}, {40.0, 40.0, 0.01});
>   const NodeId lifted = g.add(Kind::Transform, {sheet}, {0.0, 0.0, 1.3});
>   const NodeId foot = g.add(Kind::Box, {}, {4.0, 4.0, 30.0});
>   const Part part = made("sheet", g, g.add(Kind::Union, {lifted, foot}, {}));
>   ASSERT_NE(part.program, nullptr);
>   view::CellOptions coarse;
>   coarse.size = 5.0;  // five hundred times the sheet's thickness
>   const view::SurfaceCells cells =
>       view::surface_cells(*part.program, *part.evaluator, coarse, fg::null_job_context());
>   const view::Occupancy grid = view::occupancy(cells);
>   view::Camera camera;
>   camera.eye = {0.0, 0.0, 100.0};
>   camera.target = {0.0, 0.0, 0.0};
>   camera.up = {0.0, 1.0, 0.0};
>   camera.height = 36.0;  // inside the sheet's 40 x 40
>   camera.width = 48;
>   camera.rows = 48;
>   for (const bool spans : {true, false}) {
>     view::DirectOptions options;
>     options.spans = spans;
>     options.tolerance = 0.002;
>     const view::DirectView picture = view::direct_view(*part.program, *part.evaluator, grid, camera,
>                                                        options, fg::null_job_context());
>     ASSERT_EQ(picture.hit.size(), 48U * 48U);
>     std::uint64_t none = 0;
>     std::uint64_t wrong = 0;
>     for (std::size_t n = 0; n < picture.hit.size(); ++n) {
>       none += picture.hit[n] == view::Hit::None;
>       // Seen from above, every ray meets the sheet's top or the foot's top, never what is below.
>       const double z = 100.0 - picture.t[n];
>       wrong += picture.hit[n] == view::Hit::Certified && z < 1.3;
>     }
>     EXPECT_EQ(none, 0U) << (spans ? "spans" : "steps");
>     EXPECT_EQ(wrong, 0U) << (spans ? "spans" : "steps");
>   }
> }
>
> // The witnesses of a cell by cell.
> // The same judgement with a cut: the reference follows each ray from where it enters the side
> // that is kept to where it leaves it.
> struct CutCounts {
>   std::uint64_t pixels = 0;
>   std::uint64_t missed = 0;  // the reference hits or starts in the material, the view shows nothing
>   std::uint64_t made_up = 0;  // the reference meets nothing on the kept side, the view shows a hit
>   std::uint64_t bad_cut = 0;  // shown as on the cut: not on the plane, or not in the material
>   std::uint64_t not_cut = 0;  // the reference starts in the material, the view shows something else
>   std::uint64_t behind = 0;   // certified by both, and the view stopped behind the reference
>   std::uint64_t on_cut = 0;
>   std::uint64_t certified = 0;
> };
>
> void judge(const Part& part, const view::Camera& camera, const view::CutPlane& cut,
>            const view::DirectView& picture, CutCounts& counts) {
>   ASSERT_EQ(picture.hit.size(), std::size_t{camera.width} * camera.rows) << picture.note;
>   const double far = 4.0 * norm(part.program->bounds.hi - part.program->bounds.lo);
>   for (std::uint32_t row = 0; row < camera.rows; ++row) {
>     for (std::uint32_t column = 0; column < camera.width; ++column) {
>       const std::size_t n = std::size_t{row} * camera.width + column;
>       const view::Ray ray = view::ray(camera, column + 0.5, row + 0.5);
>       const view::Hit shown = picture.hit[n];
>       ++counts.pixels;
>       counts.on_cut += shown == view::Hit::Cut;
>       counts.certified += shown == view::Hit::Certified;
>       const bool shows = shown == view::Hit::Certified || shown == view::Hit::Cut;
>       // The stretch of the ray on the kept side.
>       const double slope = dot(cut.normal, ray.way);
>       const double room = cut.offset - dot(cut.normal, ray.origin);
>       double from = 0.0;
>       double to = far;
>       if (slope > 0.0) to = std::min(to, room / slope);
>       if (slope < 0.0) from = std::max(0.0, room / slope);
>       if (to < from || (slope == 0.0 && room < 0.0)) {
>         counts.made_up += shows;
>         continue;
>       }
>       const Vec3 start = ray.origin + from * ray.way;
>       const fg::query::RayHit truth = fg::query::ray_cast(*part.program, start, ray.way, to - from);
>       const bool in_material = from > 0.0 && truth.certain && truth.hit && truth.started_inside;
>       if (shown == view::Hit::Cut) {
>         const Vec3 at = ray.origin + picture.t[n] * ray.way;
>         const fg::eval::Detail there = fg::eval::evaluate(*part.program, at);
>         const bool on_plane = std::abs(dot(cut.normal, at) - cut.offset) <= 1e-9 * (1.0 + far);
>         if (!on_plane || !(there.distance.hi() < 0.0)) ++counts.bad_cut;
>       }
>       if (in_material && shown != view::Hit::Cut) ++counts.not_cut;
>       if (truth.certain && truth.hit && shown == view::Hit::None) ++counts.missed;
>       if (truth.certain && !truth.hit && shows) ++counts.made_up;
>       if (shown == view::Hit::Certified && truth.certain && truth.hit && !truth.started_inside &&
>           picture.t[n] - (from + truth.t) > picture.tolerance + truth.within + 1e-9) {
>         ++counts.behind;
>       }
>     }
>   }
> }
>
> // Mark 144: plan A with a cut.
> TEST(DirectView, WithACutStartsEveryRayAtThePlaneAndShowsTheCut) {
>   std::vector<Part> parts;
>   parts.push_back(plate(10.0));
>   parts.push_back(block());
>   parts.push_back(ring());
>   parts.push_back(from_file("box.stp"));
>   parts.push_back(from_file("torus.stp"));
>   for (const Part& part : parts) {
>     ASSERT_NE(part.program, nullptr);
>     view::CellOptions coarse;
>     coarse.size = view::cell_size(*part.program, {}) * 4.0;
>     const view::SurfaceCells cells =
>         view::surface_cells(*part.program, *part.evaluator, coarse, fg::null_job_context());
>     ASSERT_FALSE(cells.cells.empty()) << part.name << ": " << cells.note;
>     const view::Occupancy grid = view::occupancy(cells);
>     const fg::Box3& b = part.program->bounds;
>     const Vec3 centre = 0.5 * (b.lo + b.hi);
>     const double reach = norm(b.hi - b.lo);
>     // Through the middle along x, and askew a little off the middle.
>     const Vec3 askew = Vec3{-0.6, 0.2, 0.5} / norm(Vec3{-0.6, 0.2, 0.5});
>     const view::CutPlane cuts[] = {{{1.0, 0.0, 0.0}, centre.x},
>                                    {askew, dot(askew, centre) + 0.07 * reach}};
>     CutCounts counts;
>     for (const view::CutPlane& cut : cuts) {
>       for (const view::Camera& camera : cameras(*part.program, 40, 30)) {
>         view::DirectOptions options;
>         options.cut = cut;
>         const view::DirectView picture = view::direct_view(*part.program, *part.evaluator, grid,
>                                                            camera, options, fg::null_job_context());
>         EXPECT_EQ(picture.on_cut, static_cast<std::uint64_t>(std::count(
>                                       picture.hit.begin(), picture.hit.end(), view::Hit::Cut)));
>         judge(part, camera, cut, picture, counts);
>       }
>     }
>     std::cout << "[ cut ] " << part.name << ": " << counts.pixels << " pixels, " << counts.certified
>               << " certified on the surface, " << counts.on_cut << " on the cut, " << counts.missed
>               << " missed, " << counts.made_up << " made up, " << counts.bad_cut
>               << " wrongly on the cut, " << counts.not_cut << " cuts not shown\n";
>     EXPECT_EQ(counts.missed, 0U) << part.name;
>     EXPECT_EQ(counts.made_up, 0U) << part.name;
>     EXPECT_EQ(counts.bad_cut, 0U) << part.name;
>     EXPECT_EQ(counts.not_cut, 0U) << part.name;
>     EXPECT_EQ(counts.behind, 0U) << part.name;
>     EXPECT_GT(counts.on_cut, counts.pixels / 200) << part.name;
>     EXPECT_GT(counts.certified, counts.pixels / 200) << part.name;
>
>     // A cut that takes nothing away changes no pixel.
>     view::CutPlane nothing{{0.0, 0.0, 1.0}, b.hi.z + reach};
>     for (const view::Camera& camera : cameras(*part.program, 40, 30)) {
>       view::DirectOptions options;
>       const view::DirectView plain = view::direct_view(*part.program, *part.evaluator, grid, camera,
>                                                        options, fg::null_job_context());
>       options.cut = nothing;
>       const view::DirectView same = view::direct_view(*part.program, *part.evaluator, grid, camera,
>                                                       options, fg::null_job_context());
>       EXPECT_EQ(same.hit, plain.hit) << part.name;
>       EXPECT_EQ(same.t, plain.t) << part.name;
>       EXPECT_EQ(same.within, plain.within) << part.name;
>       EXPECT_EQ(same.normal, plain.normal) << part.name;
>       // The faces are numbered in the order the rays end, which a cut may change.
>       std::uint64_t other_face = 0;
>       for (std::size_t n = 0; n < plain.patch.size(); ++n) {
>         const bool none = plain.patch[n] == view::kNoPatch;
>         if (none != (same.patch[n] == view::kNoPatch)) {
>           ++other_face;
>         } else if (!none && !(same.patches[same.patch[n]] == plain.patches[plain.patch[n]])) {
>           ++other_face;
>         }
>       }
>       EXPECT_EQ(other_face, 0U) << part.name;
>       EXPECT_EQ(same.on_cut, 0U) << part.name;
>     }
>   }
> }
>
> // Mark 142: the ends of the pieces, against the equations of a box with an optional round hole
> // along z. `half` are the half sides of the box.
> struct EndCounts {
>   std::uint64_t witnesses = 0;
>   std::uint64_t with_ends = 0;
>   std::uint64_t ends = 0;
>   std::uint64_t outside = 0;    // a line that is neither an edge of the face nor touches the hole
>   std::uint64_t on_far = 0;     // a line on a witness farther than its footprint from every edge
>   std::uint64_t missing = 0;    // no line on a witness with an edge within 0.9 footprints
>   double worst_straight = 0.0;  // how far a line was from its straight edge, mm
>   double worst_round = 0.0;     // ... from touching the hole, mm
> };
>
> EndCounts judge_ends(const view::WitnessCache& cache, const Vec3& half, double hole_x,
>                      double hole_radius) {
>   EndCounts out;
>   const double sides[3] = {half.x, half.y, half.z};
>   for (const view::Witness& w : cache.points) {
>     ++out.witnesses;
>     const double p[3] = {w.point.x, w.point.y, w.point.z};
>     const double n[3] = {w.normal.x, w.normal.y, w.normal.z};
>     // The face: the axis its normal runs along, or the wall of the hole.
>     int face = -1;
>     for (int a = 0; a < 3; ++a) {
>       if (std::abs(n[a]) > 0.99) face = a;
>     }
>     const bool flat_with_hole = face == 2 && hole_radius > 0.0;
>     const double from_axis = std::hypot(p[0] - hole_x, p[1]);
>     // How far the nearest edge of the face is, in the plane of the disc.
>     double nearest = 1e300;
>     for (int a = 0; a < 3; ++a) {
>       if (a == face || (face < 0 && a != 2)) continue;
>       nearest = std::min({nearest, sides[a] - p[a], sides[a] + p[a]});
>     }
>     if (flat_with_hole) nearest = std::min(nearest, std::abs(from_axis - hole_radius));
>     out.with_ends += w.ended > 0;
>     if (nearest > w.footprint + 1e-9 && w.ended > 0) ++out.on_far;
>     if (nearest < 0.9 * w.footprint && w.ended == 0) ++out.missing;
>     for (std::uint8_t k = 0; k < w.ended; ++k) {
>       ++out.ends;
>       const view::End& e = w.ends[k];
>       const double along[3] = {e.along.x, e.along.y, e.along.z};
>       bool fits = false;
>       for (int a = 0; a < 3 && !fits; ++a) {
>         if (a == face || (face < 0 && a != 2) || std::abs(along[a]) < 1.0 - 1e-6) continue;
>         const double edge = along[a] > 0.0 ? sides[a] - p[a] : sides[a] + p[a];
>         if (std::abs(e.at - edge) <= cache.tolerance) {
>           fits = true;
>           out.worst_straight = std::max(out.worst_straight, std::abs(e.at - edge));
>         }
>       }
>       if (!fits && flat_with_hole) {
>         // The line touches the hole, and the hole lies beyond it.
>         const double to_axis = (hole_x - p[0]) * along[0] + (0.0 - p[1]) * along[1] - e.at;
>         const double off = std::abs(to_axis - hole_radius);
>         if (off <= w.footprint * w.footprint / (2.0 * hole_radius) + cache.tolerance) {
>           fits = true;
>           out.worst_round = std::max(out.worst_round, off);
>         }
>       }
>       if (!fits) ++out.outside;
>     }
>   }
>   return out;
> }
>
> TEST(Witnesses, APieceEndsWhereItsFaceEnds) {
>   struct Case {
>     Part part;
>     Vec3 half;
>     double hole_x = 0.0;
>     double hole_radius = 0.0;
>   };
>   std::vector<Case> cases;
>   {
>     Graph g;
>     const NodeId box = g.add(Kind::Box, {}, {40.0, 30.0, 20.0});
>     cases.push_back({made("box", g, box), {20.0, 15.0, 10.0}, 0.0, 0.0});
>   }
>   cases.push_back({plate(10.0), {30.0, 20.0, 3.0}, 10.0, 5.0});
>   for (const Case& c : cases) {
>     ASSERT_NE(c.part.program, nullptr);
>     for (const double spacing : {1.0, 0.37}) {
>       view::WitnessOptions options;
>       options.spacing = spacing;
>       const view::WitnessCache cache =
>           view::witnesses(*c.part.program, *c.part.evaluator, options, fg::null_job_context());
>       ASSERT_FALSE(cache.points.empty()) << c.part.name << ": " << cache.note;
>       const EndCounts counts = judge_ends(cache, c.half, c.hole_x, c.hole_radius);
>       std::cout << "[ ends ] " << c.part.name << ", points " << spacing
>                 << " mm apart: " << counts.witnesses << " witnesses, " << counts.with_ends
>                 << " with an end, " << counts.ends << " ends, " << counts.outside << " outside, "
>                 << counts.on_far << " on a witness far from every edge, " << counts.missing
>                 << " missing; farthest from a straight edge " << counts.worst_straight
>                 << " mm, from touching the hole " << counts.worst_round << " mm (tolerance "
>                 << cache.tolerance << " mm)\n";
>       EXPECT_EQ(counts.outside, 0U) << c.part.name;
>       EXPECT_EQ(counts.on_far, 0U) << c.part.name;
>       EXPECT_EQ(counts.missing, 0U) << c.part.name;
>       EXPECT_GT(counts.with_ends, 0U) << c.part.name;
>       // Every piece holds its own point.
>       for (const view::Witness& w : cache.points) EXPECT_TRUE(view::on_piece(w, w.point));
>     }
>   }
> }
>
> std::map<view::Cell, const view::Witness*> by_cell(const view::WitnessCache& cache) {
>   std::map<view::Cell, const view::Witness*> out;
>   for (const view::Witness& w : cache.points) out[w.cell] = &w;
>   return out;
> }
>
> TEST(Witnesses, LieOnTheSurfaceWithTheReferencesRecordAndCoverIt) {
>   std::vector<Part> parts;
>   parts.push_back(plate(10.0));
>   parts.push_back(plate(27.0));
>   parts.push_back(block());
>   parts.push_back(ring());
>   parts.push_back(from_file("cylinder_seam.stp"));
>   for (const Part& part : parts) {
>     ASSERT_NE(part.program, nullptr);
>     view::WitnessOptions options;
>     options.spacing = view::cell_size(*part.program, {}) * 4.0;
>     const view::WitnessCache cache =
>         view::witnesses(*part.program, *part.evaluator, options, fg::null_job_context());
>     ASSERT_FALSE(cache.points.empty()) << part.name << ": " << cache.note;
>     std::uint64_t off = 0;
>     std::uint64_t other_record = 0;
>     std::uint64_t other_normal = 0;
>     std::uint64_t over_certified = 0;
>     std::uint64_t on_an_edge = 0;  // witnesses that took the face of one side of an edge
>     for (const view::Witness& w : cache.points) {
>       const fg::eval::Detail there = fg::eval::evaluate(*part.program, w.point);
>       const double least = there.distance.lo() > 0.0   ? there.distance.lo()
>                            : there.distance.hi() < 0.0 ? -there.distance.hi()
>                                                        : 0.0;
>       off += least > w.bound + 1e-12;
>       // The record and the normal are the reference's at the point. On an edge they are those of
>       // one of the faces that meet there: the reference's a hair inside or a hair outside.
>       bool same_record = w.patch == there.sample.patch;
>       bool same_normal = dot(w.normal, there.sample.gradient) >= 1.0 - 1e-9;
>       if (!same_record || !same_normal) {
>         ++on_an_edge;
>         for (const double side : {-1.0, 1.0}) {
>           const fg::eval::Detail beside = fg::eval::evaluate(
>               *part.program, w.point + side * 4.0 * cache.tolerance * there.sample.gradient);
>           if (w.patch == beside.sample.patch &&
>               dot(w.normal, beside.sample.gradient) >= 1.0 - 1e-9) {
>             same_record = same_normal = true;
>           }
>         }
>       }
>       other_record += !same_record;
>       other_normal += !same_normal;
>       over_certified += w.status == fg::eval::Status::Certified &&
>                         there.sample.status != fg::eval::Status::Certified;
>       EXPECT_LE(w.footprint, cache.cells.half_diagonal() + 2.0 * cache.cells.size);
>     }
>     EXPECT_EQ(off, 0U) << part.name;
>     EXPECT_EQ(other_record, 0U) << part.name;
>     EXPECT_EQ(other_normal, 0U) << part.name;
>     EXPECT_EQ(over_certified, 0U) << part.name;
>     std::cout << "[ witnesses ] " << part.name << ": " << cache.points.size() << " witnesses, "
>               << on_an_edge << " on an edge took the face of one side\n";
>
>     // Coverage, from the field: every place where a certified ray meets the surface lies in a
>     // listed cell, and that cell's witness is within its footprint of the place.
>     const auto lookup = by_cell(cache);
>     const double far = 4.0 * norm(part.program->bounds.hi - part.program->bounds.lo);
>     std::uint64_t hits = 0;
>     std::uint64_t uncovered = 0;
>     std::uint64_t in_open = 0;
>     for (const view::Camera& camera : cameras(*part.program, 32, 24)) {
>       for (std::uint32_t row = 0; row < camera.rows; ++row) {
>         for (std::uint32_t column = 0; column < camera.width; ++column) {
>           const view::Ray ray = view::ray(camera, column + 0.5, row + 0.5);
>           const fg::query::RayHit truth =
>               fg::query::ray_cast(*part.program, ray.origin, ray.way, far);
>           if (!truth.hit || !truth.certain || truth.started_inside) continue;
>           ++hits;
>           const double s = cache.cells.size;
>           const view::Cell home{static_cast<std::int32_t>(std::floor(truth.point.x / s)),
>                                 static_cast<std::int32_t>(std::floor(truth.point.y / s)),
>                                 static_cast<std::int32_t>(std::floor(truth.point.z / s))};
>           bool covered = false;
>           bool open = false;
>           // The place is known within truth.within, so it may lie a hair inside a neighbour.
>           for (int a = -1; a <= 1 && !covered; ++a) {
>             for (int b = -1; b <= 1 && !covered; ++b) {
>               for (int c = -1; c <= 1 && !covered; ++c) {
>                 const view::Cell cell{home.i + a, home.j + b, home.k + c};
>                 const auto it = lookup.find(cell);
>                 if (it == lookup.end()) {
>                   open = open || std::binary_search(cache.open.begin(), cache.open.end(), cell);
>                   continue;
>                 }
>                 const bool own = a == 0 && b == 0 && c == 0;
>                 const double reach = it->second->footprint + truth.within + (own ? 0.0 : -1e300);
>                 covered = norm(truth.point - it->second->point) <= reach;
>               }
>             }
>           }
>           if (!covered) {
>             // A hair over the border: the neighbour's witness counts when the place is that near.
>             for (const auto& [cell, w] : lookup) {
>               if (std::abs(cell.i - home.i) > 1 || std::abs(cell.j - home.j) > 1 ||
>                   std::abs(cell.k - home.k) > 1) {
>                 continue;
>               }
>               const fg::Box3 box = cache.cells.box(cell);
>               const fg::Box3 wide{
>                   {box.lo.x - truth.within, box.lo.y - truth.within, box.lo.z - truth.within},
>                   {box.hi.x + truth.within, box.hi.y + truth.within, box.hi.z + truth.within}};
>               if (wide.contains(truth.point) &&
>                   norm(truth.point - w->point) <= w->footprint + truth.within) {
>                 covered = true;
>                 break;
>               }
>             }
>           }
>           if (!covered) ++(open ? in_open : uncovered);
>         }
>       }
>     }
>     std::cout << "[ witnesses ] " << part.name << ": " << cache.points.size() << " points in "
>               << cache.cells.cells.size() << " cells, " << cache.open.size() << " open, "
>               << cache.asked << " points asked, " << hits << " certified hits checked, " << in_open
>               << " of them in open cells\n";
>     EXPECT_GT(hits, 100U) << part.name;
>     EXPECT_EQ(uncovered, 0U) << part.name;
>   }
> }
>
> TEST(Witnesses, ARefillAfterADragEqualsACacheMadeFromNothing) {
>   view::WitnessOptions options;
>   options.spacing = 1.0;
>   Part before = plate(14.0);
>   ASSERT_NE(before.program, nullptr);
>   view::WitnessCache cache =
>       view::witnesses(*before.program, *before.evaluator, options, fg::null_job_context());
>   ASSERT_FALSE(cache.points.empty()) << cache.note;
>   options.levels = cache.cells.levels;
>   const double margin = 2.0 * cache.cells.half_diagonal();
>   // The hole is dragged along x until it has left the plate, whose end is at x = 30.
>   for (const double x : {17.0, 20.5, 24.0, 26.0, 29.0, 33.0, 37.0}) {
>     Part after = plate(x);
>     ASSERT_NE(after.program, nullptr);
>     const std::vector<fg::Box3> dirty = view::dirty_boxes(*before.program, *after.program, margin);
>     ASSERT_EQ(dirty.size(), 1U) << "one piece moved";
>     const std::size_t cells_before = cache.cells.cells.size();
>     const view::Refilled did = view::refill(cache, *after.program, *after.evaluator, dirty, options,
>                                             fg::null_job_context());
>     ASSERT_TRUE(did.done);
>     const view::WitnessCache fresh =
>         view::witnesses(*after.program, *after.evaluator, options, fg::null_job_context());
>     EXPECT_EQ(cache.cells.cells, fresh.cells.cells) << "hole at " << x;
>     EXPECT_EQ(cache.open, fresh.open) << "hole at " << x;
>     ASSERT_EQ(cache.points.size(), fresh.points.size()) << "hole at " << x;
>     std::uint64_t differ = 0;
>     for (std::size_t n = 0; n < cache.points.size(); ++n) {
>       differ += !(cache.points[n] == fresh.points[n]);
>     }
>     EXPECT_EQ(differ, 0U) << "hole at " << x;
>     std::cout << "[ refill ] hole to x = " << x << ": " << did.cells << " of " << cells_before
>               << " cells filled again, " << did.asked << " points asked against " << fresh.asked
>               << " for a new cache\n";
>     EXPECT_LT(did.cells, cells_before / 2);
>     before = std::move(after);
>   }
> }
>
> TEST(Witnesses, AChangeOfHowThePiecesAreCombinedMakesEverythingDirty) {
>   Graph g;
>   const NodeId box = g.add(Kind::Box, {}, {60.0, 40.0, 6.0});
>   const NodeId pin = g.add(Kind::Cylinder, {}, {10.0, 20.0});
>   const fg::compile::Compiled joined = fg::compile::compile(g, g.add(Kind::Union, {box, pin}, {}));
>   const fg::compile::Compiled common =
>       fg::compile::compile(g, g.add(Kind::Intersection, {box, pin}, {}));
>   ASSERT_NE(joined.program, nullptr);
>   ASSERT_NE(common.program, nullptr);
>   const std::vector<fg::Box3> dirty = view::dirty_boxes(*joined.program, *common.program, 0.0);
>   ASSERT_EQ(dirty.size(), 1U);
>   EXPECT_TRUE(dirty[0].contains(joined.program->bounds.lo));
>   EXPECT_TRUE(dirty[0].contains(joined.program->bounds.hi));
>   EXPECT_TRUE(view::dirty_boxes(*joined.program, *joined.program, 1.0).empty());
> }
>
> // What an edit of an imported part does: a plug is joined on and a cutter taken away. Each can
> // change the shape in its own box only. A piece the shape is cut down to changes it everywhere.
> TEST(Witnesses, APieceJoinedOnOrCutAwayDirtiesItsOwnBoxOnly) {
>   Graph g;
>   const NodeId box = g.add(Kind::Box, {}, {60.0, 40.0, 6.0});
>   const NodeId hole = g.add(Kind::Cylinder, {}, {6.0, 20.0});
>   const NodeId plate = g.add(Kind::Difference, {box, hole}, {});
>   const NodeId plug = g.add(Kind::Cylinder, {}, {6.0, 6.0});
>   const NodeId cutter =
>       g.add(Kind::Transform, {g.add(Kind::Cylinder, {}, {9.0, 20.0})}, {12.0, 5.0, 0.0});
>   const NodeId edited =
>       g.add(Kind::Difference, {g.add(Kind::Union, {plate, plug}, {}), cutter}, {});
>   const NodeId keep = g.add(Kind::Box, {}, {30.0, 30.0, 30.0});
>   const fg::compile::Compiled before = fg::compile::compile(g, plate);
>   const fg::compile::Compiled after = fg::compile::compile(g, edited);
>   const fg::compile::Compiled cut_down =
>       fg::compile::compile(g, g.add(Kind::Intersection, {plate, keep}, {}));
>   ASSERT_NE(before.program, nullptr);
>   ASSERT_NE(after.program, nullptr);
>   ASSERT_NE(cut_down.program, nullptr);
>   for (const bool forward : {true, false}) {
>     const std::vector<fg::Box3> dirty =
>         forward ? view::dirty_boxes(*before.program, *after.program, 0.5)
>                 : view::dirty_boxes(*after.program, *before.program, 0.5);
>     ASSERT_EQ(dirty.size(), 2U) << "the plug and the cutter";
>     for (const fg::Box3& d : dirty) {
>       // Neither box reaches the far end of the plate.
>       EXPECT_LT(d.hi.x, 20.0);
>       EXPECT_GT(d.lo.x, -8.0);
>     }
>     EXPECT_TRUE(dirty[0].contains({0.0, 0.0, 0.0}) || dirty[1].contains({0.0, 0.0, 0.0}));
>     EXPECT_TRUE(dirty[0].contains({12.0, 5.0, 0.0}) || dirty[1].contains({12.0, 5.0, 0.0}));
>   }
>   const std::vector<fg::Box3> all = view::dirty_boxes(*before.program, *cut_down.program, 0.0);
>   ASSERT_EQ(all.size(), 1U);
>   EXPECT_TRUE(all[0].contains(before.program->bounds.lo));
>   EXPECT_TRUE(all[0].contains(before.program->bounds.hi));
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Counts]] - `contains` [EXTRACTED]
- [[CutCounts]] - `contains` [EXTRACTED]
- [[EndCounts]] - `contains` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[Part_7]] - `contains` [EXTRACTED]
- [[TEST()_35]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[block()]] - `contains` [EXTRACTED]
- [[by_cell()]] - `contains` [EXTRACTED]
- [[camera.h]] - `imports` [EXTRACTED]
- [[cameras()]] - `contains` [EXTRACTED]
- [[cells.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[direct.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[from_file()]] - `contains` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[judge()]] - `contains` [EXTRACTED]
- [[judge_ends()]] - `contains` [EXTRACTED]
- [[made()_4]] - `contains` [EXTRACTED]
- [[map_20]] - `imports` [EXTRACTED]
- [[plate()]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[ring()_1]] - `contains` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]
- [[witness.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
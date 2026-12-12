---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# far_from_origin_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/far_from_origin_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp) · 449 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// docs/specs/STEPS_1_TO_7.md, step #2 (marks 66 to 69): a part 2,000 mm from the origin gets the
// answers it gets at the origin. A point reaches the GPU in float64 and becomes float32 only in
// the frame of its brick, or of its design. Float32 by itself cannot tell two points 0.0001 mm
// apart at 2,000 mm: neighbouring numbers are 0.00012 mm apart there.
//
// A part is moved in two ways. Placed: one Transform above it. Written there: every point of the
// STEP text is shifted, so the numbers of the solid itself are large.
```

> [!abstract]- Full source (449 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // docs/specs/STEPS_1_TO_7.md, step #2 (marks 66 to 69): a part 2,000 mm from the origin gets the
> // answers it gets at the origin. A point reaches the GPU in float64 and becomes float32 only in
> // the frame of its brick, or of its design. Float32 by itself cannot tell two points 0.0001 mm
> // apart at 2,000 mm: neighbouring numbers are 0.00012 mm apart there.
> //
> // A part is moved in two ways. Placed: one Transform above it. Written there: every point of the
> // STEP text is shifted, so the numbers of the solid itself are large.
> #include <gtest/gtest.h>
>
> #include <cmath>
> #include <cstdio>
> #include <cstdlib>
> #include <fstream>
> #include <iostream>
> #include <iterator>
> #include <map>
> #include <memory>
> #include <random>
> #include <string>
> #include <utility>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/patch_id.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/graph/shape.h"
> #include "fieldgeom/io/source.h"
>
> namespace {
>
> using fg::eval::Sample;
> using fg::eval::Status;
> using ScenePtr = std::shared_ptr<const fg::api::Scene>;
>
> constexpr double kFar = 2000.0;
> const fg::Vec3 kMove{kFar, kFar, kFar};
> // What a caller allows the GPU, in mm.
> constexpr double kAllowed = 1e-3;
> // A file that is written at 2,000 mm is another file: each of its numbers is the nearest float64
> // to the moved one, 2.3e-13 mm apart there. Eight such steps are allowed for it, and no more.
> constexpr double kWrittenRounding = 8 * 0x1.0p-42;
>
> std::string read(const std::string& folder, const std::string& name) {
>   std::ifstream in(std::string(FG_TEST_DATA_DIR) + "/" + folder + "/" + name, std::ios::binary);
>   return std::string(std::istreambuf_iterator<char>(in), {});
> }
>
> // A STEP real that reads back as the same float64.
> std::string real(double v) {
>   char text[40];
>   std::snprintf(text, sizeof text, "%.17g", v);
>   std::string s = text;
>   if (s.find_first_of(".e") == std::string::npos) s += '.';
>   return s;
> }
>
> // The text with every point of three coordinates moved. Directions and 2D points stay.
> std::string written_there(const std::string& text, std::size_t& moved) {
>   static const std::string kWord = "CARTESIAN_POINT";
>   std::string out;
>   std::size_t at = 0;
>   moved = 0;
>   for (std::size_t word = text.find(kWord); word != std::string::npos;
>        word = text.find(kWord, word + 1)) {
>     // CARTESIAN_POINT('name',(x,y,z)): the coordinates are in the second bracket.
>     const std::size_t open = text.find('(', text.find('(', word) + 1);
>     const std::size_t close = text.find(')', open);
>     if (open == std::string::npos || close == std::string::npos) break;
>     double c[4] = {0, 0, 0, 0};
>     int n = 0;
>     for (const char* p = text.c_str() + open + 1; n < 4;) {
>       char* end = nullptr;
>       const double v = std::strtod(p, &end);
>       if (end == p) break;
>       c[n++] = v;
>       p = end;
>       while (*p == ' ' || *p == ',' || *p == '\r' || *p == '\n') ++p;
>     }
>     if (n != 3) continue;
>     out.append(text, at, open + 1 - at);
>     out += real(c[0] + kFar) + "," + real(c[1] + kFar) + "," + real(c[2] + kFar);
>     at = close;
>     ++moved;
>   }
>   out.append(text, at, std::string::npos);
>   return out;
> }
>
> ScenePtr loaded(fg::api::Engine& engine, std::string name, std::string bytes) {
>   const auto job =
>       engine.load(std::make_unique<fg::io::MemorySource>(std::move(name), std::move(bytes)));
>   return job->wait() == fg::api::JobState::Succeeded ? job->scene() : nullptr;
> }
>
> // An import under one Transform.
> ScenePtr placed(const fg::api::Scene& scene) {
>   auto moved = std::make_shared<fg::api::Scene>(scene);
>   moved->root = moved->graph.add(fg::graph::Kind::Transform, {scene.root}, {kFar, kFar, kFar});
>   moved->program =
>       fg::compile::compile(moved->graph, moved->root, fg::api::resources(scene)).program;
>   return moved;
> }
>
> // A design under one Transform, as a shape file says it.
> std::string placed_shape(const std::string& text) {
>   fg::graph::Shape shape;
>   fg::Diagnostics found;
>   if (!fg::graph::from_json(text, shape, found)) return {};
>   shape.root = shape.graph.add(fg::graph::Kind::Transform, {shape.root}, {kFar, kFar, kFar});
>   return fg::graph::to_json(shape);
> }
>
> double gaps_of(const fg::api::Scene& scene) {
>   double gaps = 0.0;
>   for (const auto& program : {scene.program, scene.field()}) {
>     for (const auto& set : program->face_sets) gaps = std::max(gaps, 2.0 * set->info().tolerance);
>   }
>   return gaps;
> }
>
> struct Found {
>   std::size_t points = 0;
>   std::size_t outside = 0;    // mark 66: the GPU's answer is not within its bound of the reference
>   std::size_t unlike = 0;     // mark 67: not the answer of the origin
>   std::size_t other = 0;      // another face is named, and is equally near
>   std::size_t not_there = 0;  // another face is named, and is not there
>   std::size_t mixed = 0;      // an occurrence that is not the same one throughout
>   std::size_t left[2] = {0, 0};     // points the GPU left to the processor, at the origin and far
>   double widest[4] = {0, 0, 0, 0};  // reference at the origin and far, GPU at the origin and far
>   bool gpu = false;
>   std::string why;
> };
>
> // Mark 67. The same value within the two bounds, the same status, and the same side wherever
> // both are certain of it.
> bool like(const Sample& origin, const Sample& far, double rounding) {
>   if (origin.status != far.status) return false;
>   if (!(std::fabs(origin.value - far.value) <= origin.error_bound + far.error_bound + rounding)) {
>     return false;
>   }
>   const bool sure = std::fabs(origin.value) > origin.error_bound + rounding &&
>                     std::fabs(far.value) > far.error_bound + rounding;
>   return !sure || (origin.value < 0.0) == (far.value < 0.0);
> }
>
> // The part at the origin against the same part moved, at seeded points in and around it.
> Found compare(const std::string& name, fg::api::Engine& plain, fg::api::Engine& card,
>               const ScenePtr& origin, const ScenePtr& far, double rounding,
>               std::size_t count = 2000) {
>   Found f;
>   const fg::Box3 box = origin->program->bounds;
>   const fg::Box3 there = far->program->bounds;
>   // The part did move: a test that left it at the origin would prove nothing.
>   EXPECT_NEAR(there.lo.x, box.lo.x + kFar, 1e-6) << name;
>   EXPECT_NEAR(there.hi.z, box.hi.z + kFar, 1e-6) << name;
>   std::mt19937_64 rng(0x5eed'2000);
>   const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>   std::vector<fg::Vec3> at_origin(count);
>   std::vector<fg::Vec3> at_far(count);
>   for (std::size_t i = 0; i < count; ++i) {
>     const fg::Vec3 size = box.hi - box.lo;
>     const fg::Vec3 p =
>         box.lo + fg::Vec3{(1.4 * unit() - 0.2) * size.x, (1.4 * unit() - 0.2) * size.y,
>                           (1.4 * unit() - 0.2) * size.z};
>     // The far point is a float64, and taking the move off again is exact. So the two are the same
>     // point of the part, to the last bit.
>     at_far[i] = p + kMove;
>     at_origin[i] = at_far[i] - kMove;
>   }
>   fg::eval::EvalOptions quick;
>   quick.within_mm = kAllowed;
>   const auto ref0 = plain.evaluate(origin, at_origin);
>   EXPECT_EQ(ref0->wait(), fg::api::JobState::Succeeded) << name;
>   const auto ref1 = plain.evaluate(far, at_far);
>   EXPECT_EQ(ref1->wait(), fg::api::JobState::Succeeded) << name;
>   const auto gpu0 = card.evaluate(origin, at_origin, quick);
>   EXPECT_EQ(gpu0->wait(), fg::api::JobState::Succeeded) << name;
>   const auto gpu1 = card.evaluate(far, at_far, quick);
>   EXPECT_EQ(gpu1->wait(), fg::api::JobState::Succeeded) << name;
>   if (ref0->samples().size() != count || ref1->samples().size() != count ||
>       gpu0->samples().size() != count || gpu1->samples().size() != count) {
>     ADD_FAILURE() << name << ": an evaluation gave no answers";
>     return f;
>   }
>   f.gpu = gpu0->gpu().used && gpu1->gpu().used;
>   f.why = gpu1->gpu().why;
>   f.left[0] = gpu0->gpu().left;
>   f.left[1] = gpu1->gpu().left;
>   f.points = count;
>   const double bound = kAllowed + gaps_of(*far) + 1e-9;
>   const auto widen = [](double& widest, const Sample& s) {
>     if (std::isfinite(s.error_bound)) widest = std::max(widest, s.error_bound);
>   };
>   // A Transform above a part gives its occurrences other numbers, and rightly: the record names
>   // the way down to the solid. So the occurrences are matched one to one, as they are first seen.
>   std::map<std::uint32_t, std::uint32_t> to_origin;
>   std::map<std::uint32_t, std::uint32_t> to_far;
>   const auto same_face = [](const fg::PatchId& a, const fg::PatchId& b) {
>     return a.role() == b.role() && a.node() == b.node() && a.face() == b.face();
>   };
>   // Another face than at the origin: two faces can be equally near, on an edge above all, and
>   // then either may be named. The one that is named has to be there: the reference of the unmoved
>   // part finds it around the nearest point.
>   const auto face = [&](const Sample& a, const Sample& b, const fg::Vec3& p) {
>     if (same_face(a.patch, b.patch)) {
>       const auto there = to_origin.try_emplace(b.patch.instance(), a.patch.instance()).first;
>       const auto back = to_far.try_emplace(a.patch.instance(), b.patch.instance()).first;
>       f.mixed += there->second == a.patch.instance() && back->second == b.patch.instance() ? 0 : 1;
>       return;
>     }
>     ++f.other;
>     const auto known = to_origin.find(b.patch.instance());
>     const fg::Vec3 foot = p - b.value * b.gradient;
>     bool is_there = false;
>     for (int k = 0; k < 400 && !is_there; ++k) {
>       const fg::Vec3 near = foot + 5e-3 * fg::Vec3{unit() - 0.5, unit() - 0.5, unit() - 0.5};
>       const fg::PatchId found = fg::eval::evaluate(*origin->field(), near).sample.patch;
>       is_there = same_face(found, b.patch) &&
>                  (known == to_origin.end() || known->second == found.instance());
>     }
>     f.not_there += is_there ? 0 : 1;
>   };
>   for (std::size_t i = 0; i < count; ++i) {
>     const Sample& r0 = ref0->samples()[i];
>     const Sample& r1 = ref1->samples()[i];
>     widen(f.widest[0], r0);
>     widen(f.widest[1], r1);
>     f.unlike += like(r0, r1, rounding) ? 0 : 1;
>     face(r0, r1, at_origin[i]);
>     if (!f.gpu) continue;
>     const Sample& g0 = gpu0->samples()[i];
>     const Sample& g1 = gpu1->samples()[i];
>     widen(f.widest[2], g0);
>     widen(f.widest[3], g1);
>     // Mark 66. Within the two bounds of the reference at the same far point, with a status that
>     // is no weaker, and with no wider a bound than was allowed unless the answer is the
>     // reference's own.
>     const bool within = std::fabs(g1.value - r1.value) <= g1.error_bound + r1.error_bound &&
>                         g1.status <= r1.status && (g1.error_bound <= bound || g1.value == r1.value);
>     f.outside += within ? 0 : 1;
>     f.unlike += like(g0, g1, rounding) ? 0 : 1;
>     face(g0, g1, at_origin[i]);
>   }
>   EXPECT_EQ(f.unlike, 0U) << name;
>   EXPECT_EQ(f.outside, 0U) << name;
>   EXPECT_EQ(f.not_there, 0U) << name;
>   EXPECT_EQ(f.mixed, 0U) << name;
>   // Ties are rare. Many of them would mean that the faces are not the same ones.
>   EXPECT_LT(f.other, count / 25) << name;
>   std::printf(
>       "[ measured ] %-28s points %zu, outside the bound %zu, unlike the origin %zu, another face "
>       "equally near %zu, left to the processor %zu at the origin and %zu far; widest bound in mm: "
>       "reference %.3g at the origin and %.3g far, GPU %.3g and %.3g\n",
>       name.c_str(), f.points, f.outside, f.unlike, f.other, f.left[0], f.left[1], f.widest[0],
>       f.widest[1], f.widest[2], f.widest[3]);
>   return f;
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
>
> // Planes, quadrics, a torus, B-spline edges and freeform faces.
> const char* const kSolids[] = {"bracket.stp",     "cylinder_cross_hole.stp", "cone_frustum.stp",
>                                "torus.stp",       "sphere_bands.stp",        "bracket_bspline.stp",
>                                "box_bspline.stp", "milled_part.stp"};
>
> }  // namespace
>
> TEST(FarFromOrigin, ASolidWrittenThereAnswersAsAtTheOrigin) {
>   Engines e;
>   std::string no_gpu;
>   for (const char* file : kSolids) {
>     const std::string text = read("step", file);
>     ASSERT_FALSE(text.empty()) << file;
>     std::size_t moved = 0;
>     const std::string far_text = written_there(text, moved);
>     ASSERT_GT(moved, 0U) << file;
>     const ScenePtr origin = loaded(*e.plain, file, text);
>     const ScenePtr far = loaded(*e.plain, std::string("far_") + file, far_text);
>     ASSERT_NE(origin, nullptr) << file;
>     ASSERT_NE(far, nullptr) << file;
>     ASSERT_NE(origin->program, nullptr) << file;
>     ASSERT_NE(far->program, nullptr) << file;
>     const Found f =
>         compare(std::string("written ") + file, *e.plain, *e.card, origin, far, kWrittenRounding);
>     if (!f.gpu) no_gpu = f.why;
>   }
>   if (!no_gpu.empty()) GTEST_SKIP() << no_gpu;
> }
>
> TEST(FarFromOrigin, ASolidOrAnAssemblyPlacedThereAnswersAsAtTheOrigin) {
>   Engines e;
>   std::string no_gpu;
>   std::vector<std::string> files(std::begin(kSolids), std::end(kSolids));
>   files.insert(files.end(), {"assembly_nauo.stp", "assembly_mapped.stp", "assembly_swapped.stp"});
>   for (const std::string& file : files) {
>     const ScenePtr origin = loaded(*e.plain, file, read("step", file));
>     ASSERT_NE(origin, nullptr) << file;
>     ASSERT_NE(origin->program, nullptr) << file;
>     const ScenePtr far = placed(*origin);
>     ASSERT_NE(far->program, nullptr) << file;
>     // The move is exact, and what it costs is in the bounds: nothing is allowed on top.
>     const Found f = compare("placed " + file, *e.plain, *e.card, origin, far, 0.0);
>     if (!f.gpu) no_gpu = f.why;
>   }
>   if (!no_gpu.empty()) GTEST_SKIP() << no_gpu;
> }
>
> TEST(FarFromOrigin, ADesignPlacedThereAnswersAsAtTheOrigin) {
>   Engines e;
>   std::string no_gpu;
>   for (const char* file : {"demo_block.shape.json", "rounded_pocket.shape.json",
>                            "milled_part.shape.json", "one_of_everything.shape.json"}) {
>     const std::string text = read("shape", file);
>     const std::string far_text = placed_shape(text);
>     ASSERT_FALSE(far_text.empty()) << file;
>     const ScenePtr origin = loaded(*e.plain, file, text);
>     const ScenePtr far = loaded(*e.plain, std::string("far_") + file, far_text);
>     ASSERT_NE(origin, nullptr) << file;
>     ASSERT_NE(far, nullptr) << file;
>     ASSERT_NE(origin->program, nullptr) << file;
>     ASSERT_NE(far->program, nullptr) << file;
>     const Found f = compare(std::string("placed ") + file, *e.plain, *e.card, origin, far, 0.0);
>     if (!f.gpu) no_gpu = f.why;
>   }
>   if (!no_gpu.empty()) GTEST_SKIP() << no_gpu;
> }
>
> // Mark 69. Two points 0.0001 mm apart, on the two sides of one float32 number near 2,000 mm: as
> // float32 they are one point. The answers differ by what the reference of the unmoved part says.
> TEST(FarFromOrigin, TwoPointsThatFloat32CannotTellApartGetTwoAnswers) {
>   Engines e;
>   std::string no_gpu;
>   const std::string step = read("step", "box.stp");
>   std::size_t moved = 0;
>   const ScenePtr box = loaded(*e.plain, "box.stp", step);
>   ASSERT_NE(box, nullptr);
>   ASSERT_NE(box->program, nullptr);
>   const std::string design = read("shape", "demo_block.shape.json");
>   const ScenePtr block = loaded(*e.plain, "demo_block.shape.json", design);
>   ASSERT_NE(block, nullptr);
>   struct Case {
>     const char* name;
>     ScenePtr origin;
>     ScenePtr far;
>   };
>   const Case cases[] = {
>       {"box written there", box, loaded(*e.plain, "far_box.stp", written_there(step, moved))},
>       {"box placed", box, placed(*box)},
>       {"design placed", block, loaded(*e.plain, "far_demo_block.shape.json", placed_shape(design))},
>   };
>   for (const Case& c : cases) {
>     ASSERT_NE(c.far, nullptr) << c.name;
>     ASSERT_NE(c.far->program, nullptr) << c.name;
>     const fg::Box3 b = c.origin->program->bounds;
>     // Half a millimetre outside the part, on a float32 number, and 0.00005 mm to each side of it.
>     const double grid = static_cast<double>(static_cast<float>(b.hi.x + 0.5 + kFar));
>     const fg::Vec3 mid{grid, 0.5 * (b.lo.y + b.hi.y) + kFar, 0.5 * (b.lo.z + b.hi.z) + kFar};
>     const std::vector<fg::Vec3> far{mid - fg::Vec3{5e-5, 0, 0}, mid + fg::Vec3{5e-5, 0, 0}};
>     ASSERT_EQ(static_cast<float>(far[0].x), static_cast<float>(far[1].x)) << c.name;
>     ASSERT_NE(far[0].x, far[1].x) << c.name;
>     const std::vector<fg::Vec3> origin{far[0] - kMove, far[1] - kMove};
>     const auto ref = e.plain->evaluate(c.origin, origin);
>     ASSERT_EQ(ref->wait(), fg::api::JobState::Succeeded) << c.name;
>     const double step_mm = ref->samples()[1].value - ref->samples()[0].value;
>     ASSERT_GT(step_mm, 9e-5) << c.name;
>     const auto ref_far = e.plain->evaluate(c.far, far);
>     ASSERT_EQ(ref_far->wait(), fg::api::JobState::Succeeded) << c.name;
>     const double ref_step = ref_far->samples()[1].value - ref_far->samples()[0].value;
>     EXPECT_NEAR(ref_step, step_mm, 1e-11) << c.name;
>     fg::eval::EvalOptions quick;
>     quick.within_mm = kAllowed;
>     const auto gpu = e.card->evaluate(c.far, far, quick);
>     ASSERT_EQ(gpu->wait(), fg::api::JobState::Succeeded) << c.name;
>     if (!gpu->gpu().used) {
>       no_gpu = gpu->gpu().why;
>       continue;
>     }
>     const double gpu_step = gpu->samples()[1].value - gpu->samples()[0].value;
>     // Each answer is right within its bound, and the two are apart by the step within a tenth
>     // of it. Rounded to float32 on the way in, the step would be nought.
>     for (int k = 0; k < 2; ++k) {
>       EXPECT_LE(std::fabs(gpu->samples()[k].value - ref_far->samples()[k].value),
>                 gpu->samples()[k].error_bound + ref_far->samples()[k].error_bound)
>           << c.name;
>     }
>     EXPECT_NEAR(gpu_step, step_mm, 1e-5) << c.name;
>     std::printf(
>         "[ measured ] %-18s the step is %.6g mm at the origin; far: reference %.6g, GPU %.6g "
>         "(stated bound %.3g mm, left to the processor %zu)\n",
>         c.name, step_mm, ref_step, gpu_step, gpu->samples()[0].error_bound,
>         static_cast<std::size_t>(gpu->gpu().left));
>   }
>   if (!no_gpu.empty()) GTEST_SKIP() << no_gpu;
> }
>
> // The check has to be able to fail. Here the far points are rounded to float32 before the GPU sees
> // them, which is the fault the step guards against: they move by up to 0.00006 mm along each axis,
> // and many answers leave their bound.
> TEST(FarFromOrigin, PointsRoundedToFloat32OnTheWayInAreSeen) {
>   Engines e;
>   const ScenePtr origin = loaded(*e.plain, "bracket.stp", read("step", "bracket.stp"));
>   ASSERT_NE(origin, nullptr);
>   ASSERT_NE(origin->program, nullptr);
>   const ScenePtr far = placed(*origin);
>   ASSERT_NE(far->program, nullptr);
>   const fg::Box3 box = far->program->bounds;
>   std::mt19937_64 rng(0x5eed'2001);
>   const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>   std::vector<fg::Vec3> right(2000);
>   std::vector<fg::Vec3> rounded(right.size());
>   for (std::size_t i = 0; i < right.size(); ++i) {
>     const fg::Vec3 size = box.hi - box.lo;
>     right[i] = box.lo + fg::Vec3{unit() * size.x, unit() * size.y, unit() * size.z};
>     rounded[i] = {static_cast<double>(static_cast<float>(right[i].x)),
>                   static_cast<double>(static_cast<float>(right[i].y)),
>                   static_cast<double>(static_cast<float>(right[i].z))};
>   }
>   const auto ref = e.plain->evaluate(far, right);
>   ASSERT_EQ(ref->wait(), fg::api::JobState::Succeeded);
>   fg::eval::EvalOptions quick;
>   quick.within_mm = kAllowed;
>   const auto gpu = e.card->evaluate(far, rounded, quick);
>   ASSERT_EQ(gpu->wait(), fg::api::JobState::Succeeded);
>   if (!gpu->gpu().used) GTEST_SKIP() << gpu->gpu().why;
>   std::size_t outside = 0;
>   for (std::size_t i = 0; i < right.size(); ++i) {
>     const Sample& r = ref->samples()[i];
>     const Sample& g = gpu->samples()[i];
>     outside += std::fabs(g.value - r.value) <= g.error_bound + r.error_bound ? 0 : 1;
>   }
>   EXPECT_GT(outside, right.size() / 20);
>   std::printf(
>       "[ measured ] rounded to float32 on the way in: %zu of %zu answers leave their bound\n",
>       outside, right.size());
> }
> ```
<!-- context:end -->

## Connections
- [[Engines]] - `contains` [EXTRACTED]
- [[Found_3]] - `contains` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[ScenePtr_2]] - `contains` [EXTRACTED]
- [[TEST()_45]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compare()_3]] - `contains` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cstdlib]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[gaps_of()]] - `contains` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[iterator]] - `imports` [EXTRACTED]
- [[like()]] - `contains` [EXTRACTED]
- [[loaded()_3]] - `contains` [EXTRACTED]
- [[map_20]] - `imports` [EXTRACTED]
- [[patch_id.h]] - `imports` [EXTRACTED]
- [[placed()_5]] - `contains` [EXTRACTED]
- [[placed_shape()]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[read()_6]] - `contains` [EXTRACTED]
- [[real()_1]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]
- [[written_there()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
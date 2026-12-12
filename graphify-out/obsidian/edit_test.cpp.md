---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# edit_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/edit_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp) · 838 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Steps #24, #26 and #27 in the engine (docs/specs/PHASE_1_5.md, marks 126 to 130, 135 and the
// state number behind 138 to 141): edits of a recognised round feature as field operations with
// undo, a change of a design in place, and the number that makes earlier results stale.
//
// The part is plate_features.stp, a plate of 78 x 46 x 10 whose features the generator made
// (tools/gen_step_fixtures.py, PLATE_FEATURES). After an edit the true distance near the edited
// feature is known in closed form, which is what the answers are held against.
```

> [!abstract]- Full source (838 lines)
> ```cpp
> // Steps #24, #26 and #27 in the engine (docs/specs/PHASE_1_5.md, marks 126 to 130, 135 and the
> // state number behind 138 to 141): edits of a recognised round feature as field operations with
> // undo, a change of a design in place, and the number that makes earlier results stale.
> //
> // The part is plate_features.stp, a plate of 78 x 46 x 10 whose features the generator made
> // (tools/gen_step_fixtures.py, PLATE_FEATURES). After an edit the true distance near the edited
> // feature is known in closed form, which is what the answers are held against.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <cmath>
> #include <cstdint>
> #include <cstring>
> #include <fstream>
> #include <iostream>
> #include <memory>
> #include <random>
> #include <sstream>
> #include <string>
> #include <utility>
> #include <vector>
>
> #include "fieldgeom/api/document.h"
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/feature/edit.h"
> #include "fieldgeom/feature/recognise.h"
> #include "fieldgeom/graph/feature.h"
> #include "fieldgeom/graph/fingerprint.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/graph/shape.h"
> #include "fieldgeom/view/witness.h"
>
> namespace {
>
> using fg::Vec3;
> using fg::api::Document;
> using fg::api::RoundEntry;
> using fg::feature::EditOp;
> using fg::feature::EditState;
> using fg::feature::RoundEdit;
> using fg::feature::RoundKind;
>
> std::shared_ptr<Document> open(const std::string& file) {
>   const auto engine = fg::api::Engine::create();
>   const auto job = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/" + file);
>   EXPECT_EQ(job->wait(), fg::api::JobState::Succeeded) << file << ": " << job->failure();
>   return Document::open(job->scene());
> }
>
> // The entry of the feature of this kind whose axis passes (x, y) as imported.
> RoundEntry entry(const Document& doc, RoundKind kind, double x, double y, double radius) {
>   for (const RoundEntry& e : doc.round_features()) {
>     if (e.feature.kind == kind && std::abs(e.feature.from.x - x) < 1e-9 &&
>         std::abs(e.feature.from.y - y) < 1e-9 && std::abs(e.feature.radius - radius) < 1e-9) {
>       return e;
>     }
>   }
>   ADD_FAILURE() << "no such feature at " << x << ", " << y;
>   return {};
> }
>
> RoundEdit resize(double radius) {
>   RoundEdit e;
>   e.op = EditOp::Resize;
>   e.radius = radius;
>   return e;
> }
> RoundEdit move(double x, double y) {
>   RoundEdit e;
>   e.op = EditOp::Move;
>   e.by = {x, y, 0.0};
>   return e;
> }
> RoundEdit removal() { return {}; }
>
> // ---- the true distance to the plate with one hole through it at (cx, cy), radius r. With
> // r = 0 the plate has no hole there. Exact for every point over or under the plate's outline.
> constexpr double kLength = 78.0;
> constexpr double kWidth = 46.0;
> constexpr double kThick = 10.0;
>
> double plate_with_hole(const Vec3& p, double cx, double cy, double r) {
>   const double rho = fg::hypot2(p.x - cx, p.y - cy);
>   const double side = std::min({p.x, kLength - p.x, p.y, kWidth - p.y});  // > 0 inside the outline
>   if (p.z > kThick || p.z < 0.0) {
>     const double up = p.z > kThick ? p.z - kThick : -p.z;
>     return rho >= r ? up : fg::hypot2(r - rho, up);
>   }
>   const double depth = std::min({p.z, kThick - p.z, side});
>   if (!(r > 0.0)) return -depth;     // no hole
>   if (rho < r) return r - rho;       // in the hole: the wall is the nearest
>   return -std::min(depth, rho - r);  // in the material
> }
>
> // The same part written as a design: a box, and a cylinder taken out of it.
> std::shared_ptr<const fg::compile::Program> as_design(double cx, double cy, double r) {
>   using fg::graph::Kind;
>   fg::graph::Graph g;
>   const fg::graph::NodeId box = g.add(Kind::Box, {}, {kLength, kWidth, kThick});
>   fg::graph::NodeId root =
>       g.add(Kind::Transform, {box}, {0.5 * kLength, 0.5 * kWidth, 0.5 * kThick});
>   if (r > 0.0) {
>     const fg::graph::NodeId drill = g.add(Kind::Cylinder, {}, {2.0 * r, kThick + 4.0});
>     const fg::graph::NodeId placed = g.add(Kind::Transform, {drill}, {cx, cy, 0.5 * kThick});
>     root = g.add(Kind::Difference, {root, placed}, {});
>   }
>   return fg::compile::compile(g, root).program;
> }
>
> struct Held {
>   std::uint64_t points = 0;
>   std::uint64_t outside_bound = 0;   // the true distance is not in the stated interval
>   std::uint64_t against_design = 0;  // the interval and that of the design have no value in common
>   std::uint64_t certified = 0;
>   std::uint64_t certified_wrong =
>       0;  // labelled certified, and farther from the truth than its bound
>   std::uint64_t bound_only = 0;
>   std::uint64_t unknown = 0;
>   double worst_certified = 0.0;
> };
>
> // Random points round the axis through (ax, ay), held against the closed form.
> Held hold(const fg::compile::Program& program, double ax, double ay, double reach, double cx,
>           double cy, double r, std::uint64_t seed) {
>   Held h;
>   const std::shared_ptr<const fg::compile::Program> design = as_design(cx, cy, r);
>   EXPECT_NE(design, nullptr);
>   if (design == nullptr) return h;
>   std::mt19937_64 rng(seed);
>   std::uniform_real_distribution<double> u(-1.0, 1.0);
>   for (int i = 0; i < 4000; ++i) {
>     const Vec3 p{ax + reach * u(rng), ay + reach * u(rng), 5.0 + 7.5 * u(rng)};
>     if (p.x <= 0.5 || p.x >= kLength - 0.5 || p.y <= 0.5 || p.y >= kWidth - 0.5) continue;
>     const double truth = plate_with_hole(p, cx, cy, r);
>     const fg::eval::Detail d = fg::eval::evaluate(program, p);
>     ++h.points;
>     const double slack = 1e-9;
>     if (truth < d.distance.lo() - slack || truth > d.distance.hi() + slack) ++h.outside_bound;
>     const fg::eval::Detail same = fg::eval::evaluate(*design, p);
>     if (same.distance.lo() > d.distance.hi() + slack ||
>         same.distance.hi() < d.distance.lo() - slack) {
>       ++h.against_design;
>     }
>     switch (d.sample.status) {
>       case fg::eval::Status::Certified: {
>         ++h.certified;
>         const double off = std::abs(d.sample.value - truth);
>         h.worst_certified = std::max(h.worst_certified, off);
>         if (off > d.sample.error_bound + slack) ++h.certified_wrong;
>         break;
>       }
>       case fg::eval::Status::BoundOnly:
>         ++h.bound_only;
>         break;
>       case fg::eval::Status::Unknown:
>         ++h.unknown;
>         break;
>     }
>   }
>   return h;
> }
>
> void report(const char* what, const Held& h) {
>   std::cout << "[ measured ] " << what << ": " << h.points << " points, " << h.outside_bound
>             << " outside the stated bound, " << h.against_design
>             << " against the same part as a design, " << h.certified
>             << " certified (the farthest from the "
>             << "truth by " << h.worst_certified << " mm), " << h.certified_wrong
>             << " certified and wrong, " << h.bound_only << " with a bound only, " << h.unknown
>             << " unknown\n";
> }
>
> // Marks 126 and 127: after a new size, a new place and a removal, every answer near the feature
> // holds the true distance within its stated bound, and no answer is called certified that is not.
> TEST(RoundEdits, DistancesNearAnEditHoldTheTruthAndCertifiedMeansCertified) {
>   const auto doc = open("step/plate_features.stp");
>   const RoundEntry hole = entry(*doc, RoundKind::Hole, 12.0, 12.0, 3.0);
>   std::string why;
>   {
>     const Held before = hold(*doc->scene()->program, 12.0, 12.0, 6.0, 12.0, 12.0, 3.0, 11);
>     report("as imported", before);
>     EXPECT_EQ(before.outside_bound, 0U);
>     EXPECT_EQ(before.against_design, 0U);
>     EXPECT_EQ(before.certified_wrong, 0U);
>   }
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, resize(4.5), why)) << why;
>   {
>     const Held h = hold(*doc->scene()->program, 12.0, 12.0, 6.5, 12.0, 12.0, 4.5, 12);
>     report("resized from 3 to 4.5", h);
>     EXPECT_EQ(h.outside_bound, 0U);
>     EXPECT_EQ(h.against_design, 0U);
>     EXPECT_EQ(h.certified_wrong, 0U);
>     EXPECT_EQ(h.unknown, 0U);
>   }
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, resize(2.0), why)) << why;
>   {
>     const Held h = hold(*doc->scene()->program, 12.0, 12.0, 6.0, 12.0, 12.0, 2.0, 13);
>     report("resized to 2", h);
>     EXPECT_EQ(h.outside_bound, 0U);
>     EXPECT_EQ(h.against_design, 0U);
>     EXPECT_EQ(h.certified_wrong, 0U);
>     EXPECT_EQ(h.unknown, 0U);
>   }
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, move(3.0, 2.0), why)) << why;
>   {
>     const Held h = hold(*doc->scene()->program, 14.0, 13.0, 7.0, 15.0, 14.0, 2.0, 14);
>     report("moved by (3, 2)", h);
>     EXPECT_EQ(h.outside_bound, 0U);
>     EXPECT_EQ(h.against_design, 0U);
>     EXPECT_EQ(h.certified_wrong, 0U);
>     EXPECT_EQ(h.unknown, 0U);
>   }
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, removal(), why)) << why;
>   {
>     const Held h = hold(*doc->scene()->program, 13.0, 13.0, 7.0, 12.0, 12.0, 0.0, 15);
>     report("removed", h);
>     EXPECT_EQ(h.outside_bound, 0U);
>     EXPECT_EQ(h.against_design, 0U);
>     EXPECT_EQ(h.certified_wrong, 0U);
>     EXPECT_EQ(h.unknown, 0U);
>   }
>   EXPECT_EQ(doc->size(), 5U) << "four edits, four steps";
> }
>
> std::uint64_t bits_at(const fg::api::Scene& scene, const Vec3& p) {
>   return fg::eval::evaluate(*scene.program, p).sample.patch.bits;
> }
>
> // Mark 128: a face the edit made names the edit, and every other face has the record it had.
> TEST(RoundEdits, NewFacesNameTheirEditAndUntouchedFacesKeepTheirRecord) {
>   const auto doc = open("step/plate_features.stp");
>   const std::shared_ptr<const fg::api::Scene> first = doc->scene();
>   // Places on faces no edit below touches: the wall of the blind hole, the top of the boss, the
>   // bottom of the plate, one of its sides, the wall of the pin.
>   const std::vector<Vec3> untouched{{48.0 + 3.5, 12.0, 7.0},  {48.0, 34.0, 16.0},
>                                     {60.0, 40.0, 0.0},        {0.0, 23.0, 5.0},
>                                     {66.0 + 2.0, 34.0, 14.0}, {40.0, 23.0, 10.0}};
>   std::vector<std::uint64_t> records;
>   for (const Vec3& p : untouched) records.push_back(bits_at(*first, p));
>   const RoundEntry hole = entry(*doc, RoundKind::Hole, 12.0, 12.0, 3.0);
>   const RoundEntry boss = entry(*doc, RoundKind::Boss, 48.0, 34.0, 4.0);
>   std::string why;
>   const auto same_records = [&](const char* after) {
>     const std::shared_ptr<const fg::api::Scene> now = doc->scene();
>     for (std::size_t i = 0; i < untouched.size(); ++i) {
>       EXPECT_EQ(bits_at(*now, untouched[i]), records[i]) << after << ", place " << i;
>     }
>   };
>   const auto names_edit = [&](const Vec3& p, const char* what) {
>     const std::shared_ptr<const fg::api::Scene> now = doc->scene();
>     const fg::eval::Sample s = fg::eval::evaluate(*now->program, p).sample;
>     EXPECT_LE(std::abs(s.value), 1e-9 + s.error_bound) << what << ": the place is on the part";
>     const fg::graph::Owner owner = fg::graph::owner_of(
>         now->features, now->graph, {fg::graph::NodeId{s.patch.node()}, s.patch.face()});
>     ASSERT_NE(owner.feature.v, 0U) << what << ": the face belongs to no feature";
>     const fg::graph::Feature* record = now->features.find(owner.feature);
>     ASSERT_NE(record, nullptr);
>     EXPECT_NE(record->name.find("edit of the"), std::string::npos) << what << ": " << record->name;
>     EXPECT_FALSE(fg::api::describe(*now, s.patch).known)
>         << what << ": the record does not name a face of the imported solid";
>   };
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, resize(4.5), why)) << why;
>   names_edit({12.0 + 4.5, 12.0, 5.0}, "the wall of the resized hole");
>   same_records("after the resize");
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, move(3.0, 0.0), why)) << why;
>   names_edit({15.0, 12.0 + 4.5, 4.0}, "the wall of the moved hole");
>   names_edit({12.0 - 2.0, 12.0, 10.0}, "the top of the plug, where the hole was");
>   same_records("after the move");
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, removal(), why)) << why;
>   names_edit({12.0, 12.0, 10.0}, "the top of the plug");
>   names_edit({12.0, 12.0, 0.0}, "the bottom of the plug");
>   same_records("after the removal");
>   ASSERT_TRUE(doc->edit(boss.solid, boss.index, resize(5.0), why)) << why;
>   names_edit({48.0 + 5.0, 34.0, 13.0}, "the side of the resized boss");
>   // The top of the boss was an imported face, and now it is the edit's.
>   names_edit({48.0, 34.0, 16.0}, "the top of the resized boss");
>   for (std::size_t i = 0; i < untouched.size(); ++i) {
>     if (i == 1) continue;  // the top of the boss: edited just now
>     EXPECT_EQ(bits_at(*doc->scene(), untouched[i]), records[i]) << "after the boss, place " << i;
>   }
> }
>
> // Mark 129: the state of the feature after each edit, the cases that reach a neighbour or the
> // outside of the part included, and the refusals.
> TEST(RoundEdits, EveryEditSaysWhatTheFeatureIsNow) {
>   const auto doc = open("step/plate_features.stp");
>   std::string why;
>   const auto now = [&](RoundKind kind, double x, double y, double r) {
>     return entry(*doc, kind, x, y, r).status;
>   };
>   const RoundEntry hole = entry(*doc, RoundKind::Hole, 12.0, 12.0, 3.0);
>   EXPECT_EQ(hole.status.state, EditState::Ok);
>   EXPECT_FALSE(hole.edited);
>
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, resize(4.5), why)) << why;
>   EXPECT_EQ(now(RoundKind::Hole, 12, 12, 3).state, EditState::Changed)
>       << now(RoundKind::Hole, 12, 12, 3).reason;
>   EXPECT_TRUE(now(RoundKind::Hole, 12, 12, 3).touched.empty());
>   // Every other feature is as it was imported.
>   for (const RoundEntry& e : doc->round_features()) {
>     if (e.index != hole.index) EXPECT_EQ(e.status.state, EditState::Ok);
>   }
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, move(3.0, 0.0), why)) << why;
>   EXPECT_EQ(now(RoundKind::Hole, 12, 12, 3).state, EditState::Changed);
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, removal(), why)) << why;
>   EXPECT_EQ(now(RoundKind::Hole, 12, 12, 3).state, EditState::Changed);
>   EXPECT_EQ(now(RoundKind::Hole, 12, 12, 3).reason, "removed");
>   EXPECT_TRUE(entry(*doc, RoundKind::Hole, 12, 12, 3).removed);
>
>   // Out of the part: a radius of 13 at 12 from two sides of the plate.
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, move(-3.0, 0.0), why)) << why;
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, resize(13.0), why)) << why;
>   {
>     const fg::feature::RoundStatus s = now(RoundKind::Hole, 12, 12, 3);
>     EXPECT_EQ(s.state, EditState::Ambiguous) << s.reason;
>     EXPECT_GE(s.touched.size(), 2U) << "two sides of the plate at least";
>     EXPECT_LT(s.shown, s.places);
>     EXPECT_GT(s.shown, 0U);
>   }
>   ASSERT_TRUE(doc->undo());
>   ASSERT_TRUE(doc->undo());
>   EXPECT_EQ(now(RoundKind::Hole, 12, 12, 3).reason, "removed") << "back at the removal";
>
>   // Into a neighbour: the hole of radius 4 at (30, 12) moved to (18, 12), 6 from the hole of
>   // radius 3 at (12, 12), which is there again after one more undo.
>   ASSERT_TRUE(doc->undo());
>   ASSERT_TRUE(doc->undo());
>   ASSERT_TRUE(doc->undo());
>   EXPECT_EQ(doc->at(), 0U);
>   const RoundEntry two = entry(*doc, RoundKind::Hole, 30.0, 12.0, 4.0);
>   ASSERT_TRUE(doc->edit(two.solid, two.index, move(-12.0, 0.0), why)) << why;
>   {
>     const fg::feature::RoundStatus s = now(RoundKind::Hole, 30, 12, 4);
>     EXPECT_EQ(s.state, EditState::Ambiguous) << s.reason;
>     ASSERT_FALSE(s.touched.empty());
>     // The face it reaches is the wall of the first hole.
>     const fg::api::PatchInfo info = fg::api::describe(*doc->scene(), s.touched.front());
>     EXPECT_TRUE(info.known);
>     bool wall = false;
>     for (const std::uint32_t f : hole.feature.faces)
>       wall = wall || (info.has_face && info.face == f);
>     EXPECT_TRUE(wall) << "the neighbour's wall is named";
>   }
>   // Off the part altogether: nothing of it shows.
>   ASSERT_TRUE(doc->edit(two.solid, two.index, move(-40.0, 0.0), why)) << why;
>   EXPECT_EQ(now(RoundKind::Hole, 30, 12, 4).state, EditState::Broken)
>       << now(RoundKind::Hole, 30, 12, 4).reason;
>   ASSERT_TRUE(doc->undo());
>   ASSERT_TRUE(doc->undo());
>
>   // The countersunk hole takes its countersink along, and a boss is edited the other way round.
>   const RoundEntry sunk = entry(*doc, RoundKind::Hole, 66.0, 12.0, 2.5);
>   ASSERT_TRUE(doc->edit(sunk.solid, sunk.index, resize(3.0), why)) << why;
>   EXPECT_EQ(now(RoundKind::Hole, 66, 12, 2.5).state, EditState::Changed)
>       << now(RoundKind::Hole, 66, 12, 2.5).reason;
>   const RoundEntry blind = entry(*doc, RoundKind::Hole, 48.0, 12.0, 3.5);
>   ASSERT_TRUE(doc->edit(blind.solid, blind.index, resize(2.5), why)) << why;
>   EXPECT_EQ(now(RoundKind::Hole, 48, 12, 3.5).state, EditState::Changed)
>       << now(RoundKind::Hole, 48, 12, 3.5).reason;
>   const RoundEntry boss = entry(*doc, RoundKind::Boss, 48.0, 34.0, 4.0);
>   ASSERT_TRUE(doc->edit(boss.solid, boss.index, resize(5.0), why)) << why;
>   EXPECT_EQ(now(RoundKind::Boss, 48, 34, 4).state, EditState::Changed)
>       << now(RoundKind::Boss, 48, 34, 4).reason;
>   ASSERT_TRUE(doc->edit(boss.solid, boss.index, move(0.0, 5.0), why)) << why;
>   EXPECT_EQ(now(RoundKind::Boss, 48, 34, 4).state, EditState::Changed)
>       << now(RoundKind::Boss, 48, 34, 4).reason;
>   ASSERT_TRUE(doc->edit(boss.solid, boss.index, removal(), why)) << why;
>   EXPECT_EQ(now(RoundKind::Boss, 48, 34, 4).reason, "removed");
>   // Where the boss stood the top of the plate is whole again.
>   {
>     const fg::eval::Sample s =
>         fg::eval::evaluate(*doc->scene()->program, Vec3{48.0, 34.0, 13.0}).sample;
>     EXPECT_NEAR(s.value, 3.0, 1e-9 + s.error_bound);
>   }
>
>   // What is not `recognized` is not edited, and the answer says why.
>   const std::size_t steps = doc->size();
>   const std::uint64_t state = doc->state();
>   const RoundEntry counterbore = entry(*doc, RoundKind::Hole, 12.0, 34.0, 5.0);
>   EXPECT_FALSE(doc->edit(counterbore.solid, counterbore.index, resize(6.0), why));
>   EXPECT_NE(why.find("unsupported"), std::string::npos) << why;
>   const RoundEntry cone = entry(*doc, RoundKind::Countersink, 66.0, 12.0, 2.5);
>   EXPECT_FALSE(doc->edit(cone.solid, cone.index, removal(), why));
>   EXPECT_NE(why.find("with its hole"), std::string::npos) << why;
>   EXPECT_FALSE(doc->edit(sunk.solid, sunk.index, move(0.0, 0.0), why));
>   RoundEdit along;
>   along.op = EditOp::Move;
>   along.by = {0.0, 0.0, 1.0};
>   EXPECT_FALSE(doc->edit(sunk.solid, sunk.index, along, why));
>   EXPECT_NE(why.find("axis"), std::string::npos) << why;
>   EXPECT_FALSE(doc->edit(sunk.solid, sunk.index, resize(-1.0), why));
>   EXPECT_FALSE(doc->edit(7, 0, removal(), why));
>   EXPECT_FALSE(doc->edit(sunk.solid, 99, removal(), why));
>   EXPECT_EQ(doc->size(), steps) << "a refused edit is no step";
>   EXPECT_EQ(doc->state(), state) << "and changes nothing";
>   {
>     // A wall that another feature crosses is ambiguous, and stays as it is.
>     const auto bar = open("step/cylinder_cross_hole.stp");
>     bool refused = false;
>     for (const RoundEntry& e : bar->round_features()) {
>       EXPECT_FALSE(bar->edit(e.solid, e.index, removal(), why));
>       refused = refused || why.find("ambiguous") != std::string::npos;
>     }
>     EXPECT_TRUE(refused);
>     EXPECT_EQ(bar->size(), 1U);
>   }
> }
>
> std::vector<std::uint64_t> answers(const fg::api::Scene& scene) {
>   std::vector<std::uint64_t> out;
>   std::mt19937_64 rng(77);
>   std::uniform_real_distribution<double> u(0.0, 1.0);
>   for (int i = 0; i < 600; ++i) {
>     const Vec3 p{-4.0 + 86.0 * u(rng), -4.0 + 54.0 * u(rng), -4.0 + 26.0 * u(rng)};
>     const fg::eval::Sample s = fg::eval::evaluate(*scene.program, p).sample;
>     std::uint64_t value = 0;
>     std::uint64_t bound = 0;
>     static_assert(sizeof(double) == sizeof(std::uint64_t));
>     std::memcpy(&value, &s.value, sizeof value);
>     std::memcpy(&bound, &s.error_bound, sizeof bound);
>     out.push_back(value);
>     out.push_back(bound);
>     out.push_back(s.patch.bits);
>     out.push_back(static_cast<std::uint64_t>(s.status));
>   }
>   return out;
> }
>
> std::string shape_text(const fg::api::Scene& scene) {
>   return fg::graph::to_json(fg::graph::Shape{scene.graph, scene.root, scene.features});
> }
>
> // Mark 130, and the number behind marks 138 to 141: undo gives the part back bit for bit, redo
> // gives the edit back, and the state number goes up every time and never comes back.
> TEST(RoundEdits, UndoGivesThePartBackAndTheStateNumberNeverGoesBack) {
>   const auto doc = open("step/plate_features.stp");
>   const std::shared_ptr<const fg::api::Scene> opened = doc->scene();
>   const std::string shape0 = shape_text(*opened);
>   const std::string code0 = fg::graph::fingerprint(opened->graph, opened->root).code;
>   const std::vector<std::uint64_t> answers0 = answers(*opened);
>   const RoundEntry hole = entry(*doc, RoundKind::Hole, 12.0, 12.0, 3.0);
>   const RoundEntry boss = entry(*doc, RoundKind::Boss, 48.0, 34.0, 4.0);
>   std::string why;
>   std::uint64_t state = doc->state();
>   EXPECT_EQ(state, 0U);
>   const auto stepped = [&](const char* what) {
>     EXPECT_EQ(doc->state(), state + 1) << what;
>     state = doc->state();
>   };
>   struct Step {
>     std::string shape;
>     std::string code;
>     std::vector<std::uint64_t> answers;
>   };
>   const auto code_now = [&] {
>     const std::shared_ptr<const fg::api::Scene> now = doc->scene();
>     return fg::graph::fingerprint(now->graph, now->root).code;
>   };
>   std::vector<Step> steps;
>   const std::vector<std::pair<const RoundEntry*, RoundEdit>> edits{
>       {&hole, resize(4.5)}, {&hole, move(3.0, 2.0)}, {&boss, resize(2.5)},
>       {&hole, removal()},   {&boss, removal()},
>   };
>   for (const auto& [which, edit] : edits) {
>     ASSERT_TRUE(doc->edit(which->solid, which->index, edit, why)) << why;
>     stepped("an edit");
>     steps.push_back({shape_text(*doc->scene()), code_now(), answers(*doc->scene())});
>     EXPECT_NE(steps.back().answers, answers0);
>     EXPECT_NE(steps.back().code, code0) << "an edited part is another part";
>   }
>   EXPECT_EQ(doc->label(1), "resize hole");
>   EXPECT_EQ(doc->label(5), "remove boss");
>   // Back, one step at a time.
>   for (std::size_t i = steps.size(); i-- > 0;) {
>     ASSERT_TRUE(doc->undo());
>     stepped("an undo");
>     const std::string& shape = i == 0 ? shape0 : steps[i - 1].shape;
>     const std::vector<std::uint64_t>& expected = i == 0 ? answers0 : steps[i - 1].answers;
>     EXPECT_EQ(shape_text(*doc->scene()), shape) << "undo of step " << i + 1;
>     EXPECT_EQ(code_now(), i == 0 ? code0 : steps[i - 1].code) << "undo of step " << i + 1;
>     EXPECT_EQ(answers(*doc->scene()), expected) << "undo of step " << i + 1;
>   }
>   EXPECT_FALSE(doc->undo());
>   EXPECT_EQ(doc->state(), state) << "an undo that does nothing is no change";
>   for (const RoundEntry& e : doc->round_features()) EXPECT_EQ(e.status.state, EditState::Ok);
>   // And forward again.
>   for (std::size_t i = 0; i < steps.size(); ++i) {
>     ASSERT_TRUE(doc->redo());
>     stepped("a redo");
>     EXPECT_EQ(shape_text(*doc->scene()), steps[i].shape) << "redo of step " << i + 1;
>     EXPECT_EQ(code_now(), steps[i].code) << "redo of step " << i + 1;
>     EXPECT_EQ(answers(*doc->scene()), steps[i].answers) << "redo of step " << i + 1;
>   }
>   EXPECT_FALSE(doc->redo());
>   // A new edit after two undos drops what was undone.
>   ASSERT_TRUE(doc->undo());
>   ASSERT_TRUE(doc->undo());
>   state = doc->state();
>   ASSERT_TRUE(doc->edit(boss.solid, boss.index, move(2.0, 0.0), why)) << why;
>   stepped("an edit after undo");
>   EXPECT_EQ(doc->size(), 5U);
>   EXPECT_FALSE(doc->redo());
>   // The imported solid was never touched: every scene of the row holds the one that was read.
>   EXPECT_EQ(doc->scene()->solids[0].set, opened->solids[0].set);
>   EXPECT_EQ(doc->scene()->import.parts.size(), opened->import.parts.size());
>   std::cout << "[ measured ] undo and redo: " << steps.size() << " edits, " << answers0.size() / 4
>             << " points each, every step back and forward gives the same bits; the state number "
>             << "ended at " << doc->state() << "\n";
> }
>
> std::string read_file(const std::string& path) {
>   std::ifstream in(path, std::ios::binary);
>   std::ostringstream text;
>   text << in.rdbuf();
>   return text.str();
> }
>
> // Mark 135 on the processor: a design changed in place answers bit for bit as the same file read
> // cold with that value. And the state number counts it.
> TEST(RoundEdits, ADesignChangedInPlaceAnswersAsTheFileReadColdWithThatValue) {
>   const auto doc = open("shape/milled_part.shape.json");
>   ASSERT_TRUE(doc->design());
>   std::string why;
>   const fg::api::NewSize sizes[] = {{"bore", 23.5}, {"hole", 7.0}};
>   ASSERT_TRUE(doc->set(sizes, why)) << why;
>   EXPECT_EQ(doc->state(), 1U);
>   EXPECT_EQ(doc->size(), 2U);
>   // The same file with the two values written into it, read as a new file.
>   std::string text = read_file(std::string(FG_TEST_DATA_DIR) + "/shape/milled_part.shape.json");
>   const auto put = [&](const std::string& from, const std::string& to) {
>     const std::size_t at = text.find(from);
>     ASSERT_NE(at, std::string::npos) << from;
>     text.replace(at, from.size(), to);
>   };
>   put("\"name\": \"bore\", \"value\": 20", "\"name\": \"bore\", \"value\": 23.5");
>   put("\"name\": \"hole\", \"value\": 6.6", "\"name\": \"hole\", \"value\": 7");
>   const std::shared_ptr<const fg::api::Scene> cold =
>       fg::api::shape_scene(text, "cold", fg::null_job_context());
>   ASSERT_NE(cold, nullptr);
>   ASSERT_NE(cold->program, nullptr);
>   const std::shared_ptr<const fg::api::Scene> warm = doc->scene();
>   std::mt19937_64 rng(5);
>   std::uniform_real_distribution<double> u(0.0, 1.0);
>   const fg::Box3 box = cold->program->bounds;
>   std::uint64_t differ = 0;
>   const int points = 2000;
>   for (int i = 0; i < points; ++i) {
>     const Vec3 p{box.lo.x + (box.hi.x - box.lo.x) * u(rng),
>                  box.lo.y + (box.hi.y - box.lo.y) * u(rng),
>                  box.lo.z + (box.hi.z - box.lo.z) * u(rng)};
>     const fg::eval::Sample a = fg::eval::evaluate(*warm->program, p).sample;
>     const fg::eval::Sample b = fg::eval::evaluate(*cold->program, p).sample;
>     differ += a == b ? 0 : 1;
>   }
>   EXPECT_EQ(differ, 0U);
>   std::cout << "[ measured ] a design changed in place against the file read cold: " << points
>             << " points, " << differ << " differ\n";
>   // Refusals change nothing.
>   const fg::api::NewSize wrong[] = {{"no_such_size", 1.0}};
>   EXPECT_FALSE(doc->set(wrong, why));
>   EXPECT_EQ(doc->state(), 1U);
>   ASSERT_TRUE(doc->undo());
>   EXPECT_EQ(doc->state(), 2U);
>   // An import has no parameters, and a design has no imported features.
>   EXPECT_TRUE(doc->round_features().empty());
>   const auto plate = open("step/plate_features.stp");
>   EXPECT_FALSE(plate->set(sizes, why));
>   EXPECT_FALSE(plate->design());
> }
>
> // Mark 135 on the GPU: after a change in place the GPU's answers lie within their stated bound of
> // what the reference gives for the same file read cold with that value.
> TEST(RoundEdits, AfterAChangeInPlaceTheGpuAnswersWithinItsBound) {
>   fg::api::EngineConfig config;
>   config.gpu = true;
>   const auto engine = fg::api::Engine::create(config);
>   const std::string path = std::string(FG_TEST_DATA_DIR) + "/shape/milled_part.shape.json";
>   const auto job = engine->load_file(path);
>   ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded) << job->failure();
>   const auto doc = Document::open(job->scene());
>   fg::eval::EvalOptions quick;
>   quick.within_mm = 1e-3;
>   std::mt19937_64 rng(135);
>   std::uniform_real_distribution<double> u(-0.1, 1.1);
>   const fg::Box3 box = job->scene()->program->bounds;
>   std::vector<Vec3> points;
>   for (int i = 0; i < 4000; ++i) {
>     points.push_back({box.lo.x + (box.hi.x - box.lo.x) * u(rng),
>                       box.lo.y + (box.hi.y - box.lo.y) * u(rng),
>                       box.lo.z + (box.hi.z - box.lo.z) * u(rng)});
>   }
>   // The model is on the GPU before the change.
>   const auto before = engine->evaluate(doc->scene(), points, quick);
>   ASSERT_EQ(before->wait(), fg::api::JobState::Succeeded);
>   if (!before->gpu().used) GTEST_SKIP() << before->gpu().why;
>   std::string why;
>   const fg::api::NewSize sizes[] = {{"bore", 23.5}, {"hole", 7.0}};
>   ASSERT_TRUE(doc->set(sizes, why)) << why;
>   const auto after = engine->evaluate(doc->scene(), points, quick);
>   ASSERT_EQ(after->wait(), fg::api::JobState::Succeeded);
>   ASSERT_TRUE(after->gpu().used) << after->gpu().why;
>   ASSERT_EQ(after->samples().size(), points.size());
>
>   std::string text = read_file(path);
>   const auto put = [&](const std::string& from, const std::string& to) {
>     const std::size_t at = text.find(from);
>     ASSERT_NE(at, std::string::npos) << from;
>     text.replace(at, from.size(), to);
>   };
>   put("\"name\": \"bore\", \"value\": 20", "\"name\": \"bore\", \"value\": 23.5");
>   put("\"name\": \"hole\", \"value\": 6.6", "\"name\": \"hole\", \"value\": 7");
>   const std::shared_ptr<const fg::api::Scene> cold =
>       fg::api::shape_scene(text, "cold", fg::null_job_context());
>   ASSERT_NE(cold, nullptr);
>   const std::shared_ptr<const fg::compile::Program> truth = cold->field();
>   ASSERT_NE(truth, nullptr);
>   std::uint64_t compared = 0;
>   std::uint64_t outside = 0;
>   std::uint64_t other_side = 0;
>   double widest = 0.0;
>   for (std::size_t i = 0; i < points.size(); ++i) {
>     const fg::eval::Sample want = fg::eval::evaluate(*truth, points[i]).sample;
>     const fg::eval::Sample& got = after->samples()[i];
>     if (want.status != fg::eval::Status::Certified || got.status != fg::eval::Status::Certified) {
>       continue;
>     }
>     ++compared;
>     const double room = got.error_bound + want.error_bound;
>     if (!(std::abs(got.value - want.value) <= room)) ++outside;
>     if (std::abs(want.value) > room && (got.value < 0.0) != (want.value < 0.0)) ++other_side;
>     widest = std::max(widest, got.error_bound);
>   }
>   EXPECT_GT(compared, points.size() / 2);
>   EXPECT_EQ(outside, 0U);
>   EXPECT_EQ(other_side, 0U);
>   const fg::api::GpuUse& use = after->gpu();
>   EXPECT_GT(use.points - use.left, 0U);
>   std::cout << "[ measured ] after a change of two sizes in place, on " << use.device << ": "
>             << use.points - use.left << " of " << use.points << " points answered by the GPU, "
>             << compared << " certified by both and compared with the file read cold, " << outside
>             << " outside the stated bound, " << other_side << " on the other side, widest bound "
>             << widest << " mm; preparing the changed model took " << use.preparing << " s\n";
> }
>
> // The list every client gets.
> TEST(RoundEdits, TheListWithStatesIsOneJsonForEveryClient) {
>   const auto doc = open("step/plate_features.stp");
>   const RoundEntry hole = entry(*doc, RoundKind::Hole, 12.0, 12.0, 3.0);
>   std::string why;
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, resize(4.5), why)) << why;
>   const std::string text = doc->round_features_json();
>   EXPECT_NE(text.find("\"state\": 1"), std::string::npos) << text.substr(0, 300);
>   EXPECT_NE(text.find("\"recognized\": 8"), std::string::npos);
>   EXPECT_NE(text.find("\"state\": \"changed\""), std::string::npos);
>   EXPECT_NE(text.find("\"radius\": 4.5"), std::string::npos);
>   EXPECT_EQ(doc->round_features_json(), text);
> }
>
> // Mark 128 for a part that stands in an assembly twice. An edit adds placements of its own (its
> // plug and its cutter, under each placement of the part). The placements that were there keep
> // their numbers, so every face the edit did not touch keeps its record in both.
> TEST(RoundEdits, ThePlacementsOfAnAssemblyKeepTheirNumbersThroughAnEdit) {
>   const auto engine = fg::api::Engine::create();
>   const auto job = engine->load_file(std::string(FG_TEST_DATA_DIR) + "/step/plate_features.stp");
>   ASSERT_EQ(job->wait(), fg::api::JobState::Succeeded);
>   const std::shared_ptr<const fg::api::Scene> part = job->scene();
>   // The plate where it is, and once more 60 mm along y.
>   fg::graph::Shape two{part->graph, part->root, part->features};
>   const fg::graph::NodeId first =
>       two.graph.add(fg::graph::Kind::Transform, {part->root}, {0.0, 0.0, 0.0});
>   const fg::graph::NodeId second =
>       two.graph.add(fg::graph::Kind::Transform, {part->root}, {0.0, 60.0, 0.0});
>   two.root = two.graph.add(fg::graph::Kind::Union, {first, second}, {});
>   std::string why;
>   const std::shared_ptr<const fg::api::Scene> pair = fg::api::edited(*part, two, why);
>   ASSERT_NE(pair, nullptr) << why;
>   const std::size_t placements = pair->program->instances.size();
>   ASSERT_GE(placements, 3U);
>
>   const auto doc = Document::open(pair);
>   const RoundEntry hole = entry(*doc, RoundKind::Hole, 12.0, 12.0, 3.0);
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, resize(4.5), why)) << why;
>   const std::shared_ptr<const fg::api::Scene> after = doc->scene();
>   ASSERT_GT(after->program->instances.size(), placements) << "the edit has placements of its own";
>   for (std::size_t i = 0; i < placements; ++i) {
>     EXPECT_EQ(after->program->instances[i], pair->program->instances[i]) << i;
>   }
>
>   // Away from the edited hole, in both placements: the same record, bit for bit.
>   std::mt19937_64 rng(128);
>   std::uniform_real_distribution<double> u(0.0, 1.0);
>   const fg::Box3 box = pair->program->bounds;
>   std::uint64_t compared = 0;
>   std::uint64_t in_second = 0;
>   std::uint64_t differ = 0;
>   std::uint64_t edit_faces = 0;
>   for (int i = 0; i < 6000; ++i) {
>     const Vec3 p{box.lo.x + (box.hi.x - box.lo.x) * u(rng),
>                  box.lo.y + (box.hi.y - box.lo.y) * u(rng),
>                  box.lo.z + (box.hi.z - box.lo.z) * u(rng)};
>     const fg::eval::Sample was = fg::eval::evaluate(*pair->program, p).sample;
>     const fg::eval::Sample now = fg::eval::evaluate(*after->program, p).sample;
>     const double to_hole =
>         std::min(fg::hypot2(p.x - 12.0, p.y - 12.0), fg::hypot2(p.x - 12.0, p.y - 72.0));
>     // The nearest face can be one the edit made: it names a new placement. Deep in the plate
>     // that also happens a little beyond the hole, where the new wall is nearer than both sides.
>     if (!now.patch.none() && now.patch.instance() >= placements) {
>       ++edit_faces;
>       continue;
>     }
>     if (to_hole < 4.5 + 3.0) continue;  // the old wall was the nearest face here, and it is gone
>     if (was.patch.none() || now.patch.none()) continue;
>     ++compared;
>     if (was.patch.instance() == 2) ++in_second;
>     if (was.patch.bits != now.patch.bits) ++differ;
>   }
>   EXPECT_GT(compared, 3000U);
>   EXPECT_GT(in_second, 1000U);
>   EXPECT_GT(edit_faces, 20U);
>   EXPECT_EQ(differ, 0U);
>   // Undo gives the placements back as they were, and a second edit numbers on from there.
>   ASSERT_TRUE(doc->undo());
>   EXPECT_EQ(doc->scene()->program->instances.size(), placements);
>   ASSERT_TRUE(doc->redo());
>   const RoundEntry other = entry(*doc, RoundKind::Hole, 30.0, 12.0, 4.0);
>   const std::size_t with_one = doc->scene()->program->instances.size();
>   ASSERT_TRUE(doc->edit(other.solid, other.index, removal(), why)) << why;
>   const auto last = doc->scene();
>   for (std::size_t i = 0; i < with_one; ++i) {
>     EXPECT_EQ(last->program->instances[i], after->program->instances[i]) << i;
>   }
>   std::cout << "[ measured ] the plate placed twice, one hole resized: " << placements
>             << " placements before, " << after->program->instances.size() << " after, the first "
>             << placements << " unchanged; " << compared << " points away from the edit ("
>             << in_second << " in the second placement), " << differ
>             << " records differ; near the hole " << edit_faces
>             << " points name a face the edit made\n";
> }
>
> // Mark 100 for an edit of an imported part: the kept points are made again in the boxes of the
> // edit's own pieces only. What comes out has the cells of a new cache, and every point of it holds
> // against the edited field.
> TEST(RoundEdits, TheKeptPointsAreFilledAgainOnlyNearTheEdit) {
>   const auto doc = open("step/plate_features.stp");
>   const std::shared_ptr<const fg::api::Scene> before = doc->scene();
>   const auto reference = fg::eval::make_reference_evaluator(before->program);
>   fg::view::WitnessOptions options;
>   options.spacing = 1.0;
>   fg::view::WitnessCache cache =
>       fg::view::witnesses(*before->program, *reference, options, fg::null_job_context());
>   ASSERT_FALSE(cache.points.empty()) << cache.note;
>   options.levels = cache.cells.levels;
>   const std::size_t cells_before = cache.cells.cells.size();
>
>   const RoundEntry hole = entry(*doc, RoundKind::Hole, 12.0, 12.0, 3.0);
>   std::string why;
>   ASSERT_TRUE(doc->edit(hole.solid, hole.index, resize(4.5), why)) << why;
>   const std::shared_ptr<const fg::api::Scene> after = doc->scene();
>   const auto edited = fg::eval::make_reference_evaluator(after->program);
>   const std::vector<fg::Box3> dirty =
>       fg::view::dirty_boxes(*before->program, *after->program, 2.0 * cache.cells.half_diagonal());
>   ASSERT_FALSE(dirty.empty());
>   for (const fg::Box3& d : dirty) {
>     // Around the hole at (12, 12), and nowhere near the far end of the plate.
>     EXPECT_LT(d.hi.x, 24.0);
>     EXPECT_LT(d.hi.y, 24.0);
>   }
>   const fg::view::Refilled did =
>       fg::view::refill(cache, *after->program, *edited, dirty, options, fg::null_job_context());
>   ASSERT_TRUE(did.done);
>   EXPECT_GT(did.cells, 0U);
>   EXPECT_LT(did.cells, cells_before / 4);
>   const fg::view::WitnessCache fresh =
>       fg::view::witnesses(*after->program, *edited, options, fg::null_job_context());
>   EXPECT_EQ(cache.cells.cells, fresh.cells.cells);
>   EXPECT_EQ(cache.open, fresh.open);
>   ASSERT_EQ(cache.points.size(), fresh.points.size());
>   // The points that were kept were made from the part before the edit. Each is held against the
>   // edited field, as mark 98 holds the points of a new cache.
>   std::uint64_t off = 0;
>   std::uint64_t other_record = 0;
>   std::uint64_t other_normal = 0;
>   std::uint64_t over_certified = 0;
>   std::uint64_t on_an_edge = 0;  // witnesses that took the face of one side of an edge
>   for (const fg::view::Witness& w : cache.points) {
>     const fg::eval::Detail there = fg::eval::evaluate(*after->program, w.point);
>     const double least = there.distance.lo() > 0.0   ? there.distance.lo()
>                          : there.distance.hi() < 0.0 ? -there.distance.hi()
>                                                      : 0.0;
>     off += least > w.bound + 1e-12;
>     // On an edge the record and the normal are those of one of the faces that meet there: the
>     // reference's a hair inside or a hair outside (as mark 98 has it, tests/view_test.cpp).
>     bool same_record = w.patch == there.sample.patch;
>     bool same_normal = dot(w.normal, there.sample.gradient) >= 1.0 - 1e-9;
>     if (!same_record || !same_normal) {
>       ++on_an_edge;
>       for (const double side : {-1.0, 1.0}) {
>         const fg::eval::Detail beside = fg::eval::evaluate(
>             *after->program, w.point + side * 4.0 * cache.tolerance * there.sample.gradient);
>         if (w.patch == beside.sample.patch && dot(w.normal, beside.sample.gradient) >= 1.0 - 1e-9) {
>           same_record = same_normal = true;
>         }
>       }
>     }
>     other_record += !same_record;
>     other_normal += !same_normal;
>     over_certified += w.status == fg::eval::Status::Certified &&
>                       there.sample.status != fg::eval::Status::Certified;
>   }
>   EXPECT_EQ(off, 0U);
>   EXPECT_EQ(other_record, 0U);
>   EXPECT_EQ(other_normal, 0U);
>   EXPECT_EQ(over_certified, 0U);
>   // They are not the bits of a new cache: the edited field reaches the same faces through another
>   // expression, and a point may stop a little elsewhere in its cell. How far apart is reported.
>   std::uint64_t differ = 0;
>   double apart = 0.0;
>   for (std::size_t n = 0; n < fresh.points.size(); ++n) {
>     if (cache.points[n] == fresh.points[n]) continue;
>     ++differ;
>     apart = std::max(apart, norm(cache.points[n].point - fresh.points[n].point));
>   }
>   std::cout << "[ measured ] plate_features.stp, hole resized 3 to 4.5, points 1 mm apart: "
>             << dirty.size() << " dirty boxes, " << did.cells << " of " << cells_before
>             << " cells filled again, " << did.asked << " points asked against " << fresh.asked
>             << " for a new cache; of " << cache.points.size() << " points " << off
>             << " off their bound, " << other_record << " with another record, " << other_normal
>             << " with another normal, " << on_an_edge << " on an edge took the face of one side, "
>             << over_certified << " certified too much; " << differ
>             << " are not the bits of a new cache, at most " << apart << " mm apart\n";
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Fingerprint_3]] - `imports` [EXTRACTED]
- [[Held]] - `contains` [EXTRACTED]
- [[Memory_4]] - `imports` [EXTRACTED]
- [[TEST()_10]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[answers()]] - `contains` [EXTRACTED]
- [[as_design()]] - `contains` [EXTRACTED]
- [[bits_at()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[document.h]] - `imports` [EXTRACTED]
- [[edit.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[entry()_1]] - `contains` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[feature.h]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[hold()]] - `contains` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[move()]] - `contains` [EXTRACTED]
- [[open()_1]] - `contains` [EXTRACTED]
- [[plate_with_hole()]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[read_file()_4]] - `contains` [EXTRACTED]
- [[recognise.h]] - `imports` [EXTRACTED]
- [[removal()]] - `contains` [EXTRACTED]
- [[report()_1]] - `contains` [EXTRACTED]
- [[resize()]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[shape_text()]] - `contains` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[witness.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
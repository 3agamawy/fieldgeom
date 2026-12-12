---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# assembly_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/assembly_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp) · 519 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `a56fe08aa` · Assemblies: a solid that is certainly farther is not asked
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-05 · `83c345c0e` · api: a scene, an import as one field with its assembly (P2 step 9)

Opening comment:

```cpp
// Tests for an import as one field (docs/specs/P2.md, section 2.2 step 9, criteria 12 and 18): a
// part that is used many times is stored once, every placement is right, a result names its
// occurrence, and where parts touch the result says bound-only.
//
// The reference shares nothing with the scene. It is every placed part once more as a primitive
// (the sizes of tools/gen_step_fixtures.py) under the placement the importer's own walk of the
// assembly gives, each compiled alone. Outside all parts the smallest of their distances is the
// true distance to the assembly.
```

> [!abstract]- Full source (519 lines)
> ```cpp
> // Tests for an import as one field (docs/specs/P2.md, section 2.2 step 9, criteria 12 and 18): a
> // part that is used many times is stored once, every placement is right, a result names its
> // occurrence, and where parts touch the result says bound-only.
> //
> // The reference shares nothing with the scene. It is every placed part once more as a primitive
> // (the sizes of tools/gen_step_fixtures.py) under the placement the importer's own walk of the
> // assembly gives, each compiled alone. Outside all parts the smallest of their distances is the
> // true distance to the assembly.
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <chrono>
> #include <cmath>
> #include <iostream>
> #include <memory>
> #include <random>
> #include <string>
> #include <vector>
>
> #include "brep_support.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace {
>
> using fg::Box3;
> using fg::Frame3;
> using fg::Vec3;
> using fg::api::PatchInfo;
> using fg::compile::Compiled;
> using fg::compile::Program;
> using fg::eval::Detail;
> using fg::eval::Status;
> using namespace fg::test;
> using ScenePtr = std::shared_ptr<const fg::api::Scene>;
>
> constexpr std::uint64_t kSeed = 0x5eed'a55e;
> const char* const kAssemblies[] = {"assembly_nauo.stp", "assembly_mapped.stp",
>                                    "assembly_swapped.stp"};
>
> ScenePtr scene_of(const std::string& file) {
>   return fg::api::build_scene(import_step(file), fg::null_job_context());
> }
>
> // The three parts of the plate-and-bolts assembly as primitives, each in its own frame.
> NodeId part_twin(Graph& g, const std::string& name) {
>   if (name == "plate") return box_between(g, {0, 0, 0}, {80.0, 60.0, 8.0});
>   if (name == "bolt") return cylinder_at(g, {0, 0, 0}, {0, 0, 1}, 4.0, 0.0, 20.0);
>   if (name == "pin") return moved(g, g.add(Kind::Cone, {}, {3.0, 5.0, 12.0}), {0.0, 0.0, 6.0});
>   return NodeId{};
> }
>
> // One placed part of the reference.
> struct RefPart {
>   std::uint32_t part = 0;
>   std::vector<const fg::io::Occurrence*> path;
>   std::shared_ptr<const Program> program;
> };
> std::vector<RefPart> reference(const fg::io::ImportResult& r) {
>   std::vector<RefPart> out;
>   const bool whole = fg::io::visit(r.assembly, 1000, [&](const fg::io::Placed& placed) {
>     const fg::io::Component& c = r.assembly.components[placed.component];
>     if (c.part < 0) return;
>     Graph g;
>     const NodeId twin = part_twin(g, r.parts[static_cast<std::size_t>(c.part)].name);
>     EXPECT_NE(twin.v, 0U) << r.parts[static_cast<std::size_t>(c.part)].name;
>     const Frame3& f = placed.to_root;
>     const NodeId root = g.add(Kind::Transform, {twin},
>                               {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z, f.y.x,
>                                f.y.y, f.y.z, f.z.x, f.z.y, f.z.z});
>     const Compiled compiled = fg::compile::compile(g, root);
>     EXPECT_NE(compiled.program, nullptr);
>     out.push_back({static_cast<std::uint32_t>(c.part), placed.path, compiled.program});
>   });
>   EXPECT_TRUE(whole);
>   return out;
> }
>
> // What the reference knows about a point.
> struct Truth {
>   double value = 0.0;       // the smallest part distance
>   double second = 0.0;      // the next smallest
>   std::size_t nearest = 0;  // the placed part that gives the smallest
>   // How far the nearest part's closest point is from every other part. Positive: that point is
>   // on the surface of the assembly, so `value` is the true signed distance. Zero or negative: it
>   // lies on or in another part, a contact.
>   double margin = 0.0;
> };
> constexpr double kInf = std::numeric_limits<double>::infinity();
> Truth truth(const std::vector<RefPart>& parts, Vec3 p) {
>   Truth t;
>   t.value = kInf;
>   t.second = kInf;
>   Vec3 closest;
>   for (std::size_t i = 0; i < parts.size(); ++i) {
>     const Detail d = fg::eval::evaluate(*parts[i].program, p);
>     EXPECT_TRUE(d.has_closest);
>     if (d.sample.value < t.value) {
>       t.second = t.value;
>       t.value = d.sample.value;
>       t.nearest = i;
>       closest = d.closest.mid();
>     } else {
>       t.second = std::min(t.second, d.sample.value);
>     }
>   }
>   t.margin = kInf;
>   for (std::size_t i = 0; i < parts.size(); ++i) {
>     if (i == t.nearest) continue;
>     t.margin = std::min(t.margin, fg::eval::evaluate(*parts[i].program, closest).sample.value);
>   }
>   return t;
> }
> constexpr double kClear = 1e-6;    // a closest point this far from every other part is clear
> constexpr double kTouch = 1e-9;    // one this near to another part, or inside it, is a contact
> constexpr double kCompare = 1e-9;  // the twins are not the file's numbers to the last bit
>
> Box3 box_of(const std::vector<RefPart>& parts) {
>   Box3 all = parts.at(0).program->bounds;
>   for (const RefPart& part : parts) all = fg::hull(all, part.program->bounds);
>   return all;
> }
>
> // Points all over a box twice the size of the assembly, and points near the two large faces of
> // the plate (z = 0 and z = 8) over each part, where the parts touch.
> std::vector<Vec3> assembly_points(const std::vector<RefPart>& parts, std::mt19937_64& rng,
>                                   int count) {
>   const Box3 all = box_of(parts);
>   const Vec3 centre = 0.5 * (all.lo + all.hi);
>   const Vec3 half = all.hi - centre;
>   std::vector<Vec3> out;
>   for (int i = 0; i < count; ++i) {
>     if (i % 2 == 0) {
>       out.push_back(centre + Vec3{2 * half.x * between(rng, -1, 1),
>                                   2 * half.y * between(rng, -1, 1),
>                                   2 * half.z * between(rng, -1, 1)});
>       continue;
>     }
>     const Box3& b = parts[rng() % parts.size()].program->bounds;
>     const double face = (rng() % 2 == 0) ? 0.0 : 8.0;
>     const double off = std::pow(10.0, between(rng, -5.0, 0.3)) * ((rng() % 2 == 0) ? 1.0 : -1.0);
>     out.push_back({between(rng, b.lo.x - 1.0, b.hi.x + 1.0),
>                    between(rng, b.lo.y - 1.0, b.hi.y + 1.0), face + off});
>   }
>   return out;
> }
>
> std::string names(const std::vector<const fg::io::Occurrence*>& path) {
>   std::string out;
>   for (const fg::io::Occurrence* o : path) out += (out.empty() ? "" : "/") + o->name;
>   return out;
> }
>
> // ----------------------------------------------------------------------------- structure
> // Three solids, nine placements: the file's parts are stored once and placed by Transform
> // nodes, and the leaves of the program are the placed parts of the importer's own walk.
> TEST(Assembly, EachSolidIsStoredOnceAndPlacedByItsOccurrences) {
>   for (const char* file : kAssemblies) {
>     SCOPED_TRACE(file);
>     const ScenePtr scene = scene_of(file);
>     ASSERT_NE(scene, nullptr);
>     ASSERT_NE(scene->program, nullptr);
>     for (const fg::Diagnostic& d : scene->diagnostics.items())
>       ADD_FAILURE() << d.code << ": " << d.message;
>     EXPECT_EQ(scene->solids.size(), 3U);
>     EXPECT_EQ(scene->program->face_sets.size(), 3U);
>     EXPECT_EQ(scene->occurrences.size(), 9U);
>     EXPECT_EQ(scene->components.size(), scene->import.assembly.components.size());
>
>     std::vector<std::string> expected;
>     for (const RefPart& part : reference(scene->import)) {
>       expected.push_back(scene->import.parts[part.part].name + " at " + names(part.path));
>     }
>     std::vector<std::string> got;
>     for (const fg::compile::Leaf& leaf : scene->program->leaves) {
>       const PatchInfo info = fg::api::describe(*scene, fg::compile::patch_of(leaf, 0));
>       ASSERT_TRUE(info.known);
>       EXPECT_EQ(info.root, scene->import.assembly.roots.at(0));
>       got.push_back(scene->import.parts[info.part].name + " at " +
>                     fg::api::path_text(*scene, info));
>     }
>     std::sort(expected.begin(), expected.end());
>     std::sort(got.begin(), got.end());
>     EXPECT_EQ(got, expected);
>     EXPECT_EQ(got.size(), 9U);
>   }
> }
>
> // ------------------------------------------------------------------- criteria 12 and 18
> // Where the nearest part's closest point is clear of the other parts the result is certified,
> // equals the smallest part distance and names the right occurrence. Where that point lies on or
> // in another part the result is bound-only. No result of any status says more than is true.
> TEST(Assembly, ClearPointsAreCertifiedAndContactsAreBoundOnly) {
>   const int count = full_tier() ? 40000 : 4000;
>   for (const char* file : kAssemblies) {
>     SCOPED_TRACE(file);
>     const ScenePtr scene = scene_of(file);
>     ASSERT_NE(scene, nullptr);
>     ASSERT_NE(scene->program, nullptr);
>     const std::vector<RefPart> parts = reference(scene->import);
>     ASSERT_EQ(parts.size(), 9U);
>     std::mt19937_64 rng(kSeed);
>     int clear = 0;
>     int contact = 0;
>     int named = 0;
>     int certified = 0;
>     int bound_only = 0;
>     int unknown = 0;
>     int failures = 0;
>     double widest = 0.0;
>     for (const Vec3& p : assembly_points(parts, rng, count)) {
>       const Truth t = truth(parts, p);
>       const Detail got = fg::eval::evaluate(*scene->program, p);
>       const fg::eval::Sample& s = got.sample;
>       certified += s.status == Status::Certified ? 1 : 0;
>       bound_only += s.status == Status::BoundOnly ? 1 : 0;
>       unknown += s.status == Status::Unknown ? 1 : 0;
>       const auto fail = [&](const char* what) {
>         if (++failures <= 10) {
>           ADD_FAILURE() << what << " at (" << p.x << ", " << p.y << ", " << p.z << "): value "
>                         << s.value << " +- " << s.error_bound << " " << to_string(s.status)
>                         << ", reference " << t.value << ", margin " << t.margin;
>         }
>       };
>       // Every status: the sign that is claimed is the true one, and no more distance is claimed
>       // than there is. Inside, the true distance is at least the nearest part's.
>       if (s.value > s.error_bound && t.value < -kCompare) fail("claimed outside");
>       if (s.value < -s.error_bound && t.value > kCompare) fail("claimed inside");
>       if (std::abs(s.value) - s.error_bound > std::abs(t.value) + kCompare) fail("too far");
>
>       if (t.margin > kClear) {
>         ++clear;
>         if (s.status != Status::Certified) {
>           fail("not certified");
>           continue;
>         }
>         widest = std::max(widest, s.error_bound);
>         if (std::abs(s.value - t.value) > s.error_bound + kCompare) fail("outside its bound");
>         if (t.second - t.value <= kClear) continue;
>         ++named;
>         const PatchInfo info = fg::api::describe(*scene, s.patch);
>         std::vector<const fg::io::Occurrence*> path;
>         for (const std::uint32_t o : info.path) path.push_back(&fg::api::occurrence(*scene, o));
>         if (!info.known || info.part != parts[t.nearest].part || path != parts[t.nearest].path) {
>           fail("wrong occurrence");
>         }
>       } else if (t.margin <= kTouch) {
>         ++contact;
>         if (s.status != Status::BoundOnly) fail("a contact that is not bound-only");
>       } else if (s.status == Status::Certified &&
>                  std::abs(s.value - t.value) > s.error_bound + kCompare) {
>         fail("outside its bound");
>       }
>     }
>     EXPECT_EQ(failures, 0);
>     EXPECT_GT(clear, count / 2);
>     EXPECT_GT(contact, count / 40);
>     EXPECT_GT(named, count / 2);
>     EXPECT_EQ(unknown, 0);
>     std::cout << "[ assembly ] " << file << ", seed 0x" << std::hex << kSeed << std::dec << ", "
>               << count << " points: " << certified << " certified, " << bound_only
>               << " bound-only, " << unknown << " unknown; " << clear << " clear, " << contact
>               << " at contacts, " << named << " occurrences checked; widest certified bound "
>               << widest << " mm\n";
>   }
> }
>
> // --------------------------------------------------------------------------- one part
> // A file with one part and no assembly: the field is the solid itself, placed by nothing.
> TEST(Scene, APartAloneIsItsSolid) {
>   const ScenePtr scene = scene_of("bracket.stp");
>   ASSERT_NE(scene, nullptr);
>   ASSERT_NE(scene->program, nullptr);
>   EXPECT_TRUE(scene->diagnostics.items().empty());
>   ASSERT_EQ(scene->solids.size(), 1U);
>   EXPECT_EQ(scene->root, scene->solids[0].node);
>   EXPECT_TRUE(scene->occurrences.empty());
>   ASSERT_EQ(scene->program->leaves.size(), 1U);
>
>   const fg::brep::Model& model = scene->import.parts.at(0).model;
>   const FaceCloud cloud = face_cloud(model, 0, twin_of("bracket.stp"), 12);
>   std::mt19937_64 rng(kSeed);
>   int faces = 0;
>   for (const Vec3& p : solid_points(model, cloud, scene->solids[0].set->info().bounds, rng, 500)) {
>     const fg::eval::Sample got = fg::eval::evaluate(*scene->program, p).sample;
>     const fg::brep::FaceSetSample own = scene->solids[0].set->eval(p);
>     EXPECT_EQ(got.value, own.value.mid());
>     const PatchInfo info = fg::api::describe(*scene, got.patch);
>     ASSERT_TRUE(info.known);
>     EXPECT_EQ(info.part, 0U);
>     EXPECT_EQ(info.solid, 0U);
>     EXPECT_TRUE(info.path.empty());
>     EXPECT_EQ(fg::api::path_text(*scene, info), "");
>     EXPECT_EQ(info.has_face, own.face != fg::brep::kNoIndex);
>     if (info.has_face) {
>       ++faces;
>       EXPECT_EQ(info.face, own.face);
>       EXPECT_LT(info.face, model.faces.size());
>     }
>   }
>   EXPECT_GT(faces, 400);
>   // A patch of another scene is not known here.
>   EXPECT_FALSE(
>       fg::api::describe(*scene, fg::eval::PatchId{fg::SurfaceRole::ImportedFace, 987654, 0, 0})
>           .known);
>   EXPECT_FALSE(fg::api::describe(
>                    *scene, fg::eval::PatchId{fg::SurfaceRole::ImportedFace, scene->root.v, 0, 77})
>                    .known);
> }
>
> // ----------------------------------------------------------------- what cannot be answered
> // The scene is built whatever the solids are like, and says what they cannot answer.
> TEST(Scene, WhatASolidCannotAnswerIsInTheDiagnostics) {
>   struct Case {
>     const char* file;
>     const char* code;
>   };
>   const Case cases[] = {{"bracket_bspline.stp", "face_set.bound_only"},
>                         {"cylinder_swept.stp", "face_set.unbounded"},
>                         {"box_missing_face.stp", "face_set.open"}};
>   for (const Case& c : cases) {
>     SCOPED_TRACE(c.file);
>     fg::io::ImportResult read = import_step(c.file);
>     for (fg::io::Part& part : read.parts) {
>       part.model = with_unevaluated_splines(part.model);
>     }
>     const ScenePtr scene = fg::api::build_scene(std::move(read), fg::null_job_context());
>     ASSERT_NE(scene, nullptr);
>     ASSERT_NE(scene->program, nullptr);
>     EXPECT_GT(scene->diagnostics.count(c.code), 0U);
>     // Far from the solid nothing is certified by a solid that has such a face.
>     const Detail far = fg::eval::evaluate(*scene->program, Vec3{900.0, 800.0, 700.0});
>     if (std::string(c.code) != "face_set.bound_only") {
>       EXPECT_EQ(far.sample.status, Status::Unknown);
>     }
>   }
> }
>
> // An import without a solid has no field, and the scene says so.
> TEST(Scene, AnImportWithoutASolidHasNoProgram) {
>   fg::io::ImportResult nothing;
>   const ScenePtr scene = fg::api::build_scene(std::move(nothing), fg::null_job_context());
>   ASSERT_NE(scene, nullptr);
>   EXPECT_EQ(scene->program, nullptr);
>   EXPECT_EQ(scene->root.v, 0U);
>   ASSERT_EQ(scene->diagnostics.items().size(), 1U);
>   EXPECT_EQ(scene->diagnostics.items()[0].code, "scene.empty");
> }
>
> // The box of box.stp, used ten times by a component that is used ten times, and so on.
> fg::io::ImportResult tower(std::uint32_t levels) {
>   fg::io::ImportResult r = import_step("box.stp");
>   EXPECT_EQ(r.assembly.components.size(), 1U);
>   for (std::uint32_t level = 1; level <= levels; ++level) {
>     fg::io::Component c;
>     c.name = "level " + std::to_string(level);
>     for (int k = 0; k < 10; ++k) {
>       fg::io::Occurrence o;
>       o.component = level - 1;
>       o.name = "use " + std::to_string(k);
>       o.to_parent.origin = {50.0 * k * std::pow(10.0, level), 0.0, 0.0};
>       c.children.push_back(o);
>     }
>     r.assembly.components.push_back(c);
>   }
>   r.assembly.roots = {levels};
>   return r;
> }
>
> // A solid that is certainly farther than another one is not asked, and no bit of the answer is
> // another one for it (plans/P6.md, item 6): where parts touch, inside them and far away.
> TEST(Scene, TheSolidsThatAreFartherAreNotAskedAndNothingChanges) {
>   std::vector<ScenePtr> scenes;
>   for (const char* file : kAssemblies) scenes.push_back(scene_of(file));
>   scenes.push_back(fg::api::build_scene(tower(2), fg::null_job_context()));
>   std::mt19937_64 rng(kSeed + 3);
>   const auto unit = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>   double all_asked = 0.0;
>   double few_asked = 0.0;
>   for (const ScenePtr& scene : scenes) {
>     ASSERT_NE(scene, nullptr);
>     ASSERT_NE(scene->program, nullptr);
>     const std::vector<fg::compile::Leaf>& leaves = scene->program->leaves;
>     const auto in = [&](const Box3& b, double more) {
>       const Vec3 size = b.hi - b.lo;
>       return Vec3{b.lo.x + size.x * (unit() * (1.0 + 2.0 * more) - more),
>                   b.lo.y + size.y * (unit() * (1.0 + 2.0 * more) - more),
>                   b.lo.z + size.z * (unit() * (1.0 + 2.0 * more) - more)};
>     };
>     std::vector<Vec3> points;
>     for (int i = 0; i < (full_tier() ? 20000 : 1000); ++i) {
>       points.push_back(i % 2 == 0 ? in(scene->program->bounds, 0.2)
>                                   : in(leaves[rng() % leaves.size()].bounds, 0.05));
>     }
>     const auto evaluator = fg::eval::make_reference_evaluator(scene->program, 1);
>     std::vector<fg::eval::Sample> all(points.size());
>     std::vector<fg::eval::Sample> few(points.size());
>     fg::eval::EvalOptions every;
>     every.every_solid = true;
>     using Clock = std::chrono::steady_clock;
>     const Clock::time_point start = Clock::now();
>     evaluator->eval(points, every, all);
>     const Clock::time_point middle = Clock::now();
>     evaluator->eval(points, {}, few);
>     all_asked = std::chrono::duration<double>(middle - start).count();
>     few_asked = std::chrono::duration<double>(Clock::now() - middle).count();
>     std::size_t different = 0;
>     for (std::size_t i = 0; i < points.size(); ++i) {
>       const Detail c = fg::eval::evaluate(*scene->program, points[i], every);
>       const Detail d = fg::eval::evaluate(*scene->program, points[i]);
>       const bool same = all[i] == few[i] && c.sample == d.sample &&
>                         c.has_closest == d.has_closest &&
>                         (!c.has_closest || c.closest.mid() == d.closest.mid());
>       different += same ? 0 : 1;
>     }
>     EXPECT_EQ(different, 0U) << leaves.size() << " solids";
>   }
>   // The last of them has 100 solids.
>   std::cout << "[ measured ] 100 solids: " << all_asked << " s when every one is asked, "
>             << few_asked << " s when only those that can be the nearest are\n";
>   EXPECT_LT(few_asked, 0.2 * all_asked);
> }
>
> // A file can place far more solids than it has lines. The solid is stored once whatever the
> // number of placements, and beyond the limit no field is built and the scene says so.
> TEST(Scene, AnAssemblyThatExpandsBeyondTheLimitIsRefused) {
>   const ScenePtr small = fg::api::build_scene(tower(3), fg::null_job_context());
>   ASSERT_NE(small, nullptr);
>   ASSERT_NE(small->program, nullptr);
>   EXPECT_EQ(small->program->leaves.size(), 1000U);
>   EXPECT_EQ(small->program->face_sets.size(), 1U);
>   EXPECT_EQ(small->occurrences.size(), 30U);
>   // The box at use 7 of use 0 of use 2: its corner is where the three steps put it.
>   const Vec3 corner{50.0 * (7 * 1000.0 + 0 * 100.0 + 2 * 10.0), 0.0, 0.0};
>   const fg::eval::Sample at = fg::eval::evaluate(*small->program, corner + Vec3{-3, 4, 5}).sample;
>   EXPECT_EQ(at.status, Status::Certified);
>   EXPECT_NEAR(at.value, 3.0, 1e-9);
>   EXPECT_EQ(fg::api::path_text(*small, fg::api::describe(*small, at.patch)), "use 7/use 0/use 2");
>
>   const ScenePtr large = fg::api::build_scene(tower(6), fg::null_job_context());
>   ASSERT_NE(large, nullptr);
>   EXPECT_EQ(large->program, nullptr);
>   EXPECT_EQ(large->diagnostics.count("scene.too_many_placements"), 1U);
>   EXPECT_TRUE(large->diagnostics.has_errors());
> }
>
> // Importers promise an assembly without cycles and with every part in a component. A scene
> // does not rely on it: what it cannot follow it leaves out, and it says so.
> TEST(Scene, AnAssemblyThatBreaksItsPromisesIsReported) {
>   fg::io::ImportResult r = import_step("box.stp");
>   fg::io::Component a;
>   a.name = "a";
>   fg::io::Component b;
>   b.name = "b";
>   fg::io::Occurrence use;
>   use.name = "b in a";
>   use.component = 2;
>   a.children.push_back(use);
>   use.name = "a in b";
>   use.component = 1;
>   b.children.push_back(use);
>   use.name = "nothing";
>   use.component = 99;
>   b.children.push_back(use);
>   r.assembly.components.push_back(a);
>   r.assembly.components.push_back(b);
>   r.assembly.roots = {1};  // component 0, which holds the box, is used by nothing
>
>   const ScenePtr scene = fg::api::build_scene(std::move(r), fg::null_job_context());
>   ASSERT_NE(scene, nullptr);
>   EXPECT_EQ(scene->diagnostics.count("scene.bad_occurrence"), 2U);
>   EXPECT_EQ(scene->diagnostics.count("scene.part_not_placed"), 1U);
>   // The box is still there, where its own coordinates put it.
>   ASSERT_NE(scene->program, nullptr);
>   const fg::eval::Sample s = fg::eval::evaluate(*scene->program, Vec3{-2.0, 5.0, 5.0}).sample;
>   EXPECT_EQ(s.status, Status::Certified);
>   EXPECT_NEAR(s.value, 2.0, 1e-9);
> }
>
> // The file with a component that uses itself: the reader reports the cycle and leaves the use
> // out, and the field is the rest of the assembly.
> TEST(Scene, TheCycleFileGivesTheAssemblyWithoutTheCycle) {
>   const ScenePtr scene = scene_of("assembly_cycle.stp");
>   ASSERT_NE(scene, nullptr);
>   ASSERT_NE(scene->program, nullptr);
>   EXPECT_EQ(scene->import.diagnostics.count("step.assembly_cycle"), 1U);
>   EXPECT_TRUE(scene->diagnostics.items().empty());
>   EXPECT_EQ(scene->program->leaves.size(), 9U);
> }
>
> // A cancelled job publishes nothing.
> TEST(Scene, ACancelledJobBuildsNothing) {
>   struct Cancelled final : fg::JobContext {
>     void report(std::string_view, double) override {}
>     bool cancelled() const override { return true; }
>   } job;
>   EXPECT_EQ(fg::api::build_scene(import_step("assembly_nauo.stp"), job), nullptr);
> }
>
> // The same file gives the same graph, the same program and the same answers every time.
> TEST(Scene, BuildingTwiceGivesTheSameField) {
>   const ScenePtr a = scene_of("assembly_mapped.stp");
>   const ScenePtr b = scene_of("assembly_mapped.stp");
>   ASSERT_NE(a, nullptr);
>   ASSERT_NE(b, nullptr);
>   EXPECT_EQ(a->graph, b->graph);
>   EXPECT_EQ(a->root, b->root);
>   ASSERT_NE(a->program, nullptr);
>   ASSERT_NE(b->program, nullptr);
>   EXPECT_EQ(a->program->instances, b->program->instances);
>   std::mt19937_64 rng(kSeed);
>   for (int i = 0; i < 300; ++i) {
>     const Vec3 p{between(rng, -40, 120), between(rng, -40, 100), between(rng, -70, 40)};
>     EXPECT_EQ(fg::eval::evaluate(*a->program, p).sample, fg::eval::evaluate(*b->program, p).sample);
>   }
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Memory_4]] - `imports` [EXTRACTED]
- [[RefPart]] - `contains` [EXTRACTED]
- [[ScenePtr_1]] - `contains` [EXTRACTED]
- [[TEST()_52]] - `contains` [EXTRACTED]
- [[Truth]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[assembly_points()]] - `contains` [EXTRACTED]
- [[box_of()_3]] - `contains` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[names()]] - `contains` [EXTRACTED]
- [[part_twin()]] - `contains` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[reference()]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[scene_of()]] - `contains` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[tower()]] - `contains` [EXTRACTED]
- [[truth()]] - `contains` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225
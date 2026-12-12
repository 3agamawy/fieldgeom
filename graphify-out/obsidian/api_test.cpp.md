---
source_file: "tests/api_test.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# api_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/api_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp) · 1,155 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `885821cf0` · bricks: a point the placed solids do not settle together is not called outside
- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-09 · `f04381115` · engine: a file alone may take three quarters of the memory for bricks
- 2026-12-09 · `56949f3df` · engine, service, page: open files share the memory for bricks, and say how much
- 2026-12-09 · `c1bba184b` · Count the points the card leaves to the processor by reason
- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-09 · `7a4fac69d` · Take the bricks to the GPU a part of space at a time
- 2026-12-09 · `f310b7de0` · Say on the page what the GPU did, and why not
- and 10 earlier

Opening comment:

```cpp
// The engine facade: imports run as jobs, report progress, can be cancelled, and publish nothing
// unless they succeed (docs/ARCHITECTURE.md, section 12).
```

> [!abstract]- Full source (1,155 lines)
> ```cpp
> // The engine facade: imports run as jobs, report progress, can be cancelled, and publish nothing
> // unless they succeed (docs/ARCHITECTURE.md, section 12).
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <array>
> #include <atomic>
> #include <chrono>
> #include <cmath>
> #include <cstring>
> #include <future>
> #include <iostream>
> #include <limits>
> #include <memory>
> #include <random>
> #include <span>
> #include <stdexcept>
> #include <string>
> #include <thread>
> #include <vector>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/api/scene.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/io/report.h"
> #include "fieldgeom/query/query.h"
> #include "fieldgeom/step/reader.h"
>
> namespace {
>
> using fg::api::Engine;
> using fg::api::JobState;
>
> std::string data(const std::string& name) {
>   return std::string(FG_TEST_DATA_DIR) + "/step/" + name;
> }
>
> std::string report_of(const fg::io::ImportResult& r) {
>   return fg::io::report_json(r, fg::io::measure(r));
> }
>
> // What a test importer did, seen from the test.
> struct Seen {
>   std::promise<void> started;
>   std::atomic<bool> cancelled{false};
>   std::atomic<bool> finished{false};
> };
>
> // Reads "sources" that begin with TESTFORMAT. Works until it is cancelled (or, so that a broken
> // engine cannot hang the tests, until 30 seconds have passed), or throws when the source says so.
> class TestImporter final : public fg::io::Importer {
>  public:
>   explicit TestImporter(std::shared_ptr<Seen> seen) : seen_(std::move(seen)) {}
>   fg::io::ImporterInfo info() const override { return {"TEST", {"tst"}, "1"}; }
>   fg::io::Probe probe(fg::io::ByteSource& source) const override {
>     char head[10] = {};
>     const std::size_t n = source.read_at(0, head);
>     return {std::string_view(head, n) == "TESTFORMAT", "a test"};
>   }
>   fg::io::ImportResult import(fg::io::ByteSource& source, const fg::io::ImportOptions&,
>                               fg::JobContext& job) const override {
>     if (source.size() > 10) throw std::runtime_error("boom");
>     job.report("working", 0.25);
>     seen_->started.set_value();
>     fg::io::ImportResult out;
>     out.parts.emplace_back();  // something a careless engine could publish
>     const auto give_up = std::chrono::steady_clock::now() + std::chrono::seconds(30);
>     while (!job.cancelled() && std::chrono::steady_clock::now() < give_up) {
>       std::this_thread::yield();
>     }
>     seen_->cancelled = job.cancelled();
>     seen_->finished = true;
>     out.cancelled = job.cancelled();
>     return out;
>   }
>
>  private:
>   std::shared_ptr<Seen> seen_;
> };
>
> TEST(Engine, HasAVersionAndReadsStep) {
>   const auto engine = Engine::create();
>   EXPECT_EQ(engine->version().major, 0);
>   EXPECT_EQ(engine->version().minor, 5);
>   const auto list = engine->importers().list();
>   ASSERT_EQ(list.size(), 1u);
>   EXPECT_EQ(list[0].name, "STEP");
> }
>
> TEST(Engine, AnImportGivesWhatTheReaderGives) {
>   const auto engine = Engine::create();
>   for (const char* name : {"bracket.stp", "assembly_nauo.stp", "box_missing_face.stp"}) {
>     SCOPED_TRACE(name);
>     const auto job = engine->import_file(data(name));
>     ASSERT_EQ(job->wait(), JobState::Succeeded) << job->failure();
>     const fg::api::JobProgress p = job->progress();
>     EXPECT_EQ(p.state, JobState::Succeeded);
>     EXPECT_EQ(p.fraction, 1.0);
>
>     fg::io::FileSource file(data(name));
>     ASSERT_TRUE(file.ok());
>     std::string bytes;
>     ASSERT_TRUE(fg::io::read_all(file, std::uint64_t{1} << 30, bytes));
>     const fg::io::ImportResult direct = fg::step::read(bytes, name, fg::null_job_context());
>     EXPECT_FALSE(job->result().parts.empty());
>     EXPECT_EQ(report_of(job->result()), report_of(direct));
>   }
> }
>
> TEST(Engine, ReadsFromMemoryAsFromAFile) {
>   fg::io::FileSource file(data("box.stp"));
>   std::string bytes;
>   ASSERT_TRUE(fg::io::read_all(file, std::uint64_t{1} << 30, bytes));
>   const auto engine = Engine::create();
>   // The name has no extension: the content alone says that this is STEP.
>   const auto job = engine->import(std::make_unique<fg::io::MemorySource>("upload", bytes));
>   ASSERT_EQ(job->wait(), JobState::Succeeded) << job->failure();
>   ASSERT_EQ(job->result().parts.size(), 1u);
>   EXPECT_EQ(job->result().parts[0].model.faces.size(), 6u);
> }
>
> TEST(Engine, AFileThatIsNotThereFailsWithAMessage) {
>   const auto engine = Engine::create();
>   const auto job = engine->import_file(data("no_such_file.stp"));
>   EXPECT_EQ(job->wait(), JobState::Failed);
>   EXPECT_NE(job->failure().find("cannot open"), std::string::npos) << job->failure();
>   EXPECT_NE(job->failure().find("no_such_file.stp"), std::string::npos);
>   EXPECT_TRUE(job->result().parts.empty());
> }
>
> TEST(Engine, ContentThatNoImporterKnowsFails) {
>   const auto engine = Engine::create();
>   auto job = engine->import(std::make_unique<fg::io::MemorySource>("notes.txt", "hello"));
>   EXPECT_EQ(job->wait(), JobState::Failed);
>   EXPECT_NE(job->failure().find("no importer"), std::string::npos) << job->failure();
>   EXPECT_NE(job->failure().find("notes.txt"), std::string::npos);
>
>   job = engine->import(nullptr);
>   EXPECT_EQ(job->wait(), JobState::Failed);
>   EXPECT_FALSE(job->failure().empty());
> }
>
> TEST(Engine, ADamagedFileIsReadAndSaysSo) {
>   // The extension says STEP and the content is not: the import runs, and its diagnostics say
>   // what is wrong. That is a result, not a failed job.
>   const auto engine = Engine::create();
>   const auto job = engine->import(std::make_unique<fg::io::MemorySource>("x.stp", "garbage"));
>   ASSERT_EQ(job->wait(), JobState::Succeeded) << job->failure();
>   EXPECT_TRUE(job->result().parts.empty());
>   EXPECT_TRUE(job->result().diagnostics.has_errors());
>   EXPECT_FALSE(job->result().file.complete);
> }
>
> TEST(Engine, AJobReportsProgressAndCanBeCancelled) {
>   const auto seen = std::make_shared<Seen>();
>   const auto engine = Engine::create();
>   engine->importers().add(std::make_unique<TestImporter>(seen));
>   ASSERT_EQ(engine->importers().list().size(), 2u);
>
>   const auto job = engine->import(std::make_unique<fg::io::MemorySource>("a", "TESTFORMAT"));
>   seen->started.get_future().wait();
>   const fg::api::JobProgress p = job->progress();
>   EXPECT_EQ(p.state, JobState::Running);
>   EXPECT_EQ(p.stage, "working");
>   EXPECT_EQ(p.fraction, 0.25);
>
>   job->cancel();
>   EXPECT_EQ(job->wait(), JobState::Cancelled);
>   EXPECT_TRUE(seen->cancelled);
>   EXPECT_EQ(job->progress().state, JobState::Cancelled);
>   EXPECT_TRUE(job->result().parts.empty()) << "a cancelled job publishes nothing";
>   EXPECT_EQ(job->wait(), JobState::Cancelled) << "waiting twice is allowed";
> }
>
> TEST(Engine, DestroyingAJobCancelsItAndWaits) {
>   const auto seen = std::make_shared<Seen>();
>   const auto engine = Engine::create();
>   engine->importers().add(std::make_unique<TestImporter>(seen));
>   auto job = engine->import(std::make_unique<fg::io::MemorySource>("a", "TESTFORMAT"));
>   seen->started.get_future().wait();
>   job.reset();
>   EXPECT_TRUE(seen->finished);
>   EXPECT_TRUE(seen->cancelled);
> }
>
> TEST(Engine, AnImporterThatThrowsFailsItsJobOnly) {
>   const auto engine = Engine::create();
>   engine->importers().add(std::make_unique<TestImporter>(std::make_shared<Seen>()));
>   const auto bad =
>       engine->import(std::make_unique<fg::io::MemorySource>("a", "TESTFORMAT and more"));
>   EXPECT_EQ(bad->wait(), JobState::Failed);
>   EXPECT_NE(bad->failure().find("boom"), std::string::npos) << bad->failure();
>   EXPECT_TRUE(bad->result().parts.empty());
>
>   const auto good = engine->import_file(data("box.stp"));
>   EXPECT_EQ(good->wait(), JobState::Succeeded);
> }
>
> TEST(Engine, JobsRunSideBySide) {
>   const auto engine = Engine::create();
>   std::vector<std::unique_ptr<fg::api::ImportJob>> jobs;
>   for (int k = 0; k < 8; ++k) jobs.push_back(engine->import_file(data("bracket.stp")));
>   std::string first;
>   for (const auto& job : jobs) {
>     ASSERT_EQ(job->wait(), JobState::Succeeded);
>     const std::string report = report_of(job->result());
>     if (first.empty()) first = report;
>     EXPECT_EQ(report, first);
>   }
> }
>
> // ------------------------------------------------------------------- load and evaluate
> std::vector<fg::Vec3> some_points(int count, std::uint64_t seed) {
>   std::mt19937_64 rng(seed);
>   std::uniform_real_distribution<double> x(-40.0, 120.0);
>   std::uniform_real_distribution<double> y(-40.0, 100.0);
>   std::uniform_real_distribution<double> z(-70.0, 40.0);
>   std::vector<fg::Vec3> out;
>   for (int i = 0; i < count; ++i) out.push_back({x(rng), y(rng), z(rng)});
>   return out;
> }
>
> TEST(Engine, LoadingGivesTheFieldOfTheFile) {
>   const auto engine = Engine::create();
>   const auto job = engine->load_file(data("assembly_nauo.stp"));
>   ASSERT_EQ(job->wait(), JobState::Succeeded) << job->failure();
>   EXPECT_EQ(job->progress().fraction, 1.0);
>   const std::shared_ptr<const fg::api::Scene> scene = job->scene();
>   ASSERT_NE(scene, nullptr);
>   ASSERT_NE(scene->program, nullptr);
>
>   // The same as reading the file and building the scene by hand.
>   const auto read = engine->import_file(data("assembly_nauo.stp"));
>   ASSERT_EQ(read->wait(), JobState::Succeeded);
>   EXPECT_EQ(report_of(scene->import), report_of(read->result()));
>   fg::io::ImportResult copy = read->result();
>   const auto by_hand = fg::api::build_scene(std::move(copy), fg::null_job_context());
>   ASSERT_NE(by_hand, nullptr);
>   EXPECT_EQ(scene->graph, by_hand->graph);
>   EXPECT_EQ(scene->root, by_hand->root);
> }
>
> TEST(Engine, ALoadThatFailsOrIsCancelledPublishesNothing) {
>   const auto seen = std::make_shared<Seen>();
>   const auto engine = Engine::create();
>   engine->importers().add(std::make_unique<TestImporter>(seen));
>
>   const auto missing = engine->load_file(data("no_such_file.stp"));
>   EXPECT_EQ(missing->wait(), JobState::Failed);
>   EXPECT_NE(missing->failure().find("cannot open"), std::string::npos) << missing->failure();
>   EXPECT_EQ(missing->scene(), nullptr);
>
>   const auto unknown = engine->load(std::make_unique<fg::io::MemorySource>("notes.txt", "hello"));
>   EXPECT_EQ(unknown->wait(), JobState::Failed);
>   EXPECT_NE(unknown->failure().find("no importer"), std::string::npos) << unknown->failure();
>   EXPECT_EQ(unknown->scene(), nullptr);
>
>   const auto stopped = engine->load(std::make_unique<fg::io::MemorySource>("a", "TESTFORMAT"));
>   seen->started.get_future().wait();
>   stopped->cancel();
>   EXPECT_EQ(stopped->wait(), JobState::Cancelled);
>   EXPECT_EQ(stopped->scene(), nullptr);
> }
>
> TEST(Engine, ADamagedFileLoadsAsASceneWithoutAField) {
>   const auto engine = Engine::create();
>   const auto job = engine->load(std::make_unique<fg::io::MemorySource>("x.stp", "garbage"));
>   ASSERT_EQ(job->wait(), JobState::Succeeded) << job->failure();
>   ASSERT_NE(job->scene(), nullptr);
>   EXPECT_EQ(job->scene()->program, nullptr);
>   EXPECT_TRUE(job->scene()->import.diagnostics.has_errors());
>   EXPECT_EQ(job->scene()->diagnostics.count("scene.empty"), 1U);
>
>   // There is nothing to evaluate, and the evaluation says so.
>   const auto eval = engine->evaluate(job->scene(), some_points(10, 1));
>   EXPECT_EQ(eval->wait(), JobState::Failed);
>   EXPECT_NE(eval->failure().find("no field"), std::string::npos) << eval->failure();
>   EXPECT_TRUE(eval->samples().empty());
>   const auto none = engine->evaluate(nullptr, some_points(10, 1));
>   EXPECT_EQ(none->wait(), JobState::Failed);
>   EXPECT_FALSE(none->failure().empty());
> }
>
> // EngineConfig::overlap_check (plans/P6.md, item 4): box_overlapping.stp holds two boxes in one
> // shell, with exact faces only. Every solid is searched by default; with the way before, only
> // solids with freeform faces are, and this one is not.
> TEST(Engine, TheOverlapCheckLooksAtEverySolidUnlessToldOtherwise) {
>   EXPECT_EQ(fg::api::EngineConfig{}.overlap_check, fg::brep::OverlapCheck::All);
>   for (const auto way : {fg::brep::OverlapCheck::All, fg::brep::OverlapCheck::Freeform}) {
>     fg::api::EngineConfig config;
>     config.overlap_check = way;
>     const auto engine = Engine::create(config);
>     const auto job = engine->load_file(data("box_overlapping.stp"));
>     ASSERT_EQ(job->wait(), JobState::Succeeded) << job->failure();
>     ASSERT_NE(job->scene(), nullptr);
>     const bool all = way == fg::brep::OverlapCheck::All;
>     EXPECT_EQ(job->scene()->diagnostics.count("face_set.crossing"), all ? 1U : 0U);
>     ASSERT_EQ(job->scene()->solids.size(), 1U);
>     EXPECT_EQ(job->scene()->solids[0].set->info().crossing, all);
>   }
> }
>
> // A shape file is the engine's own format: it loads through the same call as a STEP file, with
> // no importer, and its field is the field of the graph it holds.
> TEST(Engine, AShapeFileLoadsAsTheFieldOfItsGraph) {
>   const std::string file = std::string(FG_TEST_DATA_DIR) + "/shape/block_with_hole.shape.json";
>   const auto engine = Engine::create();
>   const auto job = engine->load_file(file);
>   ASSERT_EQ(job->wait(), JobState::Succeeded) << job->failure();
>   const std::shared_ptr<const fg::api::Scene> scene = job->scene();
>   ASSERT_NE(scene, nullptr);
>   ASSERT_NE(scene->program, nullptr);
>   EXPECT_TRUE(scene->diagnostics.items().empty());
>   EXPECT_TRUE(scene->solids.empty()) << "nothing is imported";
>   EXPECT_EQ(scene->import.file.format, "fieldgeom shape");
>   EXPECT_EQ(scene->root, fg::graph::NodeId{3});
>   ASSERT_NE(scene->graph.find(scene->root), nullptr);
>   EXPECT_EQ(scene->graph.find(scene->root)->name, "block with hole");
>
>   // The block is 40 x 30 x 12 about the origin, and the hole is 10 across, along z.
>   const fg::eval::Sample beside = fg::query::probe(*scene->program, {25.0, 0.0, 0.0});
>   EXPECT_EQ(beside.value, 5.0);
>   EXPECT_EQ(beside.patch.node(), 1U) << "the block";
>   const fg::eval::Sample in_hole = fg::query::probe(*scene->program, {0.0, 0.0, 0.0});
>   EXPECT_EQ(in_hole.value, 5.0);
>   EXPECT_EQ(in_hole.patch.node(), 2U) << "the drill";
>   const fg::eval::Sample in_metal = fg::query::probe(*scene->program, {15.0, 0.0, 0.0});
>   EXPECT_EQ(in_metal.value, -5.0);
>
>   // The same bytes from memory, whatever the name says.
>   std::string text;
>   {
>     fg::io::FileSource source(file);
>     ASSERT_TRUE(source.ok());
>     text.resize(static_cast<std::size_t>(source.size()));
>     ASSERT_EQ(source.read_at(0, text), text.size());
>   }
>   const auto again = engine->load(std::make_unique<fg::io::MemorySource>("part.stp", text));
>   ASSERT_EQ(again->wait(), JobState::Succeeded) << again->failure();
>   ASSERT_NE(again->scene()->program, nullptr);
>   EXPECT_EQ(again->scene()->graph, scene->graph);
>
>   // It is evaluated as a job like any other scene. The formula answers where it is sure of the
>   // distance, and the faces of the part answer everywhere else.
>   ASSERT_NE(scene->exact(), nullptr);
>   const std::vector<fg::Vec3> points = some_points(500, 7);
>   const auto eval = engine->evaluate(scene, points);
>   ASSERT_EQ(eval->wait(), JobState::Succeeded) << eval->failure();
>   ASSERT_EQ(eval->samples().size(), points.size());
>   for (std::size_t k = 0; k < points.size(); ++k) {
>     fg::eval::Sample want = fg::query::probe(*scene->program, points[k]);
>     if (want.status != fg::eval::Status::Certified)
>       want = fg::query::probe(*scene->exact(), points[k]);
>     ASSERT_EQ(eval->samples()[k], want) << k;
>     ASSERT_EQ(want.status, fg::eval::Status::Certified) << k;
>   }
> }
>
> // A shape file that cannot be read is a scene without a field whose diagnostics say why, as for
> // a damaged STEP file. No part of it is used.
> TEST(Engine, ADamagedShapeFileLoadsWithoutAFieldAndSaysWhy) {
>   const auto engine = Engine::create();
>   const auto job = engine->load(std::make_unique<fg::io::MemorySource>(
>       "broken.shape.json",
>       "{\"fieldgeom_shape\": 1, \"units\": \"mm\", \"root\": 9,\n"
>       " \"nodes\": [{\"id\": 1, \"kind\": \"sphere\", \"args\": [2]}]}"));
>   ASSERT_EQ(job->wait(), JobState::Succeeded) << job->failure();
>   ASSERT_NE(job->scene(), nullptr);
>   EXPECT_EQ(job->scene()->program, nullptr);
>   EXPECT_TRUE(job->scene()->diagnostics.has_errors());
>   EXPECT_EQ(job->scene()->diagnostics.count("shape.root"), 1U);
>   EXPECT_EQ(job->scene()->graph.nodes().size(), 0U);
>   const auto eval = engine->evaluate(job->scene(), some_points(10, 1));
>   EXPECT_EQ(eval->wait(), JobState::Failed);
> }
>
> TEST(Engine, ABatchIsEvaluatedAsAJobAndThreadsChangeNothing) {
>   const std::vector<fg::Vec3> points = some_points(6000, 0x5eed'0b17);
>   std::vector<fg::eval::Sample> first;
>   for (const unsigned threads : {1U, 2U, 5U}) {
>     fg::api::EngineConfig config;
>     config.threads = threads;
>     const auto engine = Engine::create(config);
>     const auto load = engine->load_file(data("assembly_mapped.stp"));
>     ASSERT_EQ(load->wait(), JobState::Succeeded);
>     const auto job = engine->evaluate(load->scene(), points);
>     ASSERT_EQ(job->wait(), JobState::Succeeded) << job->failure();
>     EXPECT_EQ(job->progress().fraction, 1.0);
>     const std::span<const fg::eval::Sample> got = job->samples();
>     ASSERT_EQ(got.size(), points.size());
>     if (first.empty()) {
>       first.assign(got.begin(), got.end());
>       // One at a time, by the reference evaluator and by the probe: the same numbers.
>       for (std::size_t i = 0; i < points.size(); i += 7) {
>         EXPECT_EQ(got[i], fg::eval::evaluate(*load->scene()->program, points[i]).sample);
>         EXPECT_EQ(got[i], fg::query::probe(*load->scene()->program, points[i]));
>       }
>     } else {
>       EXPECT_TRUE(std::equal(got.begin(), got.end(), first.begin())) << threads << " threads";
>     }
>   }
>   // An empty batch is a job like any other.
>   const auto engine = Engine::create();
>   const auto load = engine->load_file(data("box.stp"));
>   ASSERT_EQ(load->wait(), JobState::Succeeded);
>   const auto empty = engine->evaluate(load->scene(), {});
>   EXPECT_EQ(empty->wait(), JobState::Succeeded);
>   EXPECT_TRUE(empty->samples().empty());
> }
>
> // A job that the graphics card did not answer says why, so that the page can say it
> // (plans/VIEWER_FIXES.md, item 3).
> TEST(Engine, AJobWithoutTheGraphicsCardSaysWhy) {
>   const auto plain = fg::api::Engine::create();
>   fg::api::EngineConfig with;
>   with.gpu = true;
>   const auto card = fg::api::Engine::create(with);
>   const auto load = plain->load_file(data("bracket.stp"));
>   ASSERT_EQ(load->wait(), JobState::Succeeded);
>   const auto scene = load->scene();
>   const std::vector<fg::Vec3> points{{0.0, 0.0, 0.0}, {1.0, 2.0, 3.0}};
>   fg::eval::EvalOptions quick;
>   quick.within_mm = 1e-3;
>   const auto off = plain->evaluate(scene, points, quick);
>   ASSERT_EQ(off->wait(), JobState::Succeeded);
>   EXPECT_FALSE(off->gpu().used);
>   EXPECT_NE(off->gpu().why.find("without the graphics card"), std::string::npos) << off->gpu().why;
>   const auto drawn = plain->surface(scene);
>   ASSERT_EQ(drawn->wait(), JobState::Succeeded);
>   EXPECT_FALSE(drawn->gpu().used);
>   EXPECT_NE(drawn->gpu().why.find("without the graphics card"), std::string::npos)
>       << drawn->gpu().why;
>   // Exact answers only come from the processor, with a card or without.
>   const auto exact = card->evaluate(scene, points);
>   ASSERT_EQ(exact->wait(), JobState::Succeeded);
>   EXPECT_FALSE(exact->gpu().used);
>   EXPECT_NE(exact->gpu().why.find("exact"), std::string::npos) << exact->gpu().why;
> }
>
> // A card with too little memory for the bricks of a part takes them a part of the space at a time.
> // The answers stay the same, bit for bit, and the card still gives most of them
> // (plans/VIEWER_FIXES.md, item 4).
> TEST(Engine, ACardWithLittleMemoryAnswersInGroupsWithTheSameBits) {
>   const auto plain = fg::api::Engine::create();
>   const auto load = plain->load_file(data("bracket.stp"));
>   ASSERT_EQ(load->wait(), JobState::Succeeded);
>   const auto scene = load->scene();
>   const fg::Box3 box = scene->program->bounds;
>   std::mt19937_64 rng(0x5eed'9a0b);
>   const auto unit = [&rng] { return 1.4 * static_cast<double>(rng() >> 11) * 0x1.0p-53 - 0.2; };
>   std::vector<fg::Vec3> points(20000);
>   for (fg::Vec3& p : points) {
>     const fg::Vec3 size = box.hi - box.lo;
>     p = box.lo + fg::Vec3{unit() * size.x, unit() * size.y, unit() * size.z};
>   }
>   fg::eval::EvalOptions quick;
>   quick.within_mm = 1e-3;
>   fg::api::EngineConfig with;
>   with.threads = 4;
>   with.gpu = true;
>   const auto all = fg::api::Engine::create(with)->evaluate(scene, points, quick);
>   ASSERT_EQ(all->wait(), JobState::Succeeded);
>   if (!all->gpu().used) GTEST_SKIP() << all->gpu().why;
>   EXPECT_EQ(all->gpu().groups, 1U);
>   const std::uint64_t need = all->gpu().memory;
>   ASSERT_GT(need, 0U);
>   // A scene alone takes three quarters of what all may take (plans/P6.md, item 1): a quarter of
>   // what it needs.
>   with.gpu_memory = need / 3;
>   const auto some = fg::api::Engine::create(with)->evaluate(scene, points, quick);
>   ASSERT_EQ(some->wait(), JobState::Succeeded);
>   ASSERT_TRUE(some->gpu().used) << some->gpu().why;
>   EXPECT_GE(some->gpu().groups, 4U);
>   EXPECT_EQ(some->gpu().points, points.size());
>   EXPECT_GE(10 * (some->gpu().points - some->gpu().left), 9 * some->gpu().points);
>   std::size_t different = 0;
>   for (std::size_t i = 0; i < points.size(); ++i) {
>     const fg::eval::Sample& a = all->samples()[i];
>     const fg::eval::Sample& b = some->samples()[i];
>     const bool same = std::memcmp(&a.value, &b.value, sizeof a.value) == 0 &&
>                       std::memcmp(&a.error_bound, &b.error_bound, sizeof a.error_bound) == 0 &&
>                       std::memcmp(&a.gradient, &b.gradient, sizeof a.gradient) == 0 &&
>                       a.patch == b.patch && a.status == b.status;
>     different += same ? 0 : 1;
>   }
>   EXPECT_EQ(different, 0U);
>   std::cout << "[ measured ] the bricks take " << need << " bytes on the card; with " << need / 4
>             << " allowed they went in " << some->gpu().groups << " groups, the card answered "
>             << some->gpu().points - some->gpu().left << " of " << some->gpu().points
>             << " points (all of them " << all->gpu().points - all->gpu().left
>             << " with no limit), and " << different << " answers differ. " << some->gpu().why
>             << "\n";
> }
>
> // The open files share the memory the engine may give to bricks (plans/P6.md, item 1). A large file
> // takes no more than leaves room for a small one, files keep their bricks while others are asked
> // about, and forgetting a file gives its memory back.
> TEST(Engine, OpenFilesShareTheMemoryForBricksAndGiveItBack) {
>   const auto plain = fg::api::Engine::create();
>   const auto load_large = plain->load_file(data("bracket.stp"));
>   const auto load_small = plain->load_file(data("box.stp"));
>   ASSERT_EQ(load_large->wait(), JobState::Succeeded);
>   ASSERT_EQ(load_small->wait(), JobState::Succeeded);
>   const auto large = load_large->scene();
>   const auto small = load_small->scene();
>   const std::vector<fg::Vec3> points{{0.0, 0.0, 0.0}, {1.0, 2.0, 3.0}, {-4.0, 5.0, 2.5}};
>   fg::eval::EvalOptions quick;
>   quick.within_mm = 1e-3;
>   fg::api::EngineConfig with;
>   with.threads = 4;
>   with.gpu = true;
>   // What each takes with no limit.
>   std::uint64_t need_large = 0;
>   std::uint64_t need_small = 0;
>   {
>     const auto alone = fg::api::Engine::create(with);
>     const auto a = alone->evaluate(large, points, quick);
>     ASSERT_EQ(a->wait(), JobState::Succeeded);
>     if (!a->gpu().used) GTEST_SKIP() << a->gpu().why;
>     need_large = a->gpu().memory;
>     const auto b = alone->evaluate(small, points, quick);
>     ASSERT_EQ(b->wait(), JobState::Succeeded);
>     ASSERT_TRUE(b->gpu().used) << b->gpu().why;
>     need_small = b->gpu().memory;
>   }
>   // The large one does not fit whole in its three quarters; the quarter after it is for the next.
>   with.gpu_memory = need_large;
>   ASSERT_LT(4 * need_small, with.gpu_memory) << "the small part is not small enough for the test";
>   const auto engine = fg::api::Engine::create(with);
>   EXPECT_EQ(engine->memory().allowed, with.gpu_memory);
>   EXPECT_EQ(engine->memory().used, 0U);
>   const auto first = engine->evaluate(large, points, quick);
>   ASSERT_EQ(first->wait(), JobState::Succeeded);
>   ASSERT_TRUE(first->gpu().used) << first->gpu().why;
>   EXPECT_GT(first->gpu().groups, 1U);
>   const std::uint64_t after_large = engine->memory().used;
>   EXPECT_GT(after_large, 0U);
>   EXPECT_LE(after_large, with.gpu_memory);
>   const auto second = engine->evaluate(small, points, quick);
>   ASSERT_EQ(second->wait(), JobState::Succeeded);
>   EXPECT_TRUE(second->gpu().used) << second->gpu().why;
>   EXPECT_EQ(second->gpu().groups, 1U);
>   const std::uint64_t both = engine->memory().used;
>   EXPECT_GT(both, after_large);
>   EXPECT_LE(both, with.gpu_memory);
>   // The large one kept its bricks: nothing was prepared again.
>   const auto again = engine->evaluate(large, points, quick);
>   ASSERT_EQ(again->wait(), JobState::Succeeded);
>   EXPECT_TRUE(again->gpu().used) << again->gpu().why;
>   EXPECT_EQ(again->gpu().preparing, 0.0);
>   engine->forget(large);
>   const std::uint64_t after_forget = engine->memory().used;
>   EXPECT_EQ(after_forget, both - after_large);
>   engine->forget(small);
>   EXPECT_EQ(engine->memory().used, 0U);
>   std::cout << "[ measured ] allowed " << with.gpu_memory << " bytes; used after the large part "
>             << after_large << ", after the small one too " << both
>             << ", after forgetting the large " << after_forget << ", after forgetting both "
>             << engine->memory().used << "\n";
> }
>
> // A file whose bricks do not fit in what is left goes to the processor, and says how much it would
> // need (plans/P6.md, item 1).
> TEST(Engine, AFileThatDoesNotFitSaysWhatItWouldNeed) {
>   const auto plain = fg::api::Engine::create();
>   const auto load = plain->load_file(data("bracket.stp"));
>   ASSERT_EQ(load->wait(), JobState::Succeeded);
>   const std::vector<fg::Vec3> points{{0.0, 0.0, 0.0}};
>   fg::eval::EvalOptions quick;
>   quick.within_mm = 1e-3;
>   fg::api::EngineConfig with;
>   with.gpu = true;
>   with.gpu_memory = 4096;  // far too little for any part of the bricks
>   const auto engine = fg::api::Engine::create(with);
>   const auto job = engine->evaluate(load->scene(), points, quick);
>   ASSERT_EQ(job->wait(), JobState::Succeeded);
>   if (job->gpu().why.find("no graphics card") != std::string::npos) GTEST_SKIP();
>   EXPECT_FALSE(job->gpu().used);
>   EXPECT_GT(job->gpu().needed, with.gpu_memory) << job->gpu().why;
>   EXPECT_NE(job->gpu().why.find("memory"), std::string::npos) << job->gpu().why;
>   EXPECT_EQ(engine->memory().used, 0U);
> }
>
> // Without a limit given, the engine learns one: from the job object it runs in, or else from the
> // memory that is free (plans/P6.md, item 1).
> TEST(Engine, LearnsHowMuchMemoryItMayGiveToBricks) {
>   fg::api::EngineConfig with;
>   with.gpu = true;
>   const auto engine = fg::api::Engine::create(with);
>   const fg::api::MemoryUse m = engine->memory();
>   EXPECT_FALSE(m.from.empty());
>   if (m.from.find("no graphics card") != std::string::npos) {
>     // A build or a computer without a GPU (the Linux build is one): nothing to give, and it says
>     // so.
>     EXPECT_EQ(m.allowed, 0U);
>     return;
>   }
>   EXPECT_GT(m.allowed, 0U);
>   std::cout << "[ measured ] allowed for bricks " << m.allowed << " bytes, from " << m.from << "\n";
> }
>
> // Every point the card leaves to the processor is counted under one reason (plans/VIEWER_FIXES.md,
> // item 9). A bound tighter than float32 can give leaves the answers it had as "wider than allowed".
> TEST(Engine, ThePointsLeftToTheProcessorAreCountedByReason) {
>   fg::api::EngineConfig with;
>   with.threads = 4;
>   with.gpu = true;
>   const auto card = fg::api::Engine::create(with);
>   const auto sum = [](const fg::api::GpuUse::LeftBy& b) {
>     return b.exact + b.failed + b.outside + b.no_list + b.nothing + b.dark + b.unknown + b.box +
>            b.trim + b.side + b.together + b.wide;
>   };
>   for (const char* file : {"bracket.stp", "bracket_bspline.stp", "cylinder_swept.stp"}) {
>     const auto load = card->load_file(data(file));
>     ASSERT_EQ(load->wait(), JobState::Succeeded) << file;
>     const auto scene = load->scene();
>     const fg::Box3 box = scene->program->bounds;
>     std::mt19937_64 rng(0x5eed'0909);
>     const auto unit = [&rng] { return 1.4 * static_cast<double>(rng() >> 11) * 0x1.0p-53 - 0.2; };
>     std::vector<fg::Vec3> points(5000);
>     for (fg::Vec3& p : points) {
>       const fg::Vec3 size = box.hi - box.lo;
>       p = box.lo + fg::Vec3{unit() * size.x, unit() * size.y, unit() * size.z};
>     }
>     fg::eval::EvalOptions options;
>     options.within_mm = 1e-3;
>     const auto quick = card->evaluate(scene, points, options);
>     ASSERT_EQ(quick->wait(), JobState::Succeeded) << file;
>     if (!quick->gpu().used) GTEST_SKIP() << quick->gpu().why;
>     const fg::api::GpuUse& q = quick->gpu();
>     EXPECT_EQ(sum(q.left_by), q.left) << file;
>     EXPECT_EQ(q.left_by.exact + q.left_by.failed, 0U) << file;
>     options.within_mm = 1e-12;
>     const auto tight = card->evaluate(scene, points, options);
>     ASSERT_EQ(tight->wait(), JobState::Succeeded) << file;
>     const fg::api::GpuUse& t = tight->gpu();
>     EXPECT_EQ(sum(t.left_by), t.left) << file;
>     EXPECT_GE(t.left_by.wide, q.points - q.left) << file;
>     std::cout << "[ measured ] " << file << ": left " << q.left << " of " << q.points
>               << " (outside " << q.left_by.outside << ", no list " << q.left_by.no_list
>               << ", nothing " << q.left_by.nothing << ", dark " << q.left_by.dark << ", unknown "
>               << q.left_by.unknown << ", box " << q.left_by.box << ", trim " << q.left_by.trim
>               << ", side " << q.left_by.side << ", wide " << q.left_by.wide << "); within 1e-12 mm "
>               << t.left_by.wide << " wider than allowed\n";
>   }
> }
>
> // With a graphics card the answers are the reference's within the bound that was allowed, and name
> // the same faces. Without `within_mm` they are the reference's, bit for bit.
> TEST(Engine, TheGraphicsCardAnswersWithinTheBoundThatWasAllowed) {
>   fg::api::EngineConfig with;
>   with.threads = 4;
>   with.gpu = true;
>   const auto card = fg::api::Engine::create(with);
>   const auto plain = fg::api::Engine::create();
>   std::size_t other_face = 0;
>   std::size_t not_there = 0;
>   std::size_t points_in_all = 0;
>   // The last file has a corner 0.01 mm off its edges. The others have no gaps to speak of.
>   for (const char* file :
>        {"bracket.stp", "cylinder_cut.stp", "assembly_nauo.stp", "assembly_mapped.stp",
>         "assembly_swapped.stp", "box_displaced_vertex.stp"}) {
>     const auto load = plain->load_file(data(file));
>     ASSERT_EQ(load->wait(), fg::api::JobState::Succeeded) << file;
>     const auto scene = load->scene();
>     ASSERT_NE(scene->program, nullptr) << file;
>     // What the reference allows for the gaps of the file: twice the largest gap measured.
>     double gaps = 0.0;
>     for (const auto& set : scene->program->face_sets) {
>       gaps = std::max(gaps, 2.0 * set->info().tolerance);
>     }
>     const fg::Box3 box = scene->program->bounds;
>     std::mt19937_64 rng(0x5eed'a9d0);
>     const auto unit = [&rng] { return 1.4 * static_cast<double>(rng() >> 11) * 0x1.0p-53 - 0.2; };
>     std::vector<fg::Vec3> points(5000);
>     for (fg::Vec3& p : points) {
>       const fg::Vec3 size = box.hi - box.lo;
>       p = box.lo + fg::Vec3{unit() * size.x, unit() * size.y, unit() * size.z};
>     }
>     const auto right = plain->evaluate(scene, points);
>     ASSERT_EQ(right->wait(), fg::api::JobState::Succeeded) << file;
>     EXPECT_FALSE(right->gpu().used);
>     const auto exact = card->evaluate(scene, points);
>     ASSERT_EQ(exact->wait(), fg::api::JobState::Succeeded) << file;
>     EXPECT_FALSE(exact->gpu().used) << file;
>     fg::eval::EvalOptions options;
>     options.within_mm = 1e-3;
>     const auto quick = card->evaluate(scene, points, options);
>     ASSERT_EQ(quick->wait(), fg::api::JobState::Succeeded) << file;
>     if (!quick->gpu().used) {
>       EXPECT_FALSE(quick->gpu().why.empty());
>       GTEST_SKIP() << quick->gpu().why;
>     }
>     EXPECT_EQ(quick->gpu().points, points.size()) << file;
>     EXPECT_LT(quick->gpu().left, points.size() / 10) << file;
>     std::size_t wrong = 0;
>     for (std::size_t i = 0; i < points.size(); ++i) {
>       const fg::eval::Sample& a = right->samples()[i];
>       const fg::eval::Sample& b = quick->samples()[i];
>       EXPECT_EQ(a.value, exact->samples()[i].value) << file;
>       const double allowed = a.error_bound + b.error_bound;
>       // What was allowed is on top of the gaps of the file.
>       const bool within = b.error_bound <= 1e-3 + gaps + 1e-9 || b.value == a.value;
>       // Every distance that the reference allows, the gaps of the file included, the GPU allows
>       // too, up to the reference's own rounding. A bound that left out part of the gaps would
>       // hold too little (G31 in docs/DECISIONS.md). As near to the surface as the gaps the
>       // reference names no side, and only how far the distance can reach is compared.
>       const double size = std::fabs(a.value);
>       const double said = std::fabs(b.value);
>       const bool holds =
>           a.status != fg::eval::Status::Certified ||
>           (said + b.error_bound >= size + a.error_bound - 1e-9 &&
>            (size <= a.error_bound || said - b.error_bound <= size - a.error_bound + 1e-9));
>       wrong += std::fabs(a.value - b.value) <= allowed && b.status <= a.status && within && holds
>                    ? 0
>                    : 1;
>       if (a.patch == b.patch) continue;
>       // Two faces can be equally near, on an edge above all, and then either may be named. The one
>       // that is named has to be there: the reference finds it around the nearest point.
>       ++other_face;
>       const fg::Vec3 at = points[i] - b.value * b.gradient;
>       bool there = false;
>       for (int k = 0; k < 400 && !there; ++k) {
>         const fg::Vec3 near = at + 5e-3 * fg::Vec3{unit() - 0.5, unit() - 0.5, unit() - 0.5};
>         there = fg::eval::evaluate(*scene->program, near).sample.patch == b.patch;
>       }
>       not_there += there ? 0 : 1;
>     }
>     EXPECT_EQ(wrong, 0U) << file;
>     points_in_all += points.size();
>   }
>   EXPECT_EQ(not_there, 0U);
>   EXPECT_LT(other_face, points_in_all / 100);
>   std::cout << "[ measured ] the card and the reference agree at " << points_in_all
>             << " points; they name another face at " << other_face << "\n";
> }
>
> // plans/VIEWER_FIXES.md, item 5 (E1, E2): one corner of the box is 0.01 mm off its edges. Near the
> // opposite corner a bound holds no gap at all, on the processor and on the card; near the loose
> // corner it holds twice the gap. The file is read as a client reads it.
> TEST(Engine, ABoundHoldsTheGapsOfThePlaceAndNoOthers) {
>   fg::api::EngineConfig with;
>   with.threads = 4;
>   with.gpu = true;
>   const auto card = fg::api::Engine::create(with);
>   const auto load = card->load_file(data("box_displaced_vertex.stp"));
>   ASSERT_EQ(load->wait(), fg::api::JobState::Succeeded);
>   const auto scene = load->scene();
>   ASSERT_NE(scene->program, nullptr);
>   ASSERT_EQ(scene->solids.size(), 1U);
>   const fg::io::Part& part = scene->import.parts.at(0);
>   const double gap = part.check.measured_tolerance;
>   ASSERT_GT(gap, 0.009);
>   // The loose corner, the one farthest from it, and the faces with a gap: the three at the corner.
>   std::size_t loose = 0;
>   for (std::size_t v = 0; v < part.check.vertex_gap.size(); ++v) {
>     if (part.check.vertex_gap[v] > part.check.vertex_gap[loose]) loose = v;
>   }
>   const fg::Vec3 corner = part.model.vertices.at(loose).point;
>   fg::Vec3 far = corner;
>   for (const fg::brep::Vertex& v : part.model.vertices) {
>     if (fg::norm(v.point - corner) > fg::norm(far - corner)) far = v.point;
>   }
>   int loose_faces = 0;
>   for (const auto& [face, g] : scene->solids[0].set->face_gaps()) loose_faces += g > 1e-6 ? 1 : 0;
>   EXPECT_EQ(loose_faces, 3);
>
>   std::mt19937_64 rng(0x5eed'0e15);
>   const auto unit = [&rng] { return 2.0 * static_cast<double>(rng() >> 11) * 0x1.0p-53 - 1.0; };
>   const fg::Vec3 middle = 0.5 * (corner + far);
>   std::vector<fg::Vec3> points;
>   for (int i = 0; i < 500; ++i) {  // near the opposite corner, inside and outside
>     points.push_back(far + (0.15 * unit()) * (middle - far) +
>                      0.02 * fg::norm(middle - far) * fg::Vec3{unit(), unit(), unit()});
>   }
>   for (int i = 0; i < 500; ++i) {  // around the loose corner
>     points.push_back(corner + 0.05 * fg::Vec3{unit(), unit(), unit()});
>   }
>   const auto plain = card->evaluate(scene, points);
>   fg::eval::EvalOptions options;
>   options.within_mm = 1e-3;
>   const auto quick = card->evaluate(scene, points, options);
>   ASSERT_EQ(plain->wait(), fg::api::JobState::Succeeded);
>   ASSERT_EQ(quick->wait(), fg::api::JobState::Succeeded);
>   const bool gpu = quick->gpu().used;
>   double widest_far = 0.0;
>   double widest_far_card = 0.0;
>   double narrowest_near = 1e300;
>   double narrowest_near_card = 1e300;
>   for (std::size_t i = 0; i < points.size(); ++i) {
>     const fg::eval::Sample& a = plain->samples()[i];
>     const fg::eval::Sample& b = quick->samples()[i];
>     ASSERT_EQ(a.status, fg::eval::Status::Certified) << i;
>     if (i < 500) {
>       widest_far = std::max(widest_far, a.error_bound);
>       widest_far_card = std::max(widest_far_card, b.error_bound);
>     } else {
>       narrowest_near = std::min(narrowest_near, a.error_bound);
>       narrowest_near_card = std::min(narrowest_near_card, b.error_bound);
>     }
>   }
>   EXPECT_LT(widest_far, 1e-6);              // E1, the processor
>   EXPECT_LE(widest_far_card, 1e-3 + 1e-9);  // the card: its own float32 bound alone
>   EXPECT_GE(narrowest_near, gap);           // E2, the processor
>   EXPECT_GE(narrowest_near_card, gap);      // and the card
>   std::cout << "[ measured ] gap " << gap << " mm at one corner. Widest bound near the opposite "
>             << "corner: processor " << widest_far << " mm, " << (gpu ? "card " : "no card: ")
>             << widest_far_card << " mm. Narrowest near the loose corner: processor "
>             << narrowest_near << " mm, card " << narrowest_near_card << " mm\n";
> }
>
> // A part that was designed here runs on the GPU as a solid from a file does, and gives the
> // distances of the STEP version of the same part. A pocket with a rounded floor has no such
> // version: there the processor is asked.
> TEST(Engine, ADesignedPartRunsOnTheGraphicsCard) {
>   fg::api::EngineConfig with;
>   with.threads = 4;
>   with.gpu = true;
>   const auto card = fg::api::Engine::create(with);
>   const std::string shapes = std::string(FG_TEST_DATA_DIR) + "/shape/";
>   for (const auto& [name, other] :
>        {std::pair{"milled_part", data("milled_part.stp")},
>         std::pair{"rounded_pocket", shapes + "rounded_pocket.shape.json"}}) {
>     const auto design = card->load_file(shapes + name + ".shape.json");
>     const auto step = card->load_file(other);
>     ASSERT_EQ(design->wait(), fg::api::JobState::Succeeded);
>     ASSERT_EQ(step->wait(), fg::api::JobState::Succeeded);
>     const auto scene = design->scene();
>     ASSERT_NE(scene->exact(), nullptr);
>     const fg::Box3 box = scene->exact()->bounds;
>     std::mt19937_64 rng(0x5eed'de51);
>     const auto unit = [&rng] { return 1.4 * static_cast<double>(rng() >> 11) * 0x1.0p-53 - 0.2; };
>     std::vector<fg::Vec3> points(50000);
>     for (fg::Vec3& p : points) {
>       const fg::Vec3 size = box.hi - box.lo;
>       p = box.lo + fg::Vec3{unit() * size.x, unit() * size.y, unit() * size.z};
>     }
>     const auto right = card->evaluate(step->scene(), points);
>     fg::eval::EvalOptions options;
>     options.within_mm = 1e-3;
>     const auto quick = card->evaluate(scene, points, options);
>     ASSERT_EQ(right->wait(), fg::api::JobState::Succeeded);
>     ASSERT_EQ(quick->wait(), fg::api::JobState::Succeeded);
>     if (!quick->gpu().used) GTEST_SKIP() << quick->gpu().why;
>     EXPECT_LT(quick->gpu().left, points.size() / 10);
>     std::size_t wrong = 0;
>     std::size_t good = 0;
>     std::size_t unnamed = 0;
>     for (std::size_t i = 0; i < points.size(); ++i) {
>       const fg::eval::Sample& a = right->samples()[i];
>       const fg::eval::Sample& b = quick->samples()[i];
>       const double off = std::fabs(a.value - b.value);
>       wrong +=
>           b.status != fg::eval::Status::Certified || off > a.error_bound + b.error_bound ? 1 : 0;
>       good +=
>           b.status == fg::eval::Status::Certified && off <= 1e-3 && b.error_bound <= 1.1e-3 ? 1 : 0;
>       // The face is named by the piece of the design that makes it.
>       const fg::graph::Node* const node = scene->graph.find({b.patch.node()});
>       unnamed += node == nullptr || node->kind > fg::graph::Kind::Torus ? 1 : 0;
>     }
>     EXPECT_EQ(wrong, 0U);
>     EXPECT_EQ(unnamed, 0U);
>     EXPECT_GE(good, points.size() / 100 * 99);
>     std::cout << "[ measured ] " << name << " on the GPU: " << good << " of " << points.size()
>               << " points within 0.001 mm, " << wrong << " wrong, " << quick->gpu().left
>               << " left to the reference, prepared in " << quick->gpu().preparing << " s\n";
>   }
> }
>
> // The card holds the formula of one design at a time. Jobs on two designs that run at once must not
> // get each other's.
> TEST(Engine, TwoDesignsAtOnceKeepTheirOwnFormulas) {
>   fg::api::EngineConfig with;
>   with.threads = 2;
>   with.gpu = true;
>   const auto card = fg::api::Engine::create(with);
>   const std::string shapes = std::string(FG_TEST_DATA_DIR) + "/shape/";
>   const std::vector<fg::Vec3> points = some_points(20000, 11);
>   fg::eval::EvalOptions options;
>   options.within_mm = 1e-3;
>   std::vector<std::shared_ptr<const fg::api::Scene>> scenes;
>   std::vector<std::vector<fg::eval::Sample>> right;
>   for (const char* const name : {"block_with_hole", "demo_block"}) {
>     const auto load = card->load_file(shapes + name + ".shape.json");
>     ASSERT_EQ(load->wait(), JobState::Succeeded);
>     scenes.push_back(load->scene());
>     const auto slow = card->evaluate(load->scene(), points);
>     ASSERT_EQ(slow->wait(), JobState::Succeeded);
>     right.emplace_back(slow->samples().begin(), slow->samples().end());
>   }
>   std::vector<std::shared_ptr<fg::api::EvalJob>> jobs;
>   for (std::size_t k = 0; k < 16; ++k) {
>     jobs.push_back(card->evaluate(scenes[k % 2], points, options));
>   }
>   std::size_t wrong = 0;
>   for (std::size_t k = 0; k < jobs.size(); ++k) {
>     ASSERT_EQ(jobs[k]->wait(), JobState::Succeeded);
>     if (!jobs[k]->gpu().used) GTEST_SKIP() << jobs[k]->gpu().why;
>     for (std::size_t i = 0; i < points.size(); ++i) {
>       const fg::eval::Sample& a = right[k % 2][i];
>       const fg::eval::Sample& b = jobs[k]->samples()[i];
>       wrong += std::fabs(a.value - b.value) > a.error_bound + b.error_bound ? 1 : 0;
>     }
>   }
>   EXPECT_EQ(wrong, 0U);
> }
>
> // The balls of a tool cover it as well as they say, and stick out of it no more than they say.
> TEST(Engine, AToolIsCoveredByItsBalls) {
>   const fg::api::BallNoseTool tools[] = {
>       {}, {0.5, 4.0, 10.0, 12.0, 0.02, 0.3}, {5.0, 60.0, 5.0, 8.0}, {3.0, 30.0, 0.0, 0.0}};
>   std::mt19937_64 rng(0x5eed'7001);
>   const auto share = [&rng] { return static_cast<double>(rng() >> 11) * 0x1.0p-53; };
>   for (const fg::api::BallNoseTool& t : tools) {
>     const fg::api::ToolBalls made = fg::api::balls(t);
>     ASSERT_FALSE(made.balls.empty());
>     EXPECT_LE(made.miss, t.miss + 1e-4);
>     EXPECT_LE(made.larger, 1.8 * t.holder_miss);
>     const bool holder = made.holder < made.balls.size();
>     EXPECT_EQ(holder, t.holder_radius > 0.0);
>     double most = 0.0;
>     for (int i = 0; i < 20000; ++i) {
>       const double turn = 6.283185307179586 * share();
>       double across = t.radius;
>       double z = t.radius + (t.length - t.radius) * share();
>       if (holder && i % 3 == 1) {
>         across = t.holder_radius;
>         z = t.length + t.holder_length * share();
>       } else if (holder && i % 3 == 2) {
>         across += (t.holder_radius - t.radius) * share();
>         z = t.length;
>       }
>       double least = 1e30;
>       for (const fg::brep::brick::Ball& b : made.balls) {
>         const fg::Vec3 way{across * std::cos(turn) - b.x, across * std::sin(turn) - b.y, z - b.z};
>         least = std::min(least, norm(way) - b.radius);
>       }
>       most = std::max(most, least);
>     }
>     EXPECT_LE(most, made.miss);
>     for (std::size_t i = 0; i < made.balls.size(); ++i) {
>       const fg::brep::brick::Ball& b = made.balls[i];
>       const bool of_holder = i >= made.holder;
>       const double more = of_holder ? made.larger : 0.0;
>       const double side = of_holder ? t.holder_radius : t.radius;
>       EXPECT_LE(std::hypot(b.x, b.y) + b.radius, side + more);
>       EXPECT_GE(b.z - b.radius, (of_holder ? t.length : 0.0) - more);
>     }
>   }
>   EXPECT_TRUE(fg::api::balls({-1.0}).balls.empty());
>   EXPECT_TRUE(fg::api::balls({3.0, 1.0}).balls.empty());
> }
>
> // A fixture beside a part with many versions, on the GPU and on the processor. The versions in one
> // call score as each of them does alone, from a fresh start. The fixture is prepared once.
> TEST(Engine, SimulationsKeepTheFixtureAndTryManyVersions) {
>   namespace brick = fg::brep::brick;
>   const std::string shapes = std::string(FG_TEST_DATA_DIR) + "/shape/";
>   const std::vector<brick::Ball> body = fg::api::balls({}).balls;
>   ASSERT_FALSE(body.empty());
>
>   auto motions = std::make_shared<fg::api::Motions>();
>   motions->body = body;
>   motions->runs = 40;
>   std::mt19937_64 rng(0x5eed'51a1);
>   const auto unit = [&rng] { return 2.0 * static_cast<double>(rng() >> 11) * 0x1.0p-53 - 1.0; };
>   for (std::uint32_t run = 0; run < motions->runs; ++run) {
>     fg::Vec3 p{60.0 * unit(), 40.0 * unit(), 12.0 + 12.0 * unit()};
>     const fg::Vec3 way{unit(), unit(), 0.1 * unit()};
>     for (int i = 0; i < 50; ++i, p = p + way) {
>       motions->poses.push_back({p.x, p.y, p.z, {1.0F, 0.0F, 0.0F, 0.0F}, run, 0});
>     }
>   }
>   std::vector<fg::api::SimulationResult> both;
>   for (const bool gpu : {true, false}) {
>     fg::api::EngineConfig config;
>     config.threads = 4;
>     config.gpu = gpu;
>     const auto engine = fg::api::Engine::create(config);
>     const auto part = engine->load_file(shapes + "milled_part.shape.json");
>     const auto clamp = engine->load_file(shapes + "block_with_hole.shape.json");
>     const auto vise = engine->load_file(data("milled_part.stp"));
>     ASSERT_EQ(part->wait(), JobState::Succeeded);
>     ASSERT_EQ(clamp->wait(), JobState::Succeeded);
>     ASSERT_EQ(vise->wait(), JobState::Succeeded) << vise->failure();
>     const fg::graph::Param size = part->scene()->graph.params()[0];
>
>     fg::api::Simulation ask;
>     ask.part = part->scene();
>     ask.motions = motions;
>     ask.around.resize(2);
>     ask.around[0].scene = clamp->scene();
>     ask.around[0].at.origin = {75.0, 0.0, 0.0};
>     ask.around[1].scene = vise->scene();
>     ask.around[1].at.origin = {-110.0, 10.0, 0.0};
>     ask.sizes = {size.name};
>     for (int i = 0; i < 12; ++i) ask.values.push_back(size.value * (1.0 - 0.01 * i));
>     ask.values[5] = std::numeric_limits<double>::quiet_NaN();
>     const auto first = engine->simulate(ask);
>     ASSERT_EQ(first->wait(), JobState::Succeeded) << first->failure();
>     const fg::api::SimulationResult& r = first->result();
>     ASSERT_EQ(r.versions, 12U);
>     ASSERT_EQ(r.scores.size(), 12U * motions->runs);
>     EXPECT_EQ(r.solids, 2U);
>     EXPECT_EQ(r.prepared, 2U);
>     std::array<std::size_t, 3> hits{};
>     std::size_t cut = 0;
>     for (std::uint32_t v = 0; v < r.versions; ++v) {
>       EXPECT_EQ(r.problems[v].empty(), v != 5) << v;
>       for (std::uint32_t run = 0; run < r.runs; ++run) {
>         const fg::api::MotionScore& m = r.scores[v * r.runs + run];
>         if (v == 5) {  // nothing is known, and it must not look free
>           EXPECT_EQ(m.score.at_least, -brick::kFar);
>           EXPECT_EQ(m.score.unsure, 50U);
>           continue;
>         }
>         ASSERT_LT(m.what, 3U);
>         ++hits[m.what];
>         cut += m.score.gouging;
>         EXPECT_EQ(motions->poses[m.score.pose].run, run);
>       }
>     }
>     EXPECT_GT(hits[0], 0U);
>     EXPECT_GT(hits[1] + hits[2], 0U);
>     EXPECT_GT(cut, 0U);
>
>     // One changed size: nothing else is prepared, and it is what a fresh start gives.
>     for (const std::size_t v : {std::size_t{3}, std::size_t{11}}) {
>       fg::api::Simulation one = ask;
>       one.values = {ask.values[v]};
>       const auto again = engine->simulate(one);
>       ASSERT_EQ(again->wait(), JobState::Succeeded) << again->failure();
>       EXPECT_EQ(again->result().prepared, 0U);
>       EXPECT_FALSE(again->result().copied);
>       std::string why;
>       const fg::api::NewSize to{size.name, ask.values[v]};
>       fg::api::Simulation start = one;
>       start.part = fg::api::changed(*ask.part, std::span(&to, 1), why);
>       ASSERT_NE(start.part, nullptr) << why;
>       start.sizes.clear();
>       start.values.clear();
>       const auto other = fg::api::Engine::create(config);
>       const auto fresh = other->simulate(start);
>       ASSERT_EQ(fresh->wait(), JobState::Succeeded) << fresh->failure();
>       EXPECT_EQ(fresh->result().prepared, 2U);
>       for (std::uint32_t run = 0; run < r.runs; ++run) {
>         const fg::api::MotionScore& a = r.scores[v * r.runs + run];
>         for (const auto* const job : {&again, &fresh}) {
>           const fg::api::MotionScore& b = (*job)->result().scores[run];
>           EXPECT_EQ(std::memcmp(&a.score, &b.score, sizeof a.score), 0) << v << " " << run;
>           EXPECT_EQ(a.patch, b.patch);
>           EXPECT_EQ(a.what, b.what);
>         }
>       }
>       // By its faces: everything the formula is certain of holds there too.
>       start.by_faces = true;
>       const auto exact = other->simulate(start);
>       ASSERT_EQ(exact->wait(), JobState::Succeeded) << exact->failure();
>       EXPECT_EQ(exact->result().prepared, 1U);
>       for (std::uint32_t run = 0; run < r.runs; ++run) {
>         const brick::Score& a = r.scores[v * r.runs + run].score;
>         const brick::Score& b = exact->result().scores[run].score;
>         EXPECT_LE(a.at_least, b.clearance + b.bound + 1e-4F);
>         EXPECT_GE(a.clearance + a.bound, b.at_least - 1e-4F);
>         EXPECT_EQ(b.unsure, 0U);
>       }
>     }
>     // A fixture that only moves is not prepared again, and a request that cannot be done says why.
>     ask.around[0].at.origin.x = 70.0;
>     const auto moved = engine->simulate(ask);
>     ASSERT_EQ(moved->wait(), JobState::Succeeded) << moved->failure();
>     EXPECT_EQ(moved->result().prepared, 0U);
>     fg::api::Simulation bad = ask;
>     bad.sizes = {"no such size"};
>     const auto unknown = engine->simulate(bad);
>     ASSERT_EQ(unknown->wait(), JobState::Succeeded) << unknown->failure();
>     EXPECT_NE(unknown->result().problems[0].find("no such size"), std::string::npos);
>     bad.motions = nullptr;
>     const auto none = engine->simulate(bad);
>     EXPECT_EQ(none->wait(), JobState::Failed);
>     EXPECT_NE(none->failure(), "");
>     both.push_back(r);
>     std::cout << "[ measured ] " << (r.device.empty() ? "the processor" : r.device) << ": solids "
>               << 1e3 * r.preparing << " ms, 12 versions " << 1e3 * r.building << " ms, "
>               << r.scores.size() << " motions " << 1e3 * r.scoring << " ms\n";
>   }
>   for (std::size_t i = 0; i < both[0].scores.size(); ++i) {
>     EXPECT_EQ(std::memcmp(&both[0].scores[i].score, &both[1].scores[i].score, sizeof(brick::Score)),
>               0)
>         << i;
>   }
> }
>
> TEST(Engine, AnEvaluationCanBeCancelledAndThenPublishesNothing) {
>   const auto engine = Engine::create();
>   const auto load = engine->load_file(data("assembly_nauo.stp"));
>   ASSERT_EQ(load->wait(), JobState::Succeeded);
>   // Far more points than can be done before the cancel arrives.
>   const auto job = engine->evaluate(load->scene(), some_points(400'000, 7));
>   const auto give_up = std::chrono::steady_clock::now() + std::chrono::seconds(60);
>   while (job->progress().fraction <= 0.0 && std::chrono::steady_clock::now() < give_up) {
>     std::this_thread::yield();
>   }
>   const fg::api::JobProgress p = job->progress();
>   EXPECT_EQ(p.state, JobState::Running);
>   EXPECT_GT(p.fraction, 0.0);
>   EXPECT_LT(p.fraction, 1.0);
>   job->cancel();
>   EXPECT_EQ(job->wait(), JobState::Cancelled);
>   EXPECT_TRUE(job->samples().empty());
> }
>
> // ----------------------------------------------------------------------------- queries
> TEST(Query, TheClosestPointIsOnTheSurfaceAtTheDistanceTheProbeGives) {
>   const auto engine = Engine::create();
>   const auto load = engine->load_file(data("assembly_nauo.stp"));
>   ASSERT_EQ(load->wait(), JobState::Succeeded);
>   const fg::compile::Program& program = *load->scene()->program;
>   int found = 0;
>   int not_found = 0;
>   for (const fg::Vec3& p : some_points(2000, 0x5eed'c105)) {
>     const fg::eval::Sample probe = fg::query::probe(program, p);
>     const fg::query::Closest c = fg::query::closest_point(program, p);
>     EXPECT_EQ(c.status, probe.status);
>     EXPECT_EQ(c.patch, probe.patch);
>     EXPECT_EQ(c.found, probe.status == fg::eval::Status::Certified);
>     if (!c.found) {
>       ++not_found;
>       continue;
>     }
>     ++found;
>     // The point is on the surface, and it is as far away as the probe says.
>     const fg::eval::Sample there = fg::query::probe(program, c.point);
>     EXPECT_LE(std::abs(there.value), there.error_bound + c.point_error + 1e-12);
>     EXPECT_NEAR(norm(c.point - p), std::abs(probe.value),
>                 probe.error_bound + c.point_error + 1e-12);
>     EXPECT_EQ(c.distance, std::abs(probe.value));
>     EXPECT_EQ(c.error_bound, probe.error_bound);
>   }
>   EXPECT_GT(found, 1500);
>   std::cout << "[ query    ] closest point: " << found << " found, " << not_found
>             << " not certified\n";
> }
>
> TEST(Engine, StatesHaveNames) {
>   EXPECT_STREQ(fg::api::to_string(JobState::Queued), "queued");
>   EXPECT_STREQ(fg::api::to_string(JobState::Running), "running");
>   EXPECT_STREQ(fg::api::to_string(JobState::Succeeded), "succeeded");
>   EXPECT_STREQ(fg::api::to_string(JobState::Failed), "failed");
>   EXPECT_STREQ(fg::api::to_string(JobState::Cancelled), "cancelled");
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Array_14]] - `imports` [EXTRACTED]
- [[Memory_5]] - `imports` [EXTRACTED]
- [[P1 tests by module]] - `implements` [INFERRED]
- [[Seen_1]] - `contains` [EXTRACTED]
- [[TEST()_44]] - `contains` [EXTRACTED]
- [[TestImporter]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[data()_3]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - `references` [EXTRACTED]
- [[future]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[report_of()_1]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[some_points()]] - `contains` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[stdexcept]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[thread_5]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185
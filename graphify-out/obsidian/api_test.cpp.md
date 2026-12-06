---
source_file: "tests/api_test.cpp"
type: "code"
community: "Community 60"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# api_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/api_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp) · 375 lines

Recent commits:

- 2026-12-05 · `814fc2a` · api, query: load and evaluation jobs, probe and closest point
- 2026-12-03 · `1f4a21e` · P1: inspection report, engine facade, fg inspect and fg view

Opening comment:

```cpp
// The engine facade: imports run as jobs, report progress, can be cancelled, and publish nothing
// unless they succeed (docs/ARCHITECTURE.md, section 12).
```

> [!abstract]- Full source (375 lines)
> ```cpp
> // The engine facade: imports run as jobs, report progress, can be cancelled, and publish nothing
> // unless they succeed (docs/ARCHITECTURE.md, section 12).
> #include <gtest/gtest.h>
>
> #include <algorithm>
> #include <atomic>
> #include <chrono>
> #include <cmath>
> #include <future>
> #include <iostream>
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
>   EXPECT_EQ(engine->version().minor, 2);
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
- [[P1 tests by module]] - `implements` [INFERRED]
- [[Seen]] - `contains` [EXTRACTED]
- [[TEST()_16]] - `contains` [EXTRACTED]
- [[TestImporter]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[data()_1]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report and CLI tests]] - `references` [EXTRACTED]
- [[future]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[memory]] - `imports` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[report_of()]] - `contains` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[some_points()]] - `contains` [EXTRACTED]
- [[span_12]] - `imports` [EXTRACTED]
- [[stdexcept]] - `imports` [EXTRACTED]
- [[string_53]] - `imports` [EXTRACTED]
- [[thread_2]] - `imports` [EXTRACTED]
- [[vector_56]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60
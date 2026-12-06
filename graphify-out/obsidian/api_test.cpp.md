---
source_file: "tests/api_test.cpp"
type: "code"
community: "Core Headers and Tests"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Core_Headers_and_Tests
---

# api_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/api_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp) · 209 lines

Recent commits:

- 2026-12-03 · `1f4a21e` · P1: inspection report, engine facade, fg inspect and fg view

Opening comment:

```cpp
// The engine facade: imports run as jobs, report progress, can be cancelled, and publish nothing
// unless they succeed (docs/ARCHITECTURE.md, section 12).
```

> [!abstract]- Full source (209 lines)
> ```cpp
> // The engine facade: imports run as jobs, report progress, can be cancelled, and publish nothing
> // unless they succeed (docs/ARCHITECTURE.md, section 12).
> #include <gtest/gtest.h>
>
> #include <atomic>
> #include <chrono>
> #include <future>
> #include <memory>
> #include <stdexcept>
> #include <string>
> #include <thread>
>
> #include "fieldgeom/api/engine.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/io/report.h"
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
>   EXPECT_EQ(engine->version().minor, 1);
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
- [[TEST()_14]] - `contains` [EXTRACTED]
- [[TestImporter]] - `contains` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[data()_1]] - `contains` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report and CLI tests]] - `references` [EXTRACTED]
- [[future]] - `imports` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[memory]] - `imports` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[report_of()]] - `contains` [EXTRACTED]
- [[stdexcept]] - `imports` [EXTRACTED]
- [[string_42]] - `imports` [EXTRACTED]
- [[thread_2]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Core_Headers_and_Tests
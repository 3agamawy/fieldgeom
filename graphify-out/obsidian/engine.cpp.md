---
source_file: "src/api/engine.cpp"
type: "code"
community: "Engine Import Jobs"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Import_Jobs
---

# engine.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/api/engine.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp) · 170 lines

Recent commits:

- 2026-12-03 · `1f4a21e` · P1: inspection report, engine facade, fg inspect and fg view

> [!abstract]- Full source (170 lines)
> ```cpp
> #include "fieldgeom/api/engine.h"
>
> #include <algorithm>
> #include <atomic>
> #include <cctype>
> #include <exception>
> #include <mutex>
> #include <thread>
>
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/step/reader.h"
>
> namespace fg::api {
>
> const char* to_string(JobState s) noexcept {
>   switch (s) {
>     case JobState::Queued:
>       return "queued";
>     case JobState::Running:
>       return "running";
>     case JobState::Succeeded:
>       return "succeeded";
>     case JobState::Failed:
>       return "failed";
>     case JobState::Cancelled:
>       return "cancelled";
>   }
>   return "unknown";
> }
>
> struct ImportJob::Impl final : JobContext {
>   // What the running import sees.
>   void report(std::string_view stage, double fraction) override {
>     const std::lock_guard<std::mutex> lock(mutex);
>     progress.stage = stage;
>     progress.fraction = std::clamp(fraction, 0.0, 1.0);
>   }
>   bool cancelled() const override { return cancel.load(std::memory_order_relaxed); }
>
>   void finish(JobState state, std::string_view stage) {
>     const std::lock_guard<std::mutex> lock(mutex);
>     progress.state = state;
>     progress.stage = stage;
>     if (state == JobState::Succeeded) progress.fraction = 1.0;
>   }
>
>   void run(const ImporterRegistry& importers, io::ByteSource& from,
>            const io::ImportOptions& options) {
>     {
>       const std::lock_guard<std::mutex> lock(mutex);
>       progress.state = JobState::Running;
>     }
>     try {
>       if (cancelled()) {
>         finish(JobState::Cancelled, "cancelled");
>         return;
>       }
>       const io::Importer* importer = importers.find(from);
>       if (importer == nullptr) {
>         failure = "no importer recognizes \"" + from.name() + "\"";
>         finish(JobState::Failed, "failed");
>         return;
>       }
>       io::ImportResult read = importer->import(from, options, *this);
>       if (read.cancelled || cancelled()) {
>         finish(JobState::Cancelled, "cancelled");
>         return;
>       }
>       result = std::move(read);  // only a finished import is published
>       finish(JobState::Succeeded, "done");
>     } catch (const std::exception& e) {
>       failure = std::string("the import stopped: ") + e.what();
>       finish(JobState::Failed, "failed");
>     }
>   }
>
>   mutable std::mutex mutex;
>   JobProgress progress;
>   std::atomic<bool> cancel{false};
>   io::ImportResult result;
>   std::string failure;
>   std::unique_ptr<io::ByteSource> source;
>   std::thread thread;
> };
>
> ImportJob::ImportJob(std::unique_ptr<Impl> impl) : impl_(std::move(impl)) {}
>
> ImportJob::~ImportJob() {
>   cancel();
>   wait();
> }
>
> JobProgress ImportJob::progress() const {
>   const std::lock_guard<std::mutex> lock(impl_->mutex);
>   return impl_->progress;
> }
>
> void ImportJob::cancel() { impl_->cancel.store(true, std::memory_order_relaxed); }
>
> JobState ImportJob::wait() {
>   if (impl_->thread.joinable()) impl_->thread.join();
>   return progress().state;
> }
>
> const io::ImportResult& ImportJob::result() const { return impl_->result; }
> const std::string& ImportJob::failure() const { return impl_->failure; }
>
> void ImporterRegistry::add(std::unique_ptr<io::Importer> importer) {
>   if (importer) importers_.push_back(std::move(importer));
> }
>
> std::vector<io::ImporterInfo> ImporterRegistry::list() const {
>   std::vector<io::ImporterInfo> out;
>   for (const auto& i : importers_) out.push_back(i->info());
>   return out;
> }
>
> const io::Importer* ImporterRegistry::find(io::ByteSource& source) const {
>   for (const auto& i : importers_) {
>     if (i->probe(source).recognized) return i.get();
>   }
>   const std::string name = source.name();
>   const std::size_t dot = name.rfind('.');
>   if (dot == std::string::npos) return nullptr;
>   std::string extension = name.substr(dot + 1);
>   for (char& c : extension) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
>   for (const auto& i : importers_) {
>     const std::vector<std::string> known = i->info().extensions;
>     if (std::find(known.begin(), known.end(), extension) != known.end()) return i.get();
>   }
>   return nullptr;
> }
>
> std::unique_ptr<Engine> Engine::create(const EngineConfig&) {
>   std::unique_ptr<Engine> engine(new Engine());
>   engine->importers_.add(step::make_importer());
>   return engine;
> }
>
> std::unique_ptr<ImportJob> Engine::import(std::unique_ptr<io::ByteSource> source,
>                                           const io::ImportOptions& options) {
>   auto impl = std::make_unique<ImportJob::Impl>();
>   ImportJob::Impl* job = impl.get();
>   job->source = std::move(source);
>   const ImporterRegistry* importers = &importers_;
>   job->thread = std::thread([job, importers, options] {
>     if (job->source == nullptr) {
>       job->failure = "there is nothing to read";
>       job->finish(JobState::Failed, "failed");
>       return;
>     }
>     job->run(*importers, *job->source, options);
>   });
>   return std::unique_ptr<ImportJob>(new ImportJob(std::move(impl)));
> }
>
> std::unique_ptr<ImportJob> Engine::import_file(const std::string& path,
>                                                const io::ImportOptions& options) {
>   auto file = std::make_unique<io::FileSource>(path);
>   if (!file->ok()) {
>     // A job that has failed already, so that the caller has one way to learn of every failure.
>     auto impl = std::make_unique<ImportJob::Impl>();
>     impl->failure = "cannot open \"" + path + "\"";
>     impl->finish(JobState::Failed, "failed");
>     return std::unique_ptr<ImportJob>(new ImportJob(std::move(impl)));
>   }
>   return import(std::move(file), options);
> }
>
> }  // namespace fg::api
> ```
<!-- context:end -->

## Connections
- [[Enginecreate()]] - `contains` [EXTRACTED]
- [[Engineimport()]] - `contains` [EXTRACTED]
- [[Engineimport_file()]] - `contains` [EXTRACTED]
- [[ImportJobImpl]] - `contains` [EXTRACTED]
- [[ImportJobImportJob()]] - `contains` [EXTRACTED]
- [[ImportJobcancel()]] - `contains` [EXTRACTED]
- [[ImportJobfailure()]] - `contains` [EXTRACTED]
- [[ImportJobprogress()]] - `contains` [EXTRACTED]
- [[ImportJobresult()]] - `contains` [EXTRACTED]
- [[ImportJobwait()]] - `contains` [EXTRACTED]
- [[ImporterRegistryadd()]] - `contains` [EXTRACTED]
- [[ImporterRegistryfind()]] - `contains` [EXTRACTED]
- [[ImporterRegistrylist()]] - `contains` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[atomic_2]] - `imports` [EXTRACTED]
- [[cctype]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[exception]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[mutex_2]] - `imports` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[thread_2]] - `imports` [EXTRACTED]
- [[to_string()_3]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Import_Jobs
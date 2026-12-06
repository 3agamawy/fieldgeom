---
source_file: "src/api/engine.cpp"
type: "code"
community: "Import Job Internals"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Import_Job_Internals
---

# ImportJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:31](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:31)

```cpp
struct ImportJob::Impl final : JobContext {
  // What the running import sees.
  void report(std::string_view stage, double fraction) override {
    const std::lock_guard<std::mutex> lock(mutex);
    progress.stage = stage;
    progress.fraction = std::clamp(fraction, 0.0, 1.0);
  }
  bool cancelled() const override { return cancel.load(std::memory_order_relaxed); }

  void finish(JobState state, std::string_view stage) {
    const std::lock_guard<std::mutex> lock(mutex);
    progress.state = state;
    progress.stage = stage;
    if (state == JobState::Succeeded) progress.fraction = 1.0;
  }

  void run(const ImporterRegistry& importers, io::ByteSource& from,
           const io::ImportOptions& options) {
    {
      const std::lock_guard<std::mutex> lock(mutex);
      progress.state = JobState::Running;
    }
    try {
      if (cancelled()) {
        finish(JobState::Cancelled, "cancelled");
        return;
      }
      const io::Importer* importer = importers.find(from);
      if (importer == nullptr) {
        failure = "no importer recognizes \"" + from.name() + "\"";
        finish(JobState::Failed, "failed");
        return;
      }
      io::ImportResult read = importer->import(from, options, *this);
      if (read.cancelled || cancelled()) {
        finish(JobState::Cancelled, "cancelled");
        return;
      }
      result = std::move(read);  // only a finished import is published
      finish(JobState::Succeeded, "done");
    } catch (const std::exception& e) {
      failure = std::string("the import stopped: ") + e.what();
      finish(JobState::Failed, "failed");
    }
  }

  mutable std::mutex mutex;
  JobProgress progress;
  std::atomic<bool> cancel{false};
  io::ImportResult result;
  std::string failure;
  std::unique_ptr<io::ByteSource> source;
  std::thread thread;
};
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_3]] - `method` [EXTRACTED]
- [[dot-finish()_2]] - `method` [EXTRACTED]
- [[dot-report()_3]] - `method` [EXTRACTED]
- [[dot-run()_3]] - `method` [EXTRACTED]
- [[ByteSource]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[JobContext]] - `inherits` [EXTRACTED]
- [[JobProgress]] - `references` [EXTRACTED]
- [[atomic_1]] - `references` [EXTRACTED]
- [[cancel]] - `defines` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[failure]] - `defines` [EXTRACTED]
- [[mutex_1]] - `defines` [EXTRACTED]
- [[mutex]] - `references` [EXTRACTED]
- [[progress]] - `defines` [EXTRACTED]
- [[result_3]] - `defines` [EXTRACTED]
- [[source_11]] - `defines` [EXTRACTED]
- [[string_13]] - `references` [EXTRACTED]
- [[thread_1]] - `defines` [EXTRACTED]
- [[thread]] - `references` [EXTRACTED]
- [[unique_ptr_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Import_Job_Internals
---
source_file: "src/api/engine.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# Job::Core

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::Core` · in [[engine.cpp]] · [src/api/engine.cpp:53](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:53)

```cpp
// What every job has: its progress, its cancel flag, its failure and its thread.
struct Job::Core : JobContext {
  // What the running work sees.
  void report(std::string_view stage, double fraction) override {
    const std::lock_guard<std::mutex> lock(mutex);
    progress.stage = stage;
    progress.fraction = std::clamp(fraction, 0.0, 1.0);
  }
  bool cancelled() const override { return cancel.load(std::memory_order_relaxed); }

  void finish(JobState state) {
    const std::lock_guard<std::mutex> lock(mutex);
    progress.state = state;
    progress.stage = state == JobState::Succeeded ? "done" : to_string(state);
    if (state == JobState::Succeeded) progress.fraction = 1.0;
  }
  // For a job that has failed before it started, so that the caller has one way to learn of
  // every failure.
  void fail(std::string why) {
    failure = std::move(why);
    finish(JobState::Failed);
  }

  // Runs `work` on the job's own thread. It says how the job ended, and what it throws fails
  // the job and nothing else.
  template <typename Work>
  void start(const char* what, Work work) {
    thread = std::thread([this, what, work = std::move(work)]() mutable {
      {
        const std::lock_guard<std::mutex> lock(mutex);
        progress.state = JobState::Running;
      }
      JobState end = JobState::Cancelled;
      try {
        if (!cancelled()) end = work();
      } catch (const std::exception& e) {
        failure = std::string("the ") + what + " stopped: " + e.what();
        end = JobState::Failed;
      }
      finish(end);
    });
  }

  // Reads `from` with the importer that knows it. Only a finished import is handed out.
  JobState read(JobContext& context, const ImporterRegistry& importers, io::ByteSource* from,
                const io::ImportOptions& options, io::ImportResult& out) {
    if (from == nullptr) {
      failure = "there is nothing to read";
      return JobState::Failed;
    }
    const io::Importer* importer = importers.find(*from);
    if (importer == nullptr) {
      failure = "no importer recognizes \"" + from->name() + "\"";
      return JobState::Failed;
    }
    io::ImportResult result = importer->import(*from, options, context);
    if (result.cancelled || cancelled()) return JobState::Cancelled;
    out = std::move(result);
    return JobState::Succeeded;
  }

  mutable std::mutex mutex;
  JobProgress progress;
  std::atomic<bool> cancel{false};
  std::string failure;
  std::thread thread;
};
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_4]] - `method` [EXTRACTED]
- [[dot-fail()_3]] - `method` [EXTRACTED]
- [[dot-finish()_2]] - `method` [EXTRACTED]
- [[dot-read()_1]] - `method` [EXTRACTED]
- [[dot-report()_4]] - `method` [EXTRACTED]
- [[dot-start()]] - `method` [EXTRACTED]
- [[JobContext]] - `inherits` [EXTRACTED]
- [[JobProgress]] - `references` [EXTRACTED]
- [[atomic_1]] - `references` [EXTRACTED]
- [[cancel]] - `defines` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[failure]] - `defines` [EXTRACTED]
- [[mutex_1]] - `defines` [EXTRACTED]
- [[mutex]] - `references` [EXTRACTED]
- [[progress]] - `defines` [EXTRACTED]
- [[string_27]] - `references` [EXTRACTED]
- [[thread_1]] - `defines` [EXTRACTED]
- [[thread]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission
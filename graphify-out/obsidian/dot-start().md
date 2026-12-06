---
source_file: "src/api/engine.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# .start()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::Core::start` · in [[engine.cpp]] · [src/api/engine.cpp:78](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:78)

```cpp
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
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_4]] - `calls` [EXTRACTED]
- [[dot-finish()_2]] - `calls` [EXTRACTED]
- [[JobCore]] - `method` [EXTRACTED]
- [[thread_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission
---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L726"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .wait_for_work()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:726](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:726)

```cpp
  void wait_for_work() {
    std::uint64_t seen = 0;
    std::unique_lock lock(mutex_);
    while (true) {
      start_.wait(lock, [&] { return stop_ || round_ != seen; });
      if (stop_) {
        return;
      }
      seen = round_;
      const std::function<void()>* job = job_;
      lock.unlock();
      (*job)();
      lock.lock();
      if (--busy_ == 0) {
        done_.notify_one();
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-OnThreads()]] - `calls` [EXTRACTED]
- [[OnThreads]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157
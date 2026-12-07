---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 41"
location: "L629"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .~OnThreads()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:629](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:629)

```cpp
  ~OnThreads() {
    {
      const std::lock_guard lock(mutex_);
      stop_ = true;
    }
    start_.notify_all();
    for (std::thread& t : pool_) {
      t.join();
    }
  }
```
<!-- context:end -->

## Connections
- [[OnThreads]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_41
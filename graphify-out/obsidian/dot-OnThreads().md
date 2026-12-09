---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L662"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .OnThreads()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:662](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:662)

```cpp
  explicit OnThreads(unsigned threads) {
    for (unsigned i = 1; i < threads; ++i) {
      pool_.emplace_back([this] { wait_for_work(); });
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-wait_for_work()]] - `calls` [EXTRACTED]
- [[OnThreads]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157
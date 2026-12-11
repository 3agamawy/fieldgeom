---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 24"
location: "L663"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_24
---

# .OnThreads()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:663](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:663)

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

#graphify/code #graphify/EXTRACTED #community/Community_24
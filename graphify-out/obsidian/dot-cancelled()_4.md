---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 159"
location: "L148"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# .cancelled()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::Core::cancelled` · in [[engine.cpp]] · [src/api/engine.cpp:148](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:148)

```cpp
  bool cancelled() const override { return cancel.load(std::memory_order_relaxed); }
```
<!-- context:end -->

## Connections
- [[dot-end()]] - `calls` [EXTRACTED]
- [[dot-read()_3]] - `calls` [EXTRACTED]
- [[dot-run()_6]] - `calls` [EXTRACTED]
- [[dot-run()_7]] - `calls` [EXTRACTED]
- [[dot-start()]] - `calls` [EXTRACTED]
- [[JobCore]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159
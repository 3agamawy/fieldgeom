---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 149"
location: "L185"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_149
---

# .cancelled()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::Core::cancelled` · in [[engine.cpp]] · [src/api/engine.cpp:185](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:185)

```cpp
  bool cancelled() const override { return cancel.load(std::memory_order_relaxed); }
```
<!-- context:end -->

## Connections
- [[dot-end()]] - `calls` [EXTRACTED]
- [[dot-read()_3]] - `calls` [EXTRACTED]
- [[dot-run()_9]] - `calls` [EXTRACTED]
- [[dot-run()_11]] - `calls` [EXTRACTED]
- [[dot-start()_1]] - `calls` [EXTRACTED]
- [[JobCore]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_149
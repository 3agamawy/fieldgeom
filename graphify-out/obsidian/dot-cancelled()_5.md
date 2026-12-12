---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L186"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# .cancelled()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::Core::cancelled` · in [[engine.cpp]] · [src/api/engine.cpp:186](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:186)

```cpp
  bool cancelled() const override { return cancel.load(std::memory_order_relaxed); }
```
<!-- context:end -->

## Connections
- [[dot-end()_1]] - `calls` [EXTRACTED]
- [[dot-read()_4]] - `calls` [EXTRACTED]
- [[dot-run()_9]] - `calls` [EXTRACTED]
- [[dot-run()_10]] - `calls` [EXTRACTED]
- [[dot-run()_11]] - `calls` [EXTRACTED]
- [[dot-run()_12]] - `calls` [EXTRACTED]
- [[dot-run()_14]] - `calls` [EXTRACTED]
- [[dot-run()_15]] - `calls` [EXTRACTED]
- [[dot-start()_1]] - `calls` [EXTRACTED]
- [[JobCore]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54
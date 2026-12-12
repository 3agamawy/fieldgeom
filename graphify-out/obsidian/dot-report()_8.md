---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L181"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# .report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::Core::report` · in [[engine.cpp]] · [src/api/engine.cpp:181](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:181)

```cpp
  // What the running work sees.
  void report(std::string_view stage, double fraction) override {
    const std::lock_guard<std::mutex> lock(mutex);
    progress.stage = stage;
    progress.fraction = std::clamp(fraction, 0.0, 1.0);
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_10]] - `calls` [EXTRACTED]
- [[dot-run()_11]] - `calls` [EXTRACTED]
- [[dot-run()_12]] - `calls` [EXTRACTED]
- [[JobCore]] - `method` [EXTRACTED]
- [[string_view_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54
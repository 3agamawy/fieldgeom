---
source_file: "src/api/engine.cpp"
type: "code"
community: "Import Job Internals"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Import_Job_Internals
---

# .report()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::Impl::report` · in [[engine.cpp]] · [src/api/engine.cpp:33](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:33)

```cpp
  // What the running import sees.
  void report(std::string_view stage, double fraction) override {
    const std::lock_guard<std::mutex> lock(mutex);
    progress.stage = stage;
    progress.fraction = std::clamp(fraction, 0.0, 1.0);
  }
```
<!-- context:end -->

## Connections
- [[ImportJobImpl]] - `method` [EXTRACTED]
- [[string_view_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Import_Job_Internals
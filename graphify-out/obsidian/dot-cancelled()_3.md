---
source_file: "src/api/engine.cpp"
type: "code"
community: "Import Job Internals"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Import_Job_Internals
---

# .cancelled()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::Impl::cancelled` · in [[engine.cpp]] · [src/api/engine.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:38)

```cpp
  bool cancelled() const override { return cancel.load(std::memory_order_relaxed); }
```
<!-- context:end -->

## Connections
- [[dot-run()_2]] - `calls` [EXTRACTED]
- [[ImportJobImpl]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Import_Job_Internals
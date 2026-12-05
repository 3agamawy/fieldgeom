---
source_file: "src/api/engine.cpp"
type: "code"
community: "Job Progress"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Job_Progress
---

# ImportJob::progress()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::progress` · in [[engine.cpp]] · [src/api/engine.cpp:93](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:93)

```cpp
JobProgress ImportJob::progress() const {
  const std::lock_guard<std::mutex> lock(impl_->mutex);
  return impl_->progress;
}
```
<!-- context:end -->

## Connections
- [[ImportJob]] - `method` [EXTRACTED]
- [[JobProgress]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Job_Progress
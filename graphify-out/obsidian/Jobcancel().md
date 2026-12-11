---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 167"
location: "L257"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_167
---

# Job::cancel()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::cancel` · in [[engine.cpp]] · [src/api/engine.cpp:257](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:257)

```cpp
void Job::cancel() { core_->cancel.store(true, std::memory_order_relaxed); }
```
<!-- context:end -->

## Connections
- [[Job]] - `method` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_167
---
source_file: "src/api/engine.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# Job::progress()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Job::progress` · in [[engine.cpp]] · [src/api/engine.cpp:127](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:127)

```cpp
JobProgress Job::progress() const {
  const std::lock_guard<std::mutex> lock(core_->mutex);
  return core_->progress;
}
```
<!-- context:end -->

## Connections
- [[Job]] - `method` [EXTRACTED]
- [[JobProgress]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission
---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 212"
location: "L565"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# Engine::memory()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::memory` · in [[engine.cpp]] · [src/api/engine.cpp:565](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:565)

```cpp
MemoryUse Engine::memory() const {
  if (keeper_ == nullptr) {
    MemoryUse none;
    none.from = kNoCard;
    return none;
  }
  return keeper_->memory();
}
```
<!-- context:end -->

## Connections
- [[dot-memory()_2]] - `calls` [INFERRED]
- [[Engine_1]] - `method` [EXTRACTED]
- [[MemoryUse_2]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212
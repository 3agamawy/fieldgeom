---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 88"
location: "L574"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# Engine::forget()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::forget` · in [[engine.cpp]] · [src/api/engine.cpp:574](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:574)

```cpp
void Engine::forget(const std::shared_ptr<const Scene>& scene) {
  if (keeper_ != nullptr && scene != nullptr) keeper_->forget(scene->program.get());
}
```
<!-- context:end -->

## Connections
- [[dot-forget()_1]] - `calls` [INFERRED]
- [[Engine_1]] - `method` [EXTRACTED]
- [[Scene_28]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88
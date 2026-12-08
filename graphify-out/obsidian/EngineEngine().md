---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 109"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# Engine::Engine()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::Engine` · in [[engine.cpp]] · [src/api/engine.cpp:118](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:118)

```cpp
Engine::Engine(const EngineConfig& config)
    : config_(config), keeper_(config.gpu ? std::make_shared<GpuKeeper>() : nullptr) {}
```
<!-- context:end -->

## Connections
- [[EngineConfig]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109
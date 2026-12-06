---
source_file: "src/api/engine.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L233"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Engine::create()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::create` · in [[engine.cpp]] · [src/api/engine.cpp:233](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:233)

```cpp
// ------------------------------------------------------------------------------- engine
std::unique_ptr<Engine> Engine::create(const EngineConfig& config) {
  std::unique_ptr<Engine> engine(new Engine(config));
  engine->config_.threads = std::max(1U, config.threads);
  engine->importers_.add(step::make_importer());
  return engine;
}
```
<!-- context:end -->

## Connections
- [[Engine]] - `method` [EXTRACTED]
- [[EngineConfig]] - `references` [EXTRACTED]
- [[ImporterRegistry]] - `references` [INFERRED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[unique_ptr_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity
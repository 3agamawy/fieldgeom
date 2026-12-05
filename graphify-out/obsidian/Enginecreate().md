---
source_file: "src/api/engine.cpp"
type: "code"
community: "Engine Facade"
location: "L134"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Engine_Facade
---

# Engine::create()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::create` · in [[engine.cpp]] · [src/api/engine.cpp:134](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:134)

```cpp
std::unique_ptr<Engine> Engine::create(const EngineConfig&) {
  std::unique_ptr<Engine> engine(new Engine());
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
- [[unique_ptr_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Engine_Facade
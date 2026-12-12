---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 136"
location: "L1220"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_136
---

# BrickEngine::build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::build` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1220](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1220)

```text
std::unique_ptr<BrickEngine> BrickEngine::build(const brep::brick::Tables& tables, double& seconds,
                                                std::string& why, int device, std::size_t limit) {
  if (!card_there(device, why)) {
    return nullptr;
  }
  auto engine = std::make_unique<Engine>(device, limit);
  const bool good = engine->make(tables, seconds);
  why = engine->why();
  return good ? std::move(engine) : nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-make()_1]] - `calls` [EXTRACTED]
- [[dot-why()]] - `calls` [EXTRACTED]
- [[BrickEngine]] - `method` [EXTRACTED]
- [[Tables_5]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[card_there()]] - `calls` [EXTRACTED]
- [[size_t_65]] - `references` [EXTRACTED]
- [[string_18]] - `references` [EXTRACTED]
- [[unique_ptr]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_136
---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 318"
location: "L885"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_318
---

# BrickEngine::build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::build` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:885](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:885)

```text
std::unique_ptr<BrickEngine> BrickEngine::build(const brep::brick::Tables& tables, double& seconds,
                                                std::string& why, int device) {
  if (!card_there(device, why)) {
    return nullptr;
  }
  auto engine = std::make_unique<Engine>(device);
  const bool good = engine->make(tables, seconds);
  why = engine->why();
  return good ? std::move(engine) : nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-make()]] - `calls` [EXTRACTED]
- [[dot-why()]] - `calls` [EXTRACTED]
- [[BrickEngine]] - `method` [EXTRACTED]
- [[Tables_2]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[card_there()]] - `calls` [EXTRACTED]
- [[string_70]] - `references` [EXTRACTED]
- [[unique_ptr_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_318
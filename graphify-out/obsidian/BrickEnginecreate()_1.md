---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 318"
location: "L874"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_318
---

# BrickEngine::create()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::create` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:874](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:874)

```text
std::unique_ptr<BrickEngine> BrickEngine::create(const brep::Bricks& bricks, std::string& why,
                                                 int device) {
  if (!card_there(device, why)) {
    return nullptr;
  }
  auto engine = std::make_unique<Engine>(device);
  const bool good = engine->load(bricks);
  why = engine->why();
  return good ? std::move(engine) : nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-load()_3]] - `calls` [EXTRACTED]
- [[dot-why()]] - `calls` [EXTRACTED]
- [[BrickEngine]] - `method` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[card_there()]] - `calls` [EXTRACTED]
- [[string_70]] - `references` [EXTRACTED]
- [[unique_ptr_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_318
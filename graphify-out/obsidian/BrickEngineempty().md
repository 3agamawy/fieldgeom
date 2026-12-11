---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 131"
location: "L1139"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# BrickEngine::empty()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::empty` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1139](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1139)

```text
std::unique_ptr<BrickEngine> BrickEngine::empty(std::string& why, int device) {
  if (!card_there(device, why)) {
    return nullptr;
  }
  auto engine = std::make_unique<Engine>(device);
  const bool good = engine->no_solids();
  why = engine->why();
  return good ? std::move(engine) : nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-no_solids()]] - `calls` [EXTRACTED]
- [[dot-why()]] - `calls` [EXTRACTED]
- [[BrickEngine]] - `method` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[card_there()]] - `calls` [EXTRACTED]
- [[string_18]] - `references` [EXTRACTED]
- [[unique_ptr_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_131
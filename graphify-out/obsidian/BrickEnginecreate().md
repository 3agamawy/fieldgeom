---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L1117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# BrickEngine::create()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::create` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1117](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1117)

```text
std::unique_ptr<BrickEngine> BrickEngine::create(const brep::Bricks& bricks, std::string& why,
                                                 int device, std::size_t limit) {
  if (!card_there(device, why)) {
    return nullptr;
  }
  auto engine = std::make_unique<Engine>(device, limit);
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
- [[size_t_53]] - `references` [EXTRACTED]
- [[string_17]] - `references` [EXTRACTED]
- [[unique_ptr_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132
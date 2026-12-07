---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 190"
location: "L284"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# BrickEngine::create()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::create` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:284](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:284)

```text
std::unique_ptr<BrickEngine> BrickEngine::create(const brep::Bricks& bricks, std::string& why) {
  if (!card_there(why)) {
    return nullptr;
  }
  auto engine = std::make_unique<Engine>();
  const bool good = engine->load(bricks);
  why = engine->why();
  return good ? std::move(engine) : nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-load()_1]] - `calls` [EXTRACTED]
- [[dot-why()]] - `calls` [EXTRACTED]
- [[BrickEngine]] - `method` [EXTRACTED]
- [[Bricks]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[card_there()]] - `calls` [EXTRACTED]
- [[string_31]] - `references` [EXTRACTED]
- [[unique_ptr_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190
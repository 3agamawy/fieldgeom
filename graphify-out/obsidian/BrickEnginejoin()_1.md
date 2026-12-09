---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 287"
location: "L969"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_287
---

# BrickEngine::join()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::BrickEngine::join` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:969](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:969)

```text
std::unique_ptr<BrickEngine> BrickEngine::join(std::vector<std::shared_ptr<BrickEngine>> solids,
                                               std::span<const Place> places, std::string& why) {
  if (solids.empty() || solids[0] == nullptr) {
    why = "there is no solid";
    return nullptr;
  }
  auto engine = std::make_unique<Engine>(static_cast<Engine*>(solids[0].get())->card());
  const bool good = engine->stand(std::move(solids), places);
  why = engine->why();
  return good ? std::move(engine) : nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-stand()]] - `calls` [EXTRACTED]
- [[dot-why()]] - `calls` [EXTRACTED]
- [[BrickEngine]] - `method` [EXTRACTED]
- [[Place_8]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[shared_ptr_26]] - `references` [EXTRACTED]
- [[span_5]] - `references` [EXTRACTED]
- [[string_61]] - `references` [EXTRACTED]
- [[unique_ptr_11]] - `references` [EXTRACTED]
- [[vector_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_287